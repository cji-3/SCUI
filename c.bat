gcc -shared scr/SCUI.c -Iextern/include -I. -Lextern/lib -lSDL3 -lSDL3_ttf -lCLS -Wall -std=c99 -O2 -o SCUI.dll -Wl,--out-implib,libSCUI.a

gcc test.c -I. -L. -lSCUI -Wall -std=c99 -O2 -o test
