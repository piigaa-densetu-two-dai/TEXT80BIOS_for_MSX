#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

#define CALSLT 0x001c
#define INITXT 0x006c

#define LINL40 0xf3ae
#define EXPTBL 0xfcc1

static void initxt(void) __z88dk_fastcall __naked
{
__asm
	push	af
	push	bc
	push	de
	push	hl
	push	ix
	push	iy

	di

	/* スロットコール */
	ld	iy, (EXPTBL - 1)
	ld	ix, INITXT
	call	CALSLT

	ei

	pop	iy
	pop	ix
	pop	hl
	pop	de
	pop	bc
	pop	af

	ret
__endasm
}

int main(int argc, char *argv[])
{
	if (argc == 1) {
		*(uint8_t *)LINL40 = 80;
	} else if ((argc == 2) && (40 < atoi(argv[1])) && (atoi(argv[1]) <= 80)) {
		*(uint8_t *)LINL40 = atoi(argv[1]);
	} else {
		fprintf(stderr, "*** Invalid parameter\n");
		return 1;
	}
	initxt();
	return 0;
}
