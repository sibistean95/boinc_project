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
        printf("[SIMULATOR] Euler task complete. Status: %d\n", s);
        exit(s);
    }
}

int main() {
    smart_boinc_init();

    long long trials = 2000000;
    long long total_count = 0;

    unsigned int seed;
    FILE* fr = fopen("/dev/urandom", "rb");
    if(fr) { 
        fread(&seed, sizeof(seed), 1, fr); 
        fclose(fr); 
    } else { 
        seed = time(NULL) ^ getpid(); 
    }
    srand(seed);

    /* Monte Carlo algorithm for Euler's number (e) */
    for (long long i = 0; i < trials; i++) {
        double sum = 0;
        int count = 0;
        while (sum <= 1.0) {
            sum += (double)rand() / RAND_MAX;
            count++;
        }
        total_count += count;
    }

    double e_estimate = (double)total_count / trials;
    
    FILE* f = fopen("out_e", "w");
    if (f) {
        fprintf(f, "Euler's number estimate: %.10f\n", e_estimate);
        fclose(f);
    }

    printf("[Node %d] Euler calculated: %.5f\n", getpid(), e_estimate);
    smart_boinc_finish(0);
    return 0;
}