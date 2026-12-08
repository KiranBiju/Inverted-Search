#include "inverted_search.h"
#include <stdio.h>

void display_database(hash_t hash_table[])
{
    int i;
    int found = 0;

    main_node *main_ptr;
    sub_node *sub_ptr;

    printf("\n");
    printf("---------------------------------------------------------------\n");
    printf("%-8s %-15s %-12s %-18s %-12s\n",
           "Index",
           "Word",
           "File Count",
           "Filename",
           "Word Count");

    printf("---------------------------------------------------------------\n");

    for (i = 0; i < SIZE; i++)
    {
        main_ptr = hash_table[i].link;

        while (main_ptr != NULL)
        {
            found = 1;

            sub_ptr = main_ptr->sub_link;

            while (sub_ptr != NULL)
            {
                printf("%-8d %-15s %-12d %-18s %-12d\n",
                       i,
                       main_ptr->word,
                       main_ptr->file_count,
                       sub_ptr->file_name,
                       sub_ptr->word_count);

                sub_ptr = sub_ptr->link;
            }

            main_ptr = main_ptr->link;
        }
    }

    printf("---------------------------------------------------------------\n");

    if (!found)
    {
        printf("Database is empty.\n");
    }
}
