#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "header.h"

void search(const char str[], hash_t *ht)
{
    char word[WORD_SIZE];

    // Copy search word
    strcpy(word, str);

    // Convert copied word to lowercase
    for (int i = 0; word[i] != '\0'; i++)
    {
        word[i] = tolower((unsigned char)word[i]);
    }

    // Calculate hash index
    int index = hash_function(word);

    if (index < 0 || index >= HASH_SIZE)
    {
        printf("Word not found\n");
        return;
    }

    // Access the corresponding hash index
    mainnode_t *main_temp = ht->array[index];

    // Search for the word
    while (main_temp != NULL)
    {
        if (strcmp(word, main_temp->word) == 0)
        {
            printf("\nWord found: %s\n", main_temp->word);
            printf("File count: %d\n", main_temp->file_count);

            subnode_t *sub_temp = main_temp->sublink;

            while (sub_temp != NULL)
            {
                printf("Filename: %s\tWord count: %d\n",
                       sub_temp->f_name,
                       sub_temp->word_count);

                sub_temp = sub_temp->link;
            }

            return;
        }

        main_temp = main_temp->link;
    }

    printf("Word not found\n");
}