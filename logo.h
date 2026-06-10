#ifndef LOGO_H
#define LOGO_H

#include "declaration.h"
#include <math.h>   /* sinf, cosf */

/*
 * Spinning ASCII-art donut animation.
 * Runs for ~160 frames (~5 s at 30 ms/frame) then returns.
 * Press ENTER at any time to skip the animation immediately.
 */
void logo(void)
{
    float A = 0.0f, B = 0.0f;
    float z[1760];
    char  b[1760];
    float i, j;
    int   frame, k;

    clr();

    for (frame = 0; frame < 160; frame++)
    {
        memset(b, 32, 1760);
        memset(z,  0, sizeof z);

        for (j = 0.0f; j < 6.28f; j += 0.07f)
        {
            for (i = 0.0f; i < 6.28f; i += 0.02f)
            {
                float c = sinf(i), d = cosf(j);
                float e = sinf(A), f = sinf(j), g = cosf(A);
                float h = d + 2.0f;
                float D = 1.0f / (c * h * e + f * g + 5.0f);
                float l = cosf(i), m = cosf(B), n = sinf(B);
                float t = c * h * g - f * e;

                int x = (int)(40.0f + 30.0f * D * (l * h * m - t * n));
                int y = (int)(12.0f + 15.0f * D * (l * h * n + t * m));
                int o = x + 80 * y;
                int N = (int)(8.0f * ((f * e - c * d * g) * m
                                       - c * d * e - f * g - l * d * n));

                if (y > 0 && y < 22 && x > 0 && x < 80 && D > z[o])
                {
                    z[o] = D;
                    b[o] = ".,-~:;=!*#$@"[N > 0 ? N : 0];
                }
            }
        }

        printf("\x1b[H");          /* move cursor to top-left  */
        for (k = 0; k < 1761; k++)
            putchar(k % 80 ? b[k] : '\n');

        printf("\n       [ Press ENTER to skip ]");
        fflush(stdout);

        A += 0.04f;
        B += 0.02f;
        Sleep(30);   /* ~33 fps */

        /* Exit early when the user presses Enter */
        if (kbhit())
        {
            int ch = getch();
            if (ch == 13 || ch == '\r' || ch == '\n') break;
        }
    }

    /* Drain any leftover keypresses so the main menu is not skipped */
    while (kbhit()) getch();

    clr();
}

#endif /* LOGO_H */
