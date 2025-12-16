#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <unistd.h>

int main(int argc, char *argv[])
{
	int opt, outlen = 1024 * 32;
	FILE *fp;
	uint8_t bios[1024 * 48];
	uint8_t patch[1024 * 48];

	while ((opt = getopt(argc, argv, "l")) != -1) {
		switch (opt) {
			case 'l':
				outlen = sizeof(bios);
				break;
			default: /* '?' */
				fprintf(stderr, "usage: %s [-l] INFILE PATCHFILE OUTFILE\n", argv[0]);
				return 1;
		}
	}
	if (argc - optind != 3) {
		fprintf(stderr, "usage: %s [-l] INFILE PATCHFILE OUTFILE\n", argv[0]);
		return 1;
	}

	if (!(fp = fopen(argv[optind], "rb"))) {
		perror(argv[optind]);
		return 1;
	}
	memset(bios, 0xff, sizeof(bios));
	if (fread(bios, 1, 1024 * 32, fp) != 1024 * 32) {
		perror(argv[optind]);
		fclose(fp);
		return 1;
	}
	fclose(fp);

	if (!(fp = fopen(argv[optind + 1], "rb"))) {
		perror(argv[optind + 1]);
		return 1;
	}
	if (fread(patch, 1, sizeof(patch), fp) != sizeof(patch)) {
		perror(argv[optind + 1]);
		fclose(fp);
		return 1;
	}
	fclose(fp);

	for(int i = 0; i < sizeof(patch); i++) {
		if ((0x0a88 <= i) && (i <= 0x0ab3)) { /* DELLNO */
			bios[i] = patch[i];
		} else if ((0x0ab7 <= i) && (i <= 0x0ae2)) { /* INSLNO */
			bios[i] = patch[i];
		} else if ((0x0b2b <= i) && (i <= 0x0b9b)) { /* DSPFNK */
			bios[i] = patch[i];
		} else if ((0x0bf2 <= i) && (i <= 0x0c1c)) { /* VADDR */
			bios[i] = patch[i];
		} else if ((0x19dd <= i) && (i <= 0x1b44)) { /* テープ関数領域跡地 */
			bios[i] = patch[i];
		} else if ((0x51c9 <= i) && (i <= 0x5200)) { /* WIDTH */
			bios[i] = patch[i];
		} else if ((0x8000 <= i) && (i <= 0xbfff)) { /* BIOSローダー */
			bios[i] = patch[i];
		} else if (patch[i] != 0xff) { /* 上記以外 */
			bios[i] = patch[i];
		}
	}

	if (!(fp = fopen(argv[optind + 2], "wb"))) {
		perror(argv[optind + 2]);
		return 1;
	}
	if (fwrite(bios, 1, outlen, fp) != outlen) {
		perror(argv[optind + 2]);
		fclose(fp);
		return 1;
	}
	fclose(fp);

	return 0;
}
