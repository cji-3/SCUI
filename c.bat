gcc -shared src/SCUI.c -Iextern/include -Iinclude -Lextern/lib -lSDL3 -lSDL3_ttf -lCLS -Wall -std=c99 -O2 -o SCUI.dll -Wl,--out-implib,libSCUI.a

windres icon.rc -O coff -o icon.o

gcc examples/test.c icon.o -Iinclude -L. -lSCUI -Wall -std=c99 -O2 -o test

del icon.o
