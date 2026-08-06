
#include <stdio.h>
#include <stdlib.h>
#include "binomial.h"
#include "file_manager.h"

static void print_header(void) {
    printf("\n========================================\n");
    printf("     BINOMIAL DISTRIBUTION CALCULATOR\n");
    printf("========================================\n");
}

static void print_menu(void) {
    printf("\n---------------- MENU ----------------\n");
    printf("1. Calculate P(X = k)  [PMF]\n");
    printf("2. Calculate P(X <= k) [CDF]\n");
    printf("3. Calculate Mean, Variance, Std Dev\n");
    printf("4. Full report (PMF + CDF + stats) and save\n");
    printf("5. View saved records\n");
    printf("6. Export saved records to CSV\n");
    printf("7. Clear all saved records\n");
    printf("8. Exit\n");
    printf("---------------------------------------\n");
    printf("Choice: ");
}

/* Reads n, k, p from the user. Returns 1 on valid input, 0 otherwise. */
static int read_inputs(int *n, int *k, double *p) {
    printf("Enter number of trials (n): ");
    if (scanf("%d", n) != 1) return 0;

    printf("Enter number of successes (k): ");
    if (scanf("%d", k) != 1) return 0;

    printf("Enter probability of success (p, 0..1): ");
    if (scanf("%lf", p) != 1) return 0;

    if (!is_valid_input(*n, *k, *p)) {
        printf("\nInvalid input. Requirements: n >= 0, 0 <= k <= n, 0 <= p <= 1.\n");
        return 0;
    }
    return 1;
}

int main(void) {
    int choice;
    int n, k;
    double p;
    BinomialResult last_result;
    int have_last_result = 0;

    print_header();

    while (1) {
        print_menu();
        if (scanf("%d", &choice) != 1) {
            printf("Invalid menu choice. Exiting.\n");
            break;
        }

        switch (choice) {
            case 1: { /* PMF only */
                if (!read_inputs(&n, &k, &p)) break;
                double pmf = binomial_pmf(n, k, p);
                printf("\nP(X = %d) = %.8f\n", k, pmf);
                break;
            }
            case 2: { /* CDF only */
                if (!read_inputs(&n, &k, &p)) break;
                double cdf = binomial_cdf(n, k, p);
                printf("\nP(X <= %d) = %.8f\n", k, cdf);
                break;
            }
            case 3: { /* mean/variance/std dev only (k not needed) */
                printf("Enter number of trials (n): ");
                if (scanf("%d", &n) != 1) break;
                printf("Enter probability of success (p, 0..1): ");
                if (scanf("%lf", &p) != 1) break;

                if (n < 0 || p < 0.0 || p > 1.0) {
                    printf("Invalid input.\n");
                    break;
                }

                printf("\nMean     = %.6f\n", binomial_mean(n, p));
                printf("Variance = %.6f\n", binomial_variance(n, p));
                printf("Std Dev  = %.6f\n", binomial_std_dev(n, p));
                break;
            }
            case 4: { /* full report + save */
                if (!read_inputs(&n, &k, &p)) break;

                last_result = compute_binomial_result(n, k, p);
                have_last_result = 1;

                printf("\n----- Full Report -----\n");
                printf("n        = %d\n", last_result.n);
                printf("k        = %d\n", last_result.k);
                printf("p        = %.4f\n", last_result.p);
                printf("P(X = k) = %.8f\n", last_result.pmf);
                printf("P(X<=k)  = %.8f\n", last_result.cdf);
                printf("Mean     = %.6f\n", last_result.mean);
                printf("Variance = %.6f\n", last_result.variance);
                printf("Std Dev  = %.6f\n", last_result.std_dev);

                if (save_record(&last_result)) {
                    printf("\nRecord saved to %s\n", DATA_FILE);
                } else {
                    printf("\nFailed to save record.\n");
                }
                break;
            }
            case 5: { /* view saved records */
                int total = list_records();
                if (total > 0) {
                    printf("\nTotal records: %d\n", total);
                }
                break;
            }
            case 6: { /* export to csv */
                export_csv("data/binomial_export.csv");
                break;
            }
            case 7: { /* clear records */
                printf("Are you sure you want to delete all records? (1 = yes, 0 = no): ");
                int confirm;
                if (scanf("%d", &confirm) == 1 && confirm == 1) {
                    if (clear_records()) {
                        printf("All records deleted.\n");
                    }
                } else {
                    printf("Cancelled.\n");
                }
                break;
            }
            case 8:
                printf("\nGoodbye!\n");
                return 0;
            default:
                printf("Invalid choice, please select 1-8.\n");
        }
    }

    (void)have_last_result;
    return 0;
}
