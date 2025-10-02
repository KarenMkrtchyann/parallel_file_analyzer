Parallel File Analyzer
Overview

The Parallel File Analyzer is a C program that analyzes multiple text files in parallel using multithreading. It counts the number of lines, words, and occurrences of a specified keyword in each file. The program demonstrates parallel programming, mutexes, and safe shared data handling in C.

Features

Processes multiple files simultaneously using threads

Safely aggregates total counts across threads with a mutex

Reports per-file statistics as well as global totals

Includes an automated test to verify correctness

Project Structure
parallel_file_analyzer/
│
├─ src/
│   ├─ main.c           # Entry point, handles input and thread creation
│   ├─ file_analyzer.c  # Implements file parsing and counting logic
│   ├─ thread_pool.c    # Handles thread worker functions and mutex-protected global aggregation
│   └─ analyzer.h       # Header file with typedefs and function declarations
│
├─ tests/
│   └─ test_analyzer.c  # Simple automated test for file analyzer
│
├─ file1.txt, file2.txt # Example text files (user can add more)
├─ Makefile             # Build and test automation
└─ README.md

Compilation

Open a terminal in the project root folder and run:

make


This will compile the project and create an executable called analyzer.

Running the Program

The program requires at least two arguments: the keyword to search for and at least one file.

./analyzer <keyword> <file1> [file2 ...]

Example:
echo -e "hello world\nhello C\nhello keyword" > file1.txt
echo -e "keyword C programming\nhello keyword" > file2.txt

./analyzer keyword file1.txt file2.txt


Sample Output:

File: file2.txt | Lines: 2 | Words: 5 | 'keyword': 2
File: file1.txt | Lines: 3 | Words: 6 | 'keyword': 1

Total: Lines: 5 | Words: 11 | 'keyword': 3


Each file is processed by a separate thread for parallel execution.

A mutex ensures the total counts are updated safely across threads.

Running the Test

To verify the program works correctly, run:

make test


This will:

Compile tests/test_analyzer.c with the source files

Run a small test analyzing a file with known content

Output Test passed! if the analyzer works correctly

Cleaning Build Files

To remove the compiled executables and temporary test files:

make clean

How It Works

Main Program (main.c)

Reads command-line arguments for keyword and file list

Divides files among threads

Creates threads and passes tasks and a pointer to global stats

Thread Worker (thread_pool.c)

Each thread processes its assigned files

Uses analyze_file to count lines, words, and keyword occurrences

Updates global totals safely using a mutex

File Analyzer (file_analyzer.c)

Opens a file

Reads line by line

Splits lines into words and counts occurrences of the keyword

Global Stats (global_stats_t)

Stores total lines, words, and keyword counts across all files

Updated in a thread-safe manner using pthread_mutex_t

Key Concepts Demonstrated

Multithreading: Using pthreads to process multiple files simultaneously

Mutexes: Ensuring safe updates to shared data structures

File I/O: Reading and processing text files line by line

Testing: Simple automated test verifying correctness of the analyzer

Requirements

C compiler (GCC recommended)

Linux/Unix environment (tested on Kali Linux)

pthread library (included in GCC)

Contact / Notes

Thank you for reviewing this project. 
