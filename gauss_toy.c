#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <errno.h>
#include <ctype.h>
#include <string.h>

static int read_positive(long long *value)
{
    char buffer[128];
    char *end;

    if (!fgets(buffer, sizeof buffer, stdin))
        return 0;

    if (!strchr(buffer, '\n') && !feof(stdin))
        return 0;

    errno = 0;
    long long result = strtoll(buffer, &end, 10);

    if (errno == ERANGE || end == buffer || result <= 0)
        return 0;

    while (isspace((unsigned char)*end))
        ++end;

    if (*end != '\0')
        return 0;

    *value = result;
    return 1;
}

int main(void)
{
    long long limit, d, n, a, b, triangular, sum;

    puts("Enter upper limit:");
    if (!read_positive(&limit)) {
        fputs("Invalid upper limit.\n", stderr);
        return EXIT_FAILURE;
    }

    puts("Enter the total number of steps:");
    if (!read_positive(&d)) {
        fputs("Invalid step size.\n", stderr);
        return EXIT_FAILURE;
    }

    n = limit / d;
    puts("\nStep 1: Find the number of terms.");
    printf("n = %lld / %lld = %lld (rounded down)\n", limit, d, n);
    printf("Number of terms: %lld\n", n);
    if (n > 0)
        printf("Last term = %lld * %lld = %lld\n", d, n, d * n);

    puts("\nStep 2: Substitute into Gauss's formula.");
    puts("S = d * n * (n + 1) / 2");
    printf("S = %lld * %lld * (%lld + 1) / 2\n", d, n, n);
    printf("S = %lld * %lld * %llu / 2\n",
           d, n, (unsigned long long)n + 1ULL);

    if (n == 0) {
        puts("Sum: 0");
        return EXIT_SUCCESS;
    }

    puts("\nStep 3: Divide the even factor by 2.");

    /* Divide the even factor by 2 before multiplication. */
    if (n % 2 == 0) {
        a = n / 2;
        b = n + 1;
        printf("%lld / 2 = %lld\n", n, a);
    } else {
        a = n;
        b = n / 2 + 1;
        printf("%llu / 2 = %lld\n", (unsigned long long)n + 1ULL, b);
    }

    printf("S = %lld * %lld * %lld\n", d, a, b);

    /* Check both multiplications before performing them. */
    if (a > LLONG_MAX / b || a * b > LLONG_MAX / d) {
        fputs("Sum exceeds the range of long long.\n", stderr);
        return EXIT_FAILURE;
    }

    puts("\nStep 4: Multiply the remaining factors.");
    triangular = a * b;
    printf("%lld * %lld = %lld\n", a, b, triangular);
    sum = d * triangular;
    printf("S = %lld * %lld = %lld\n", d, triangular, sum);
    printf("Sum: %lld\n", sum);

    return EXIT_SUCCESS;
}
