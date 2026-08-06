/* ------------------------------------------------------------------
 * binomial.c
 *
 * Implementation of the binomial distribution calculations declared
 * in binomial.h. combination() uses an iterative multiplicative
 * approach (rather than raw factorials) to reduce the chance of
 * integer/double overflow for moderately large n.
 * ------------------------------------------------------------------ */

#include <stdio.h>
#include <math.h>
#include <time.h>
#include <string.h>
#include "binomial.h"

/* n choose r, computed iteratively to avoid overflow from n! */
double combination(int n, int r) {
    if (r < 0 || r > n) return 0.0;
    if (r == 0 || r == n) return 1.0;

    /* take advantage of symmetry: C(n,r) == C(n, n-r) */
    if (r > n - r) r = n - r;

    double result = 1.0;
    for (int i = 0; i < r; i++) {
        result *= (double)(n - i);
        result /= (double)(i + 1);
    }
    return result;
}

/* P(X = k) for X ~ Binomial(n, p) */
double binomial_pmf(int n, int k, double p) {
    if (k < 0 || k > n) return 0.0;
    double c = combination(n, k);
    return c * pow(p, k) * pow(1.0 - p, n - k);
}

/* P(X <= k) for X ~ Binomial(n, p) */
double binomial_cdf(int n, int k, double p) {
    if (k < 0) return 0.0;
    if (k >= n) return 1.0;

    double sum = 0.0;
    for (int i = 0; i <= k; i++) {
        sum += binomial_pmf(n, i, p);
    }
    return sum;
}

double binomial_mean(int n, double p) {
    return (double)n * p;
}

double binomial_variance(int n, double p) {
    return (double)n * p * (1.0 - p);
}

double binomial_std_dev(int n, double p) {
    return sqrt(binomial_variance(n, p));
}

/* Basic sanity checks on the inputs */
int is_valid_input(int n, int k, double p) {
    if (n < 0) return 0;
    if (k < 0 || k > n) return 0;
    if (p < 0.0 || p > 1.0) return 0;
    return 1;
}

/* Builds a fully populated result struct, including a timestamp
 * string, for a given (n, k, p) triple. Caller is expected to have
 * validated inputs already via is_valid_input(). */
BinomialResult compute_binomial_result(int n, int k, double p) {
    BinomialResult res;
    res.n = n;
    res.k = k;
    res.p = p;
    res.pmf = binomial_pmf(n, k, p);
    res.cdf = binomial_cdf(n, k, p);
    res.mean = binomial_mean(n, p);
    res.variance = binomial_variance(n, p);
    res.std_dev = binomial_std_dev(n, p);

    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    strftime(res.timestamp, sizeof(res.timestamp), "%Y-%m-%d %H:%M:%S", t);

    return res;
}
