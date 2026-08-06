#ifndef BINOMIAL_H
#define BINOMIAL_H

/* ------------------------------------------------------------------
 * binomial.h
 *
 * Declarations for computing values related to the Binomial
 * Distribution:
 *      P(X = k) = C(n,k) * p^k * (1-p)^(n-k)
 *
 * n = number of trials
 * k = number of successes
 * p = probability of success on a single trial
 * ------------------------------------------------------------------ */

/* Structure representing one binomial calculation record.
 * Used both for returning results in memory and for storing
 * results to disk via the file manager module. */
typedef struct {
    int    n;          /* number of trials            */
    int    k;           /* number of successes          */
    double p;           /* probability of success        */
    double pmf;          /* P(X = k)                      */
    double cdf;          /* P(X <= k)                     */
    double mean;         /* n * p                         */
    double variance;     /* n * p * (1-p)                 */
    double std_dev;      /* sqrt(variance)                 */
    char   timestamp[32]; /* when the record was created  */
} BinomialResult;

/* Core math functions */
double combination(int n, int r);
double binomial_pmf(int n, int k, double p);
double binomial_cdf(int n, int k, double p);
double binomial_mean(int n, double p);
double binomial_variance(int n, double p);
double binomial_std_dev(int n, double p);

/* Input validation */
int is_valid_input(int n, int k, double p);

/* Convenience: fills a BinomialResult struct given n, k, p */
BinomialResult compute_binomial_result(int n, int k, double p);

#endif /* BINOMIAL_H */
