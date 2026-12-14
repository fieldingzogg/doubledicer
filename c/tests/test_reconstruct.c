/* Round-trip test for reconstructdoub(): every value must rebuild to the exact same bits.
 * Build and run from the repo root:
 *   gcc -std=c11 c/tests/test_reconstruct.c -o test_reconstruct -lm && ./test_reconstruct
 */
#include <stdio.h>
#include <math.h>
#include <float.h>
#include <string.h>

#define main doubledicer_main
#include "../doubledicer.c"
#undef main

int main(void){
    double values[] = {1.0, -2.5, 0.1, 4.9e-324, -4.9e-324, DBL_MIN / 2, -DBL_MIN / 3,
                       2.2250738585072009e-308, 0.0, -0.0, INFINITY, -INFINITY, NAN};
    int n = sizeof values / sizeof values[0];
    int fails = 0;

    freopen("/dev/null", "w", stdout); /* silence the program's own printf output */
    for (int i = 0; i < n; i++){
        double out = reconstructdoub(parsebits(values[i]));
        int ok = isnan(values[i]) ? isnan(out) : memcmp(&out, &values[i], sizeof out) == 0;
        if (!ok) fails++;
        fprintf(stderr, "%-4s in=%-24.17g out=%.17g\n", ok ? "ok" : "FAIL", values[i], out);
    }
    fprintf(stderr, "%d of %d failed\n", fails, n);
    return fails != 0;
}
