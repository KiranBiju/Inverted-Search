# INVERTED SEARCH

## Project Overview

**Project Name:** Inverted Search  
**Domain:** Data Structures and Algorithms (DSA)  
**Programming Language:** C  
**Data Structures:** Hash Table, Singly Linked List, Nested Linked Lists  
**Concepts:** Hashing, Dynamic Memory Allocation, Pointers, File Handling, String Handling and Command Line Arguments.

---

## 1. Project Description

Inverted Search is a text-based searching application developed using C programming and Data Structures.

The main objective of this project is to create an efficient searching mechanism that maps unique words to the documents in which they appear.

Unlike Forward Search, which maps documents to their respective words, Inverted Search maps words to the list of documents containing those words.

For example, consider three text files:

**f1.txt**
```text
hello apple mango
```

**f2.txt**
```text
hello orange apple
```

**f3.txt**
```text
hello mango
```

The resulting inverted index will be:

| Word | Documents |
|---|---|
| hello | f1.txt, f2.txt, f3.txt |
| apple | f1.txt, f2.txt |
| mango | f1.txt, f3.txt |
| orange | f2.txt |

This allows the application to locate the documents containing a particular word without scanning all the original text files every time a search is performed.

The project also supports database creation, display, searching, updating, saving and loading operations.

---

## 2. Objectives

- Understand and implement the concept of Inverted Search.
- Develop a Hash Table using an array of pointers.
- Implement nested Singly Linked Lists.
- Store unique words and their corresponding document information.
- Implement efficient word searching using hashing.
- Handle hash collisions using linked lists.
- Perform dynamic memory allocation for database nodes.
- Implement file validation and file processing.
- Save and restore database information using file handling.
- Develop a modular, menu-driven C application.

---

## 3. Data Structures Used

The project uses three interconnected data structures.

### A. Hash Table

A Hash Table is implemented using an array of 100 entries.

Each entry stores a pointer to the main node.

**Purpose:**
- Maps words to their respective hash indices.
- Provides direct access to the corresponding index during searching.
- Reduces the need to traverse the entire database.
- Handles hash collisions through linked lists.

**Hash Function:**

The sum of the ASCII values of the lowercase characters in a word is calculated and divided by the hash table size.

```c
index = sum % SIZE;
```

Where:

- `sum` represents the sum of character ASCII values.
- `SIZE` represents the hash table size (100).
- `index` represents the calculated hash index.

### B. Main Node

The main node stores information about each unique word.

**Members:**
- `word` – Stores the unique word.
- `file_count` – Stores the number of different files containing the word.
- `sub_link` – Points to the first subnode.
- `link` – Points to the next main node.

**Purpose:**

Each unique word is stored only once in the main-node linked list associated with its hash index.

If multiple words generate the same hash index, they are connected through the main-node linked list.

### C. Subnode

The subnode stores information about the files containing a particular word.

**Members:**
- `file_name` – Stores the filename.
- `word_count` – Stores the number of occurrences of the word in that file.
- `link` – Points to the next subnode.

**Purpose:**

A separate subnode is created for each file containing a particular word.

If the same word occurs multiple times in the same file, its occurrence count is incremented instead of creating another subnode.

---

## 4. Database Architecture

The project follows a three-level data structure:

```text
                 HASH TABLE
                (100 Entries)
                      |
                      |
                 Main Node
                      |
             -----------------
             |       |       |
            Word   Count   Sub Link
                              |
                              |
                          Sub Node
                              |
                    -----------------
                    |       |       |
                 Filename  Count  Sub Link
                                      |
                                      |
                                  Next Subnode
```

**Working principle:**

1. The Hash Table identifies the index corresponding to a word.
2. The Main Node stores the unique word and its file count.
3. The Subnode stores the filenames and occurrence counts.
4. Linked lists connect multiple main nodes and subnodes.

---

## 5. Functionalities Implemented

### 1. Create Database

- Accepts multiple `.txt` files through command-line arguments.
- Validates filenames and file extensions.
- Checks whether files exist and can be opened.
- Rejects empty files.
- Prevents duplicate file insertion.
- Reads file contents and extracts individual words.
- Converts words into lowercase.
- Calculates the hash index for each word.
- Inserts words into the Hash Table.
- Creates main nodes and subnodes dynamically.

**Three insertion conditions:**

| Condition | Operation |
|---|---|
| Same word, same file | Increment word count |
| Same word, different file | Create a new subnode |
| New word | Create a main node and subnode |

### 2. Display Database

- Traverses all 100 Hash Table indices.
- Traverses the main-node linked lists.
- Traverses the subnode linked lists.
- Displays the complete database in a formatted table.

Displayed information includes:

- Hash Index
- Word
- File Count
- Filename
- Word Count

### 3. Search Database

- Accepts a word from the user.
- Converts the input into lowercase.
- Calculates its hash index.
- Searches the corresponding main-node linked list.
- Displays the matching word and its associated files.
- Displays the occurrence count in each file.
- Reports when the word is not found.

### 4. Save Database

- Opens `backup.txt` in write mode.
- Traverses the complete Hash Table.
- Writes the database information into the backup file.
- Uses semicolon-separated fields to store database records.

