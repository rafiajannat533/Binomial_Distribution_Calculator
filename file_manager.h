#ifndef FILE_MANAGER_H
#define FILE_MANAGER_H

#include "binomial.h"

/* ------------------------------------------------------------------
 * file_manager.h
 *
 * Handles persistence of BinomialResult records to/from a binary
 * data file on disk, so past calculations can be reviewed later.
 * ------------------------------------------------------------------ */

#define DATA_FILE "data/binomial_data.dat"

/* Appends a single record to the data file.
 * Returns 1 on success, 0 on failure. */
int save_record(const BinomialResult *result);

/* Loads and prints every record currently stored in the data file.
 * Returns the number of records printed. */
int list_records(void);

/* Loads all records into a caller-supplied array (max_records size).
 * Returns the number of records actually loaded. */
int load_records(BinomialResult *results, int max_records);

/* Deletes all stored records (clears the data file).
 * Returns 1 on success, 0 on failure. */
int clear_records(void);

/* Returns the number of records currently stored. */
int count_records(void);

/* Exports all stored records to a human-readable CSV file.
 * Returns 1 on success, 0 on failure. */
int export_csv(const char *csv_filename);

#endif /* FILE_MANAGER_H */
