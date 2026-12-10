#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "header.h"

#define RED "\033[31m"
#define GREEN "\033[32m"
#define WHITE "\033[37m"

int main(int argc, char *argv[])
{
    FILE *fptr;
    int i, j, ch;

    hash_t ht;
    initialize_database(&ht);

    filenames_t *head = NULL;
    filenames_t *tail = NULL;

    // Step 1: Check command-line arguments
    if(argc < 2)
    {
        printf(RED"Error: Pass at least one file\n"WHITE);
        return 1;
    }

    // Step 2: Validate .txt extension
    for(i = 1; i < argc; i++)
    {
        int len = strlen(argv[i]);

        if(len < 4 || strcmp(argv[i] + len - 4, ".txt") != 0)
        {
            printf(RED"Error: %s should have .txt extension\n"WHITE, argv[i]);
            return 1;
        }
    }

    printf(GREEN"File extension validation successful\n"WHITE);

    // Step 3: Check duplicate files
    for(i = 1; i < argc; i++)
    {
        for(j = i + 1; j < argc; j++)
        {
            if(strcmp(argv[i], argv[j]) == 0)
            {
                printf(RED"Error: Duplicate file %s is not allowed\n"WHITE, argv[i]);
                return 1;
            }
        }
    }

    printf(GREEN"Duplicate file validation successful\n"WHITE);

    // Step 4: Check file existence and Step 5: Empty file validation
    for(i = 1; i < argc; i++)
    {
        fptr = fopen(argv[i], "r");

        if(fptr == NULL)
        {
            printf(RED"Error: File %s does not exist or cannot be opened\n"WHITE, argv[i]);
            return 1;
        }

        // Check whether file is empty
        ch = fgetc(fptr);

        if(ch == EOF)
        {
            printf(RED"Error: File %s is empty\n"WHITE, argv[i]);
            fclose(fptr);
            return 1;
        }

        fclose(fptr);
    }

    printf(GREEN"All file validations successful\n"WHITE);


    for (i = 1; i < argc; i++)
    {
        filenames_t *new_node = malloc(sizeof(filenames_t));

        if (new_node == NULL)
        {
            printf("Memory allocation failed\n");
            return 1;
        }

        strcpy(new_node->filename, argv[i]);
        new_node->link = NULL;

        if (head == NULL)
        {
            head = new_node;
            tail = new_node;
        }
        else
        {
            tail->link = new_node;
            tail = new_node;
        }
    }

    int choice;
    char str[100];
    while(1)
    {
        printf("\n----- INVERTED SEARCH MENU -----\n");
        printf("1. Create Database\n");
        printf("2. Display Database\n");
        printf("3. Search\n");
        printf("4. Save Database\n");
        printf("5. Update Database\n");
        printf("6. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                if(create_database(&ht,head) == 1)
                {
                    printf("Database created successfully\n");
                }
                else
                {
                    printf("Database creation failed\n");
                }
                break;

            case 2:
                Display_database(&ht);
                break;

            case 3:
                printf("Enter the word to search: ");
                scanf("%s", str);
                search(str,&ht);
                break;

            case 4:
                save(&ht);
                printf("Database saved successfully\n");
                break;
            
            case 5:
                update_database(&ht);
                break;

            case 6:
                printf("Exiting the program...\n");
                return 0;

            default:
                printf("Enter a valid option\n");
                break;
        }
    }


    return 0;
}