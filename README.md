
# Toll Plaza Transaction Management System

A lightweight C++ console application for recording vehicle toll entries, generating filtered shift reports, and exporting shift summaries to `shift_report.txt`.

## Features

- **Add Vehicle Entries:** Records vehicle number, vehicle type, lane (`1`–`5`), formatted time slot, and return-trip discount status.
- **Dynamic Array Growth:** Automatically expands capacity on demand as new transactions are added.
- **Toll Rates & Return Discount:**
  - `car`: Rs. 50
  - `bus`: Rs. 100
  - `truck`: Rs. 150
  - `bike` (or any other fallback type): Rs. 30
  - **Return trip (`y`/`Y`):** Applies a **50% discount** (`0.5x`) on the base toll rate.
- **Timestamp Formatting:** Normalizes numeric time inputs (such as `930` -> `09:30` or `1210` -> `12:10`).
- **Reports:**
  - View all transactions across all lanes (`All Report`)
  - Filter by lane (`Lane Report`)
  - Filter by both lane and vehicle type (`Lane+Type Report`)
- **File Export:** Saves all recorded transactions, total vehicle count, and total revenue to `shift_report.txt` (manually or optionally before exiting).

## Project Structure

- `main.cpp` — Contains the `Transaction` struct, `TollPlaza` class, and menu-driven `main()` loop.
- `shift_report.txt` — Generated output file containing the shift report (created when saving).

