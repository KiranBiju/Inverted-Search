#ifndef INVERTED_SEARCH_H
#define INVERTED_SEARCH_H

#include <stdio.h>

#define SIZE 100
#define WORD_LEN 100
#define FILE_LEN 256
#define BACKUP_FILE "backup.txt"

//Sub node
typedef struct sub
{
    char *file_name;
    int word_count;
    struct sub *link;
} sub_node;

//Main node
typedef struct main_node
{
    char *word;
    int file_count;
    sub_node *sub_link;
    struct main_node *link;
} main_node;

//Hash table
typedef struct hash
{
    int index;
    main_node *link;
} hash_t;

//Initialize hash table
void initialize_hash_table(hash_t hash_table[]);

//Create database
int create_database(int argc, char *argv[],
                    hash_t hash_table[]);

//Display database
void display_database(hash_t hash_table[]);

//Search database
void search_database(hash_t hash_table[]);

//Save database
int save_database(hash_t hash_table[]);

//Load backup database
int load_database(hash_t hash_table[]);

//Update database
int update_database(hash_t hash_table[]);

//Hash function
int hash_function(const char *word);

//File validation
int is_valid_text_file(const char *file_name);

//Check duplicate file
int is_file_already_present(hash_t hash_table[], const char *file_name);

//Insert word into database
int insert_word(hash_t hash_table[], const char *word, const char *file_name, int occurrences);

//Process individual file
int process_file(hash_t hash_table[], const char *file_name);

//Free allocated memory
void free_database(hash_t hash_table[]);

#endif
