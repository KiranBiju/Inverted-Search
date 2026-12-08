#include "inverted_search.h"
#include <ctype.h>
#include <stdio.h>
#include <string.h>

void search_database(hash_t hash_table[])
{
    char word[WORD_LEN];

    int i;
    int valid = 1;

    main_node *main_ptr;
    sub_node *sub_ptr;

    printf("Enter the word to search: ");

    if (scanf("%99s", word) != 1)
        return;

    //Convert word to lowercase

    for (i = 0; word[i] != '\0'; i++)
    {
        if (!isalnum((unsigned char)word[i]) &&
            word[i] != '_')
        {
            valid = 0;
            break;
        }

        word[i] = (char)tolower((unsigned char)word[i]);
    }

    if (!valid)
    {
        printf("Invalid search word.\n");
        return;
    }

    //Calculate hash index 

    i = hash_function(word);

    //Access corresponding hash-table index 

    main_ptr = hash_table[i].link;

    //Search main-node list 

    while (main_ptr != NULL)
    {
        if (strcmp(main_ptr->word, word) == 0)
            break;

        main_ptr = main_ptr->link;
    }

    //Word not found

    if (main_ptr == NULL)
    {
        printf("Word '%s' not found in database.\n", word);
        return;
    }

    //Display search result 

    printf("\nWord       : %s\n", main_ptr->word);
    printf("Index      : %d\n", i);
    printf("File Count : %d\n", main_ptr->file_count);

    printf("\n%-25s %-15s\n",
           "Filename",
           "Word Count");

    printf("----------------------------------------\n");

    //Traverse subnode list 

    sub_ptr = main_ptr->sub_link;

    while (sub_ptr != NULL)
    {
        printf("%-25s %-15d\n", sub_ptr->file_name, sub_ptr->word_count);
        sub_ptr = sub_ptr->link;
    }
}
