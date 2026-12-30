gcc -shared src/SCUI.c -Iextern/include -Iinclude -Lextern/lib -lSDL3 -lSDL3_ttf -lCLS -Wall -std=c99 -O2 -o SCUI.dll -Wl,--out-implib,libSCUI.a

gcc examples/test.c -Iinclude -L. -lSCUI -Wall -std=c99 -O2 -o test
