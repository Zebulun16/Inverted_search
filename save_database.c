#include <stdio.h>
#include "header.h"

void save(hash_t *ht)
{
    char filename[100];

    printf("Enter the backup filename: ");
    scanf("%99s", filename);

    // Step 1: Open the file
    FILE *fptr = fopen(filename, "w");

    if (fptr == NULL)
    {
        printf("Error: Unable to open file\n");
        return;
    }

    // Step 2: Traverse all hash table indexes
    for (int i = 0; i < HASH_SIZE; i++)
    {
        mainnode_t *main_temp = ht->array[i];

        // Step 3: Traverse main nodes
        while (main_temp != NULL)
        {
            // Save index, word and file count
            fprintf(fptr, "%d;%s;%d;",
                    i,
                    main_temp->word,
                    main_temp->file_count);

            // Step 4: Traverse subnodes
            subnode_t *sub_temp = main_temp->sublink;

            while (sub_temp != NULL)
            {
                // Save filename and word count
                fprintf(fptr, "%s;%d;",
                        sub_temp->f_name,
                        sub_temp->word_count);

                sub_temp = sub_temp->link;
            }

            // Move to next line for next word
            fprintf(fptr, "\n");

            main_temp = main_temp->link;
        }
    }

    // Step 5: Close the file
    fclose(fptr);

    printf("Database saved successfully!\n");
}