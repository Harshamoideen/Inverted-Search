# Inverted Search

**Inverted Search** is a command-line program written in C that finds which text files contain a given word, and how many times. An inverted index maps each word to the files it appears in, instead of mapping each file to its words. This is the basic idea behind search engines.

The program reads the `.txt` files given as arguments and builds a hash table of 27 buckets based on the first letter of each word. Each bucket holds a linked list of words, and each word holds a linked list of files with their word counts. You can create, display, search, save and update the database from a menu.

It uses hashing, linked lists, file handling, dynamic memory allocation and command-line arguments.

Once the database is created, searching is easier and faster, as the files are not read again for each word.

## Features

- Create a database from `.txt` files
- Display and search the database
- Save the database to a `.txt` file
- Load a saved database (Update), then add the remaining files (Create)
- Blocks repeated create, repeated update and update after create

## How it works

A hash table of 27 buckets groups words by first letter (A–Z, ignoring case, plus one for everything else). Each word node links to a list of the files containing it, with a count for each.

## Build and run

```bash
gcc main.c manage.c db_operations.c
./a.out file1.txt file2.txt
```

## Files

| File | Purpose |
|---|---|
| `main.c` | Argument checks and menu |
| `manage.c` | File list and hash index helpers |
| `db_operations.c` | Create, display, search, save and update |
| `inverted.h` | Structures and function prototypes |

## Example

With `a.txt` containing `apple banana` and `b.txt` containing `cat apple`, searching for `apple` after Create shows:

```
word apple is present in 2 files
	In a.txt 1 times
	In b.txt 1 times
```

## Limitations

- Words are stored up to 24 characters; longer words are split
- Filenames must be shorter than 30 characters
- Words are case-sensitive
