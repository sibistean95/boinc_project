#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <math.h>

#if __has_include(<boinc_api.h>)
    #include <boinc_api.h>
#endif

/* --- SMART BOINC LINKING SECTION (WEAK SYMBOLS) --- */
extern "C" {
    __attribute__((weak)) int boinc_init();
    __attribute__((weak)) int boinc_finish(int status);
}

int smart_boinc_init() {
    if (boinc_init) return boinc_init();
    printf("[SIMULATOR] BOINC API not linked. Running in standalone mode.\n");
    return 0;
}

void smart_boinc_finish(int s) {
    if (boinc_finish) boinc_finish(s);
    else {
        printf("[SIMULATOR] Prime finder complete. Status: %d\n", s);
        exit(s);
    }
}

/* Check if a number is prime */
int is_prime(long long n) {
    if (n < 2) return 0;
    if (n == 2) return 1;
    if (n % 2 == 0) return 0;
    for (long long i = 3; i * i <= n; i += 2) {
        if (n % i == 0) return 0;
    }
    return 1;
}

int main() {
    smart_boinc_init();

    /* Each worker gets a different interval based on PID */
    unsigned int seed;
    FILE* fr = fopen("/dev/urandom", "rb");
    if(fr) { 
        fread(&seed, sizeof(seed), 1, fr); 
        fclose(fr); 
    } else { 
        seed = time(NULL) ^ getpid(); 
    }
    srand(seed);

    /* Search interval: 1,000,000 - 2,000,000 (each worker takes a random sub-interval) */
    long long base_start = 1000000;
    long long range_size = 50000;
    long long offset = (rand() % 20) * range_size;
    
    long long start = base_start + offset;
    long long end = start + range_size;

    /* Search for prime numbers in interval */
    int prime_count = 0;
    long long largest_prime = 0;
    long long smallest_prime = 0;

    for (long long n = start; n < end; n++) {
        if (is_prime(n)) {
            prime_count++;
            if (smallest_prime == 0) smallest_prime = n;
            largest_prime = n;
        }
    }

    /* Save results */
    FILE* f = fopen("out_prime", "w");
    if (f) {
        fprintf(f, "Interval: [%lld - %lld]\n", start, end);
        fprintf(f, "Primes found: %d\n", prime_count);
        fprintf(f, "Smallest: %lld\n", smallest_prime);
        fprintf(f, "Largest: %lld\n", largest_prime);
        fclose(f);
    }

    printf("[Node %d] Found %d primes in [%lld-%lld]\n", getpid(), prime_count, start, end);
    smart_boinc_finish(0);
    return 0;
}
