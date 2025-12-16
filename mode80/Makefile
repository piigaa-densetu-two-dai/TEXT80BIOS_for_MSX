all: mode80.com

mode80.com: mode80.c
	zcc +msx -subtype=msxdos --opt-code-speed -o $@ $<

clean:
	$(RM) mode80.com
