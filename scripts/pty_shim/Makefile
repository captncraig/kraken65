pty_shim.dylib: pty_shim.c
	clang -dynamiclib -arch arm64 -arch x86_64 -O2 -o $@ $<

clean:
	rm -f pty_shim.dylib

.PHONY: clean
