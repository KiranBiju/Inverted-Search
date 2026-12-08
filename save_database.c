#include "inverted_search.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//Save database into backup file 

int save_database(hash_t hash_table[])
{
    FILE *fp;

    int i;
    int records = 0;

    main_node *main_ptr;
    sub_node *sub_ptr;

    fp = fopen(BACKUP_FILE, "w");

    if (fp == NULL)
    {
        perror("fopen");
        return 0;
    }

    for (i = 0; i < SIZE; i++)
    {
        main_ptr = hash_table[i].link;

        while (main_ptr != NULL)
        {
            /*
             * Format:
             * #index;word;filecount;
             * filename;wordcount;...
             */

            if (fprintf(fp, "#%d;%s;%d",
                        i,
                        main_ptr->word,
                        main_ptr->file_count) < 0)
            {
                fclose(fp);
                return 0;
            }

            sub_ptr = main_ptr->sub_link;

            while (sub_ptr != NULL)
            {
                if (fprintf(fp, ";%s;%d",
                            sub_ptr->file_name,
                            sub_ptr->word_count) < 0)
                {
                    fclose(fp);
                    return 0;
                }

                sub_ptr = sub_ptr->link;
            }

            if (fputc('\n', fp) == EOF)
            {
                fclose(fp);
                return 0;
            }

            records++;

            main_ptr = main_ptr->link;
        }
    }

    if (fclose(fp) != 0)
        return 0;

    printf("%d word records saved.\n", records);

    return 1;
}

//Load backup into a temporary database first 

int load_database(hash_t hash_table[])
{
    FILE *fp;

    hash_t temp_table[SIZE];

    char line[8192];

    char *token;
    char *word;
    char *file_name;

    char *endptr;

    long index_value;
    long file_count;
    long word_count;

    int i;
    int records = 0;
    int valid;
    int ch;

    fp = fopen(BACKUP_FILE, "r");

    if (fp == NULL)
    {
        printf("Backup file not found.\n");
        return 0;
    }

    initialize_hash_table(temp_table);

    while (fgets(line, sizeof(line), fp) != NULL)
    {
        //Each database record must begin with

        if (line[0] != '#')
        {
            valid = 0;
            goto error;
        }

        // Extract hash index 

        token = strtok(line, ";\n\r");

        if (token == NULL || token[0] != '#')
        {
            valid = 0;
            goto error;
        }

        index_value = strtol(token + 1, &endptr, 10);

        if (*endptr != '\0' || index_value < 0 || index_value >= SIZE)
        {
            valid = 0;
            goto error;
        }

        /* Extract word */

        word = strtok(NULL, ";\n\r");

        if (word == NULL || word[0] == '\0')
        {
            valid = 0;
            goto error;
        }

        //Verify that word belongs to this hash index

        if (hash_function(word) != index_value)
        {
            valid = 0;
            goto error;
        }

        //Extract file count 

        token = strtok(NULL, ";\n\r");

        if (token == NULL)
        {
            valid = 0;
            goto error;
        }

        file_count = strtol(token, &endptr, 10);

        if (*endptr != '\0' || file_count <= 0 || file_count > 4096)
        {
            valid = 0;
            goto error;
        }

        //Extract filename and word count pairs 

        for (i = 0; i < file_count; i++)
        {
            file_name = strtok(NULL, ";\n\r");

            if (file_name == NULL || file_name[0] == '\0')
            {
                valid = 0;
                goto error;
            }

            token = strtok(NULL, ";\n\r");

            if (token == NULL)
            {
                valid = 0;
                goto error;
            }

            word_count = strtol(token, &endptr, 10);

            if (*endptr != '\0' || word_count <= 0 || word_count > 999999999)
            {
                valid = 0;
                goto error;
            }

            if (!insert_word(temp_table, word, file_name, (int)word_count))
            {
                valid = 0;
                goto error;
            }
        }

        //No additional fields are allowed 

        if (strtok(NULL, ";\n\r") != NULL)
        {
            valid = 0;
            goto error;
        }

        records++;
    }

    //Check for file read error 

    if (ferror(fp))
    {
        valid = 0;
        goto error;
    }

    fclose(fp);

    if (records == 0)
    {
        free_database(temp_table);
        printf("Backup file contains no database records.\n");
        return 0;
    }

    /*
     * Only replace the existing database
     * after the complete backup is validated.
     */

    free_database(hash_table);

    for (i = 0; i < SIZE; i++)
    {
        hash_table[i].link = temp_table[i].link;
        temp_table[i].link = NULL;
    }

    printf("%d records loaded.\n", records);

    return 1;

error:

    ch = ferror(fp);
    (void)ch;

    fclose(fp);

    free_database(temp_table);

    printf("Invalid or corrupted backup file.\n");

    return 0;
}
