#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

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
        printf("[SIMULATOR] Pi worker complete. Status: %d\n", s);
        exit(s);
    }
}

int main(int argc, char** argv) {
    smart_boinc_init();

    // Random Initialization
    unsigned int seed;
    FILE* urand = fopen("/dev/urandom", "rb");
    if (urand) {
        fread(&seed, sizeof(seed), 1, urand);
        fclose(urand);
    } else {
        seed = time(NULL) ^ getpid();
    }
    srand(seed);

    // Pi Monte Carlo Algorithm
    long long total_iterations = 2000000;
    long long inside_circle = 0;

    for (long long i = 0; i < total_iterations; i++) {
        double x = (double)rand() / RAND_MAX;
        double y = (double)rand() / RAND_MAX;
        if (x * x + y * y <= 1.0) {
            inside_circle++;
        }
    }

    double pi_estimate = 4.0 * inside_circle / total_iterations;

    // Saving Results
    FILE* f = fopen("out", "w");
    if (f) {
        fprintf(f, "PI Estimate: %.15f (Iterations: %lld)\n", pi_estimate, total_iterations);
        fclose(f);
    }

    printf("Node %d: Pi = %.10f\n", getpid(), pi_estimate);
    smart_boinc_finish(0);
    return 0;
}