**Backup Format:**

```text
#index;word;filecount;filename;wordcount
```

Example:

```text
#7;hello;2;f1.txt;3;f2.txt;2
#8;world;1;f1.txt;1
```

### 5. Update Database

- Accepts a new `.txt` filename from the user.
- Validates the file.
- Checks whether the file is already indexed.
- Reads the contents of the new file.
- Inserts new words into the existing database.
- Updates existing word counts and file information.
- Prevents duplicate file insertion.

### 6. Load Database

- Opens the previously generated `backup.txt`.
- Validates the backup record format.
- Extracts hash indices, words, file counts, filenames and occurrence counts.
- Reconstructs the Hash Table and linked lists.
- Uses dynamic memory allocation to recreate the database.
- Replaces the existing database only after successfully loading the backup.

---

## 6. File Organization

The project is divided into multiple source files to maintain modularity and code reusability.

| Filename | Description |
|---|---|
| `main.c` | Main function and menu-driven application |
| `inverted_search.h` | Structures, macros and function declarations |
| `create_database.c` | Hash initialization, hashing, file validation, insertion and database creation |
| `display_database.c` | Database traversal and display |
| `search_database.c` | Word searching functionality |
| `save_database.c` | Saving and loading database information |
| `update_database.c` | Adding new files to the existing database |
| `makefile` | Compilation and linking of source files |

---

## 7. Technologies and C Concepts Used

**Programming Language:**
- C

**Data Structures:**
- Hash Table
- Singly Linked List
- Nested Linked Lists
- Arrays of Pointers

**Dynamic Memory Allocation:**
- `malloc()`
- `free()`

**File Handling:**
- `fopen()`
- `fclose()`
- `fgetc()`
- `fgets()`
- `fprintf()`
- `fputc()`

**String Handling:**
- `strcmp()`
- `strcpy()`
- `strlen()`
- `strtok()`

**Character Handling:**
- `tolower()`
- `isalnum()`
- `isspace()`

**Other Concepts:**
- Structures and Typedef
- Pointers and Pointer Traversal
- Command Line Arguments (`argc`, `argv`)
- Hashing and Collision Handling
- Modular Programming
- Makefile and GCC Compilation

---

## 8. Compilation and Execution

### Step 1: Clone or Download the Project

Navigate to the project directory.

```bash
cd Inverted_Search
```

### Step 2: Create Input Files

Create sample text files:

```bash
nano f1.txt
nano f2.txt
nano f3.txt
```

Add some sample words to each file and save them.

### Step 3: Compile the Project

Using Makefile:

```bash
make
```

Alternatively, compile manually:

```bash
gcc -Wall -Wextra -std=c11 -g main.c create_database.c display_database.c search_database.c save_database.c update_database.c -o inverted_search
```

### Step 4: Execute the Application

Pass the input text files through command-line arguments.

```bash
./inverted_search f1.txt f2.txt f3.txt
```

### Step 5: Perform Operations

The application displays a menu:

```text
--------------- MENU ---------------
1. Create Database
2. Display Database
3. Search Database
4. Save Database
5. Update Database
6. Load Database
7. Exit
------------------------------------
```

Enter the required option to perform the operation.

### Step 6: Clean Compiled Files

```bash
make clean
```

---

## 9. Important Implementation Details

- The Hash Table contains 100 entries, indexed from 0 to 99.
- Words are converted into lowercase before insertion and searching.
- The same word is maintained only once per hash index.
- Hash collisions are handled using main-node linked lists.
- Multiple occurrences of a word in the same file are maintained using a word counter.
- Different files containing the same word are represented through separate subnodes.
- Duplicate filenames are rejected.
- Empty files and files with invalid extensions are rejected.
- Dynamically allocated memory is released when the application exits.
- The backup database is stored in `backup.txt`.
- The backup format uses semicolon-separated fields and assumes words and filenames do not contain semicolons.

---

## 10. Key Learning Outcomes

Through this project, I gained practical experience in:

1. Understanding and implementing Hash Tables for word indexing and searching.
2. Combining multiple linked lists to create a nested data structure.
3. Managing dynamically allocated memory using pointers.
4. Handling hash collisions using linked-list traversal.
5. Implementing efficient searching through calculated hash indices.
6. Reading, processing and validating multiple text files.
7. Implementing database persistence through file handling.
8. Serializing and reconstructing data structures using backup files.
9. Developing modular C applications using multiple source files.
10. Integrating multiple DSA concepts into a single working application.

---

## 11. Conclusion

The Inverted Search project demonstrates the practical implementation of Hash Tables and Linked Lists to develop a word-indexing and searching system.

By mapping unique words to their corresponding documents, the application provides a structured approach to text searching.

The project helped strengthen my understanding of pointers, dynamic memory allocation, linked-list operations, hashing, collision handling and file handling in C.

It also provided practical experience in designing, implementing and integrating multiple data structures into a modular application.

---

**Project:** Inverted Search  
**Language:** C  
**Domain:** Data Structures and Algorithms  
**Environment:** Linux / Ubuntu (WSL)  
**Build Tool:** GCC and Makefile