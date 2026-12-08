#include "inverted_search.h"

#include <stdio.h>
#include <string.h>

int update_database(hash_t hash_table[])
{
    char file_name[FILE_LEN];

    printf("Enter the filename to add: ");

    if (scanf("%255s", file_name) != 1)
        return 0;

    //Validate file 

    if (!is_valid_text_file(file_name))
    {
        printf("Invalid file.\n");
        return 0;
    }

    //Check duplicate filename 

    if (is_file_already_present(hash_table, file_name))
    {
        printf("File already exists in database.\n");
        return 0;
    }

    //Process and insert new file contents 

    if (!process_file(hash_table, file_name))
    {
        printf("Unable to process file.\n");
        return 0;
    }

    printf("%s added successfully.\n", file_name);

    return 1;
}
