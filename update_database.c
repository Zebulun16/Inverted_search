#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "header.h"

void update_database(hash_t *ht)
{
    char filename[100];
    char buffer[1024];

    printf("Enter the backup filename: ");
    scanf("%99s", filename);

    FILE *fptr = fopen(filename, "r");

    if (fptr == NULL)
    {
        printf("Error: Unable to open backup file\n");
        return;
    }

    // Read one line at a time
    while (fgets(buffer, sizeof(buffer), fptr) != NULL)
    {
        char *token = strtok(buffer, ";");

        if (token == NULL)
            continue;

        // Read hash index
        int index = atoi(token);

        token = strtok(NULL, ";");
        if (token == NULL)
            break;

        // Read word
        mainnode_t *new_main = malloc(sizeof(mainnode_t));

        if (new_main == NULL)
        {
            fclose(fptr);
            return;
        }

        strcpy(new_main->word, token);

        token = strtok(NULL, ";");
        if (token == NULL)
        {
            free(new_main);
            break;
        }

        // Read file count
        new_main->file_count = atoi(token);
        new_main->link = NULL;
        new_main->sublink = NULL;

        // Create subnodes
        subnode_t *prev_sub = NULL;

        for (int i = 0; i < new_main->file_count; i++)
        {
            token = strtok(NULL, ";");

            if (token == NULL)
                break;

            subnode_t *new_sub = malloc(sizeof(subnode_t));

            if (new_sub == NULL)
            {
                fclose(fptr);
                return;
            }

            strcpy(new_sub->f_name, token);

            token = strtok(NULL, ";");

            if (token == NULL)
            {
                free(new_sub);
                break;
            }

            new_sub->word_count = atoi(token);
            new_sub->link = NULL;

            if (new_main->sublink == NULL)
            {
                new_main->sublink = new_sub;
            }
            else
            {
                prev_sub->link = new_sub;
            }

            prev_sub = new_sub;
        }

        // Insert main node into hash table
        if (index >= 0 && index < HASH_SIZE)
        {
            if (ht->array[index] == NULL)
            {
                ht->array[index] = new_main;
            }
            else
            {
                mainnode_t *temp = ht->array[index];

                while (temp->link != NULL)
                {
                    temp = temp->link;
                }

                temp->link = new_main;
            }
        }
        else
        {
            free(new_main);
            fclose(fptr);
            return;
        }
    }

    fclose(fptr);

    printf("Database updated successfully!\n");
}