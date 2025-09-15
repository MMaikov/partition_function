/**
 * Written by Martin Maikov
 * Licensed under GPLv3, see file "LICENSE"
 */

#include <stdio.h>
#include <stdlib.h>
#include <inttypes.h>
#include <gmp.h>
#include <string.h>
#include <getopt.h>

/*
    Count all the ways to add up to n ignoring commutativity, i.e 1+2+1 is same as 1+1+2
*/
mpz_t* partition_function(uint64_t n)
{
    // Initialize DP array
    mpz_t* dp = calloc(n + 1, sizeof(*dp));
    for (uint64_t i = 0; i < n + 1; i++) {
        mpz_init(dp[i]);
    }

    // Base case: there is only one way to add up to zero
    mpz_set_ui(dp[0], 1);

    // Compute the DP table
    for (uint64_t i = 1; i < n + 1; i++) {
        for (uint64_t j = i; j < n + 1; j++) {
            mpz_add(dp[j], dp[j], dp[j - i]);
        }
    }

    // Copy the result, because later will clean up the array
    mpz_t* result = calloc(1, sizeof(*result));
    mpz_set(*result, dp[n]);

    // Cleanup
    for (uint64_t i = 0; i < n + 1; i++) {
        mpz_clear(dp[i]);
    }
    free(dp);

    return result;
}

/*
    Print the GMP's bigint type with thousands seperator char by char
*/
void print_mpz(mpz_t* number, char thousands_seperator)
{
    char* str = mpz_get_str(NULL, 10, *number);
    size_t len = strlen(str);
    
    // How many digits in the front as per the thousands seperation
    size_t first_digit_thousands = len % 3;
    
    size_t i = 0;
    for (; i < first_digit_thousands; i++) {
        putchar(str[i]);
    }

    if (first_digit_thousands != 0) {
        putchar(thousands_seperator);
    }

    for (; i < len; i += 3) {
        putchar(str[  i  ]);
        putchar(str[i + 1]);
        putchar(str[i + 2]);
        if (i < len - 3) {
            putchar(thousands_seperator);
        }
    }
    putchar('\n');

    free(str);
}

void print_help(const char *prog_name) {
    printf("Usage: %s [OPTIONS] <n>\n", prog_name);
    printf("Partition function counts all the ways to add up to n, ignoring order of terms.\nTime complexity: O(n^2)\nSpace complexity: O(n)\n\n");
    printf("Options:\n");
    printf("  -p, --pretty       Enable pretty print output\n");
    printf("  -h, --help         Show this help message and exit\n");
}


int main(int argc, char** argv)
{
    int pretty = 0;
    
    static struct option long_options[] = {
        {"pretty", no_argument, 0, 'p'},
        {"help",   no_argument, 0, 'h'},
        {0, 0, 0, 0}
    };
    
    int opt;
    while ((opt = getopt_long(argc, argv, "ph", long_options, NULL)) != -1) {
        switch (opt) {
            case 'p':
                pretty = 1;
                break;
            case 'h':
                print_help(argv[0]);
                return EXIT_SUCCESS;
            case '?':
                print_help(argv[0]);
                return EXIT_FAILURE;
        }
    }
    
    if (optind >= argc) {
        fprintf(stderr, "Error: Missing required argument <n>\n\n");
        print_help(argv[0]);
        return EXIT_FAILURE;
    }


    char *endptr;
    uint64_t n = strtoul(argv[optind], &endptr, 10);
    if (*endptr != '\0') {
        fprintf(stderr, "Error: Invalid number: '%s'\n\n", argv[optind]);
        print_help(argv[0]);
        return EXIT_FAILURE;
    }

    mpz_t* result = partition_function(n);

    if (pretty) {
        print_mpz(result, ' ');
    } else {
        gmp_printf("%Zd\n", *result);
    }

    mpz_clear(*result);
    free(result);

    return EXIT_SUCCESS;
}