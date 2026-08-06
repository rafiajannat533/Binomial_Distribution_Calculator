# Binomial Distribution Calculator

A simple command-line calculator for the binomial distribution, written in C. It computes the probability mass function (PMF), cumulative distribution function (CDF), mean, variance, and standard deviation, and saves calculation history to disk.

## Features

- Calculate P(X = k) — probability mass function (PMF)
- Calculate P(X ≤ k) — cumulative distribution function (CDF)
- Calculate mean, variance, and standard deviation
- Generate a full report and save it to a data file
- View all previously saved records
- Export saved records to a CSV file
- Clear all saved records

## Project Structure

```
binomial_calc/
├── main.c            # Menu-driven CLI
├── binomial.h        # Declarations for binomial math functions
├── binomial.c         # PMF, CDF, mean, variance, std dev implementation
├── file_manager.h      # Declarations for saving/loading/exporting records
├── file_manager.c      # Binary-file persistence of results
└── README.md
```

## Getting Started

### Prerequisites

- A C compiler (e.g. GCC / MinGW)

### Build

```bash
gcc main.c binomial.c file_manager.c -o binomial_calc
```

On Windows (MinGW):

```bash
gcc main.c binomial.c file_manager.c -o binomial_calc.exe
```

### Run

```bash
./binomial_calc
```

## Usage

Launch the program and choose an option from the menu:

```
1. Calculate P(X = k)  [PMF]
2. Calculate P(X <= k) [CDF]
3. Calculate Mean, Variance, Std Dev
4. Full report (PMF + CDF + stats) and save
5. View saved records
6. Export saved records to CSV
7. Clear all saved records
8. Exit
```

For calculations, you'll be prompted for:

- `n` — number of trials
- `k` — number of successes
- `p` — probability of success on a single trial (between 0 and 1)

## Data Storage

Each saved calculation (option 4) is appended in binary form to `data/binomial_data.dat`, which is created automatically on first save. Saved records can be listed (option 5) or exported to `data/binomial_export.csv` (option 6) for use in spreadsheets or other tools.

## Author

**Mst. Rafia Jannat Rafi**

## License

This project is licensed under the [MIT License](LICENSE).
