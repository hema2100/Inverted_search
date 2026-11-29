# Inverted_search

# Inverted Search Project

## Overview

The Inverted Search project is implemented in C using Data Structures. It uses a hash table and linked lists to create an inverted index of words from multiple text files.

The program stores each word along with the filenames in which it occurs and the number of times it appears in each file. This allows users to search for words efficiently without scanning all the files again.

## Features

- **File Validation** – Validates command-line arguments, file extensions, file existence, file contents, and duplicate filenames.
- **Create Database** – Builds an inverted index from multiple text files.
- **Display Database** – Displays the indexed words, filenames, and word counts.
- **Search Database** – Searches for a word and displays its occurrence details.
- **Save Database** – Saves the database into a backup file.
- **Update Database** – Restores the database from a backup file and adds new files to the existing database.
- **Hash Table** – Uses a hash table with 27 indices for efficient word indexing.
- **Linked Lists** – Uses linked lists to manage words, filenames, and file counts.

## Data Structures Used

- Hash Table
- Singly Linked List
- Structures
- Dynamic Memory Allocation

## Project Structure

| File | Description |
|---|---|
| `main.c` | Main function and menu handling |
| `inverted_search.h` | Structure definitions, macros and function declarations |
| `cla_valid.c` | Command-line argument and file validation |
| `create_database.c` | Creates the inverted index |
| `insert_at_first.c` | Inserts nodes into linked lists |
| `display_database.c` | Displays the indexed database |
| `search.c` | Searches for a word in the database |
| `save_database.c` | Saves the database to a backup file |
| `update_database.c` | Updates the database using backup data and new files |
| `makefile` | Compiles the project |

## How It Works

1. Validates the input text files passed through command-line arguments.
2. Creates a linked list of valid input files.
3. Builds the inverted index using a hash table.
4. Stores each word along with its file count and word count per file.
5. Allows the user to display, search, save, or update the database through a menu.

## Compilation

Compile the project using:

```bash
make
```

## Execution

```bash
./a.out file1.txt file2.txt file3.txt
```

## Menu Options

```text
1. Create Database
2. Display Database
3. Search
4. Save Database
5. Update Database
6. Exit
```

## Sample Input Files

```text
file1.txt
file2.txt
file3.txt
```

## Concepts Learned

- Hashing
- Linked Lists
- File Handling
- Dynamic Memory Allocation
- Command-Line Argument Validation
- Database Creation and Updating
- Modular Programming
- Makefile

## Author

Hemadharshini R J
