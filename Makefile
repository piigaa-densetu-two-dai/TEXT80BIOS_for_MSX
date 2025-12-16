CC=i686-w64-mingw32-gcc -O2 -Wall

.SUFFIXES: .asm .rom

all: patcher

patcher: patcher.c
	$(CC) -o $@ $<
	strip $@

.asm.rom:
	zasm --z80 -l0 -i $< -o $@

clean:
	$(RM) patcher patch.lst patch.rom
