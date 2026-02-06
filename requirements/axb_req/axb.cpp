#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <unistd.h>

#if __has_include(<boinc_api.h>)
    #include <boinc_api.h>
#endif

/* --- SMART BOINC LINKING SECTION (WEAK SYMBOLS) --- */
extern "C" {
    __attribute__((weak)) int boinc_init();
    __attribute__((weak)) int boinc_finish(int status);
    __attribute__((weak)) int boinc_resolve_filename_s(const char* log, char* phys, int len);
}

int smart_boinc_init() {
    if (boinc_init) return boinc_init();
    printf("[SIMULATOR] BOINC API not linked. Running in standalone mode.\n");
    return 0;
}

void smart_boinc_finish(int s) {
    if (boinc_finish) boinc_finish(s);
    else {
        printf("[SIMULATOR] Ax=b solver complete. Status: %d\n", s);
        exit(s);
    }
}

int smart_boinc_resolve(const char* log, char* phys, int len) {
    if (boinc_resolve_filename_s) return boinc_resolve_filename_s(log, phys, len);
    snprintf(phys, len, "%s", log);
    return 0;
}

#define MAX_DIM 100
#define DEFAULT_WALKS 50000

typedef struct {
    int n;
    double A[MAX_DIM][MAX_DIM];
    double b[MAX_DIM];
    double C[MAX_DIM][MAX_DIM];
    double f[MAX_DIM];
    double row_sum[MAX_DIM];
    int start_idx, end_idx;
    long num_walks;
} MonteCarloData;

double rand_double() { return (double)rand() / (RAND_MAX + 1.0); }

/* Ulam-von Neumann random walk implementation */
double random_walk(MonteCarloData *data, int start_state) {
    double sum = 0.0, weight = 1.0;
    int current_state = start_state;
    const double TERM_PROB = 0.1;

    for (int step = 0; step < 1000; step++) {
        sum += weight * data->f[current_state];
        if (rand_double() < TERM_PROB) break;
        if (data->row_sum[current_state] < 1e-12) break;

        double r = rand_double() * data->row_sum[current_state];
        double cumsum = 0.0;
        for (int j = 0; j < data->n; j++) {
            cumsum += fabs(data->C[current_state][j]);
            if (r <= cumsum) {
                weight *= (data->C[current_state][j] >= 0) ? 1.0 : -1.0;
                weight *= data->row_sum[current_state] / (1.0 - TERM_PROB);
                current_state = j;
                break;
            }
        }
    }
    return sum;
}

int main() {
    smart_boinc_init();
    MonteCarloData data;

    char input_path[256];
    smart_boinc_resolve("input.txt", input_path, 256);

    FILE *fp = fopen(input_path, "r");
    if (!fp) smart_boinc_finish(1);
    
    if (fscanf(fp, "%d", &data.n) != 1) smart_boinc_finish(1);
    for(int i=0; i<data.n; i++) {
        for(int j=0; j<data.n; j++) {
            fscanf(fp, "%lf", &data.A[i][j]);
        }
    }
    for(int i=0; i<data.n; i++) fscanf(fp, "%lf", &data.b[i]);
    
    data.start_idx = 0; 
    data.end_idx = data.n - 1; 
    data.num_walks = DEFAULT_WALKS;
    fclose(fp);

    /* Matrix decomposition for Monte Carlo iteration */
    for (int i = 0; i < data.n; i++) {
        double diag = data.A[i][i];
        data.f[i] = data.b[i] / diag;
        data.row_sum[i] = 0.0;
        for (int j = 0; j < data.n; j++) {
            data.C[i][j] = (i == j) ? 0.0 : -data.A[i][j] / diag;
            data.row_sum[i] += fabs(data.C[i][j]);
        }
    }

    srand(time(NULL) ^ getpid());
    
    char output_path[256];
    smart_boinc_resolve("output.txt", output_path, 256);
    
    FILE *out = fopen(output_path, "w");
    if (!out) smart_boinc_finish(1);

    for (int i = data.start_idx; i <= data.end_idx; i++) {
        double total_sum = 0;
        for (long w = 0; w < data.num_walks; w++) {
            total_sum += random_walk(&data, i);
        }
        fprintf(out, "x[%d] = %.6f\n", i, total_sum / data.num_walks);
    }
    fclose(out);

    smart_boinc_finish(0); 
    return 0;
}