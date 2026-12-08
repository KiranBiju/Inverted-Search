
#include "inverted_search.h"
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    hash_t hash_table[SIZE];
    int choice;
    int database_ready = 0;

    initialize_hash_table(hash_table);

    printf("\n====================================\n");
    printf("          INVERTED SEARCH\n");
    printf("====================================\n");

    if (argc > 1)
    {
        printf("Input files received: %d\n", argc - 1);
    }
    else
    {
        printf("No input files received.\n");
    }

    while (1)
    {
        printf("\n--------------- MENU ---------------\n");
        printf("1. Create Database\n");
        printf("2. Display Database\n");
        printf("3. Search Database\n");
        printf("4. Save Database\n");
        printf("5. Update Database\n");
        printf("6. Load Database\n");
        printf("7. Exit\n");
        printf("------------------------------------\n");

        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            int ch;

            while ((ch = getchar()) != '\n' && ch != EOF)
                ;

            printf("Invalid input.\n");
            continue;
        }

        switch(choice)
        {
            case 1:
                if (database_ready)
                {
                    printf("Database already exists.\n");
                    printf("Use Update Database instead.\n");
                }
                else if (argc <= 1)
                {
                    printf("No input files available.\n");
                    printf("Run: ./inverted_search f1.txt f2.txt\n");
                }
                else
                {
                    if (create_database(argc, argv, hash_table))
                    {
                        database_ready = 1;
                        printf("Database created successfully.\n");
                    }
                    else
                    {
                        printf("Database creation failed.\n");
                    }
                }
                break;

            case 2:
                display_database(hash_table);
                break;

            case 3:
                search_database(hash_table);
                break;

            case 4:
                if (save_database(hash_table))
                    printf("Database saved successfully.\n");
                else
                    printf("Database saving failed.\n");
                break;

            case 5:
                if (update_database(hash_table))
                {
                    database_ready = 1;
                    printf("Database updated successfully.\n");
                }
                else
                {
                    printf("Database update failed.\n");
                }
                break;

            case 6:
                if (load_database(hash_table))
                {
                    database_ready = 1;
                    printf("Backup loaded successfully.\n");
                }
                else
                {
                    printf("Unable to load backup.\n");
                }
                break;

            case 7:
                free_database(hash_table);

                printf("Exiting Inverted Search.\n");
                return 0;

            default:
                printf("Invalid choice. Try again.\n");
        }
    }
}
