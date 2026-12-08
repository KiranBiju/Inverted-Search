
#include "inverted_search.h"

#include <ctype.h>
#include <stdlib.h>
#include <string.h>

//Initialize hash table

void initialize_hash_table(hash_t hash_table[])
{
    int i;

    for (i = 0; i < SIZE; i++)
    {
        hash_table[i].index = i;
        hash_table[i].link = NULL;
    }
}

int hash_function(const char *word)
{
    unsigned long sum = 0;
    int i;

    for (i = 0; word[i] != '\0'; i++)
    {
        sum += (unsigned char)
               tolower((unsigned char)word[i]);
    }

    return sum % SIZE;
}

//Validate input file

int is_valid_text_file(const char *file_name)
{
    FILE *fp;
    size_t len;
    int ch;
    int has_content = 0;

    if (file_name == NULL)
        return 0;

    len = strlen(file_name);

    if (len < 4 ||
        strcmp(file_name + len - 4, ".txt") != 0)
    {
        printf("%s: Invalid extension.\n", file_name);
        return 0;
    }

    if (strcmp(file_name, BACKUP_FILE) == 0)
    {
        printf("%s: Backup file rejected.\n", file_name);
        return 0;
    }

    fp = fopen(file_name, "r");

    if (fp == NULL)
    {
        printf("%s: File cannot be opened.\n", file_name);
        return 0;
    }

    while ((ch = fgetc(fp)) != EOF)
    {
        if (!isspace((unsigned char)ch))
        {
            has_content = 1;
            break;
        }
    }

    fclose(fp);

    if (!has_content)
    {
        printf("%s: Empty file.\n", file_name);
        return 0;
    }

    return 1;
}

//Check whether file is already indexed

int is_file_already_present(hash_t hash_table[],
                            const char *file_name)
{
    int i;

    main_node *main_ptr;
    sub_node *sub_ptr;

    for (i = 0; i < SIZE; i++)
    {
        main_ptr = hash_table[i].link;

        while (main_ptr != NULL)
        {
            sub_ptr = main_ptr->sub_link;

            while (sub_ptr != NULL)
            {
                if (strcmp(sub_ptr->file_name,
                           file_name) == 0)
                {
                    return 1;
                }

                sub_ptr = sub_ptr->link;
            }

            main_ptr = main_ptr->link;
        }
    }

    return 0;
}

//Insert word into hash table

int insert_word(hash_t hash_table[], const char *word, const char *file_name, int occurrences)
{
    int index;

    main_node *main_ptr;
    main_node *new_main;

    sub_node *sub_ptr;
    sub_node *new_sub;

    if (word == NULL || file_name == NULL || occurrences <= 0)
    {
        return 0;
    }

    index = hash_function(word);

    main_ptr = hash_table[index].link;

    //Search for existing main node

    while (main_ptr != NULL)
    {
        if (strcmp(main_ptr->word, word) == 0)
            break;

        main_ptr = main_ptr->link;
    }

    //Create main node if word is new

    if (main_ptr == NULL)
    {
        new_main = malloc(sizeof(main_node));

        if (new_main == NULL)
            return 0;

        new_main->word = malloc(strlen(word) + 1);

        if (new_main->word == NULL)
        {
            free(new_main);
            return 0;
        }

        strcpy(new_main->word, word);

        new_main->file_count = 0;
        new_main->sub_link = NULL;

        //Handle hash collision using linked list

        new_main->link = hash_table[index].link;

        hash_table[index].link = new_main;

        main_ptr = new_main;
    }

    //Search for existing filename

    sub_ptr = main_ptr->sub_link;

    while (sub_ptr != NULL)
    {
        if (strcmp(sub_ptr->file_name,
                   file_name) == 0)
        {
            //Same word, same file

            sub_ptr->word_count += occurrences;

            return 1;
        }

        sub_ptr = sub_ptr->link;
    }

    //Same word, different file: create subnode

    new_sub = malloc(sizeof(sub_node));

    if (new_sub == NULL)
        return 0;

    new_sub->file_name = malloc(strlen(file_name) + 1);

    if (new_sub->file_name == NULL)
    {
        free(new_sub);
        return 0;
    }

    strcpy(new_sub->file_name, file_name);

    new_sub->word_count = occurrences;
    new_sub->link = NULL;

    //Insert subnode at end 

    if (main_ptr->sub_link == NULL)
    {
        main_ptr->sub_link = new_sub;
    }
    else
    {
        sub_ptr = main_ptr->sub_link;

        while (sub_ptr->link != NULL)
        {
            sub_ptr = sub_ptr->link;
        }

        sub_ptr->link = new_sub;
    }

    main_ptr->file_count++;

    return 1;
}

//Read and process one text file 

int process_file(hash_t hash_table[],
                 const char *file_name)
{
    FILE *fp;

    char word[WORD_LEN];

    int ch;
    int length = 0;
    int inserted = 0;

    fp = fopen(file_name, "r");

    if (fp == NULL)
        return 0;

    while ((ch = fgetc(fp)) != EOF)
    {
        if (isalnum((unsigned char)ch) || ch == '_')
        {
            if (length < WORD_LEN - 1)
            {
                word[length++] =
                    (char)tolower((unsigned char)ch);
            }
        }
        else if (length > 0)
        {
            word[length] = '\0';

            if (!insert_word(hash_table,
                             word,
                             file_name,
                             1))
            {
                fclose(fp);
                return 0;
            }

            inserted++;
            length = 0;
        }
    }

    //Process final word 

    if (length > 0)
    {
        word[length] = '\0';

        if (!insert_word(hash_table,
                         word,
                         file_name,
                         1))
        {
            fclose(fp);
            return 0;
        }

        inserted++;
    }

    fclose(fp);

    return inserted > 0;
}

//Create complete database

int create_database(int argc, char *argv[], hash_t hash_table[])
{
    int i;
    int added = 0;

    for (i = 1; i < argc; i++)
    {
        if (!is_valid_text_file(argv[i]))
            continue;

        if (is_file_already_present(hash_table,
                                    argv[i]))
        {
            printf("%s: Duplicate file.\n", argv[i]);
            continue;
        }

        if (process_file(hash_table, argv[i]))
        {
            printf("%s: Indexed successfully.\n",
                   argv[i]);

            added++;
        }
        else
        {
            printf("%s: No words indexed or memory error.\n",
                   argv[i]);
        }
    }

    return added;
}

//Free all allocated database memory 

void free_database(hash_t hash_table[])
{
    int i;

    main_node *main_ptr;
    main_node *main_temp;

    sub_node *sub_ptr;
    sub_node *sub_temp;

    for (i = 0; i < SIZE; i++)
    {
        main_ptr = hash_table[i].link;

        while (main_ptr != NULL)
        {
            main_temp = main_ptr;

            sub_ptr = main_ptr->sub_link;

            while (sub_ptr != NULL)
            {
                sub_temp = sub_ptr;

                sub_ptr = sub_ptr->link;

                free(sub_temp->file_name);
                free(sub_temp);
            }

            main_ptr = main_ptr->link;

            free(main_temp->word);
            free(main_temp);
        }

        hash_table[i].link = NULL;
    }
}
