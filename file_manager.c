/* ------------------------------------------------------------------
 * file_manager.c
 *
 * Implements binary-file persistence for BinomialResult records.
 * Records are appended to DATA_FILE and can be listed, loaded into
 * memory, cleared, counted, or exported to CSV.
 * ------------------------------------------------------------------ */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "file_manager.h"

/* Ensures the "data" directory exists before we try to write to it. */
static void ensure_data_dir(void) {
    system("mkdir -p data");
}

int save_record(const BinomialResult *result) {
    ensure_data_dir();
    FILE *fp = fopen(DATA_FILE, "ab");
    if (!fp) {
        fprintf(stderr, "Error: could not open %s for writing.\n", DATA_FILE);
        return 0;
    }
    size_t written = fwrite(result, sizeof(BinomialResult), 1, fp);
    fclose(fp);
    return written == 1;
}

int count_records(void) {
    FILE *fp = fopen(DATA_FILE, "rb");
    if (!fp) return 0;

    fseek(fp, 0, SEEK_END);
    long size = ftell(fp);
    fclose(fp);

    if (size <= 0) return 0;
    return (int)(size / sizeof(BinomialResult));
}

int load_records(BinomialResult *results, int max_records) {
    FILE *fp = fopen(DATA_FILE, "rb");
    if (!fp) return 0;

    int loaded = 0;
    while (loaded < max_records &&
           fread(&results[loaded], sizeof(BinomialResult), 1, fp) == 1) {
        loaded++;
    }
    fclose(fp);
    return loaded;
}

int list_records(void) {
    FILE *fp = fopen(DATA_FILE, "rb");
    if (!fp) {
        printf("No records found. (Data file does not exist yet.)\n");
        return 0;
    }

    BinomialResult r;
    int count = 0;

    printf("\n%-4s %-19s %-4s %-4s %-8s %-10s %-10s %-8s %-8s %-8s\n",
           "No.", "Timestamp", "n", "k", "p", "PMF", "CDF", "Mean", "Var", "StdDev");
    printf("--------------------------------------------------------------------------------------\n");

    while (fread(&r, sizeof(BinomialResult), 1, fp) == 1) {
        count++;
        printf("%-4d %-19s %-4d %-4d %-8.4f %-10.6f %-10.6f %-8.4f %-8.4f %-8.4f\n",
               count, r.timestamp, r.n, r.k, r.p, r.pmf, r.cdf, r.mean, r.variance, r.std_dev);
    }
    fclose(fp);

    if (count == 0) {
        printf("No records found.\n");
    }
    return count;
}

int clear_records(void) {
    FILE *fp = fopen(DATA_FILE, "wb");
    if (!fp) {
        fprintf(stderr, "Error: could not clear %s.\n", DATA_FILE);
        return 0;
    }
    fclose(fp);
    return 1;
}

int export_csv(const char *csv_filename) {
    FILE *in = fopen(DATA_FILE, "rb");
    if (!in) {
        fprintf(stderr, "No data file to export.\n");
        return 0;
    }

    FILE *out = fopen(csv_filename, "w");
    if (!out) {
        fprintf(stderr, "Error: could not create %s.\n", csv_filename);
        fclose(in);
        return 0;
    }

    fprintf(out, "Timestamp,n,k,p,PMF,CDF,Mean,Variance,StdDev\n");

    BinomialResult r;
    int count = 0;
    while (fread(&r, sizeof(BinomialResult), 1, in) == 1) {
        fprintf(out, "%s,%d,%d,%.6f,%.8f,%.8f,%.6f,%.6f,%.6f\n",
                r.timestamp, r.n, r.k, r.p, r.pmf, r.cdf, r.mean, r.variance, r.std_dev);
        count++;
    }

    fclose(in);
    fclose(out);

    printf("Exported %d record(s) to %s\n", count, csv_filename);
    return 1;
}
