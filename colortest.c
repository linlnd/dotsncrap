/*
 * Copyright © 2013 Linda Lundgren
 *
 * Permission is hereby granted, free of charge, to any person obtaining a
 * copy of this software and associated documentation files (the “Software”),
 * to deal in the Software without restriction, including without limitation
 * the rights to use, copy, modify, merge, publish, distribute, sublicense,
 * and/or sell copies of the Software, and to permit persons to whom the
 * Software is furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED “AS IS”, WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL
 * THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING
 * FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER
 * DEALINGS IN THE SOFTWARE.
 */

#include <stdio.h>

int
main(int argc, char *argv[]) {
    const char esc = 033;

#define PUTS(...) do {				\
		char ctrl[32];			\
		sprintf(ctrl, __VA_ARGS__);	\
		printf("%c[%sm%9s%c[0m ", esc, ctrl, ctrl, esc); \
	} while(0)

    if (argc > 1)
        for (int col = 16; col < 256; ++col) {
            PUTS("38;5;%03d", col);
            if (col % 8 == 7)
                printf("\n");
        }
#define PUTROW(fmt) do {			\
		for (int c = 0; c < 8; ++c)	\
			PUTS(fmt, c);		\
		printf("\n");			\
	} while (0)

#define PUTROW2(fmt) do {			\
	for (int a = 0; a < 8; ++a) {		\
		for (int b = 0; b < 8; ++b)	\
			PUTS(fmt, b, a);	\
		printf("\n");			\
	}} while (0)

    for (int c = 0; c < 8; ++c) {
        PUTS("2;31;%d", c);
    } printf("\n");
    for (int c = 0; c < 8; ++c) {
        PUTS("35;%d", c);
    } printf("\n");
    for (int c = 0; c < 8; ++c) {
        PUTS("44;%d", c);
    } printf("\n");
    for (int c = 0; c < 8; ++c) {
        PUTS("35;44;%d", c);
    } printf("\n");

    puts("bg colors/bright");
    PUTROW2("2;10%d;3%d");
    PUTROW2("10%d;3%d");
//  PUTROW2(   "10%d;9%d");
    puts("bg colors");
    PUTROW2("2;4%d;3%d");
//  PUTROW2(    "4%d;3%d");
    PUTROW2("4%d;9%d");

    puts("bg colors/bright fg reversed");
    PUTROW("1;7;9%d");
    PUTROW("7;9%d");
    puts("bg colors/bright fg black");
    PUTROW("1;30;10%d");
    PUTROW("30;10%d");
    puts("bg colors        fg reversed");
    PUTROW("1;7;3%d");
    PUTROW("7;3%d");
    puts("bg colors        fg black");
    PUTROW("1;30;4%d");
    PUTROW("30;4%d");

    puts("bg white/bright  fg colors");
    PUTROW("1;107;9%d");
    PUTROW("1;107;3%d");
    PUTROW("107;9%d");
    PUTROW("107;3%d");
    PUTROW("2;107;3%d");

    puts("bg reverse       fg colors");
    PUTROW("1;7;4%d");
    PUTROW("7;4%d");
    PUTROW("2;7;4%d");

    puts("bg white         fg colors");
    PUTROW("1;47;9%d");
    PUTROW("1;47;3%d");
    PUTROW("47;9%d");
    PUTROW("47;3%d");
    PUTROW("2;47;3%d");

    puts("bg black/bright  fg colors");
    PUTROW("1;100;9%d");
    PUTROW("1;100;3%d");
    PUTROW("100;9%d");
    PUTROW("100;3%d");
    PUTROW("2;100;3%d");
    puts("bg black         fg colors");
    PUTROW("1;40;9%d");
    PUTROW("1;40;3%d");
    PUTROW("40;9%d");
    PUTROW("40;3%d");
    PUTROW("2;40;3%d");
    puts("bg plain         fg colors");
    PUTROW("1;9%d");
    PUTROW("1;3%d");
    PUTROW("9%d");
    PUTROW("3%d");
    PUTROW("2;3%d");

    return 0;
}
