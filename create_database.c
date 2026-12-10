#include <stdio.h>
#include <string.h>
#include "header.h"
#include <ctype.h>
#include <stdlib.h>

int hash_function(char *word)
{
    return tolower((unsigned char)word[0]) - 'a';
}

int create_database(hash_t *ht, filenames_t *head)
{
    filenames_t *temp = head;
    FILE *fptr;
    char word[WORD_SIZE];

    while (temp != NULL)
    {
        fptr = fopen(temp->filename, "r");

        if (fptr == NULL)
        {
            printf("Unable to open file\n");
            return 0;
        }

        // Read each word from the current file
        while (fscanf(fptr, "%49s", word) == 1)
        {
            // Convert word to lowercase
            for (int i = 0; word[i] != '\0'; i++)
            {
                word[i] = tolower((unsigned char)word[i]);
            }

            // Ignore words that don't start with a letter
            if (!isalpha((unsigned char)word[0]))
                continue;

            // Find hash index
            int index = hash_function(word);

            mainnode_t *main_temp = ht->array[index];

            // Search for the word in the main node list
            while (main_temp != NULL)
            {
                if (strcmp(main_temp->word, word) == 0)
                    break;

                main_temp = main_temp->link;
            }

            // CASE 1: Word does not exist
            if (main_temp == NULL)
            {
                mainnode_t *new_main = create_mainnode(word);
                subnode_t *new_sub = create_subnode(temp->filename);

                if (new_main == NULL || new_sub == NULL)
                {
                    free(new_main);
                    free(new_sub);
                    fclose(fptr);
                    return 0;
                }

                // Connect main node to subnode
                new_main->sublink = new_sub;

                // Insert main node into hash table
                new_main->link = ht->array[index];
                ht->array[index] = new_main;
            }

            // CASE 2: Word already exists
            else
            {
                subnode_t *sub_temp = main_temp->sublink;

                // Search for the current filename
                while (sub_temp != NULL)
                {
                    if (strcmp(sub_temp->f_name, temp->filename) == 0)
                        break;

                    sub_temp = sub_temp->link;
                }

                // CASE 2A: Same word, same file
                if (sub_temp != NULL)
                {
                    sub_temp->word_count++;
                }

                // CASE 2B: Same word, different file
                else
                {
                    subnode_t *new_sub =
                        create_subnode(temp->filename);

                    if (new_sub == NULL)
                    {
                        fclose(fptr);
                        return 0;
                    }

                    // Connect new subnode to existing subnode list
                    sub_temp = main_temp->sublink;

                    while (sub_temp->link != NULL)
                    {
                        sub_temp = sub_temp->link;
                    }

                    sub_temp->link = new_sub;

                    // Increase number of files containing this word
                    main_temp->file_count++;
                }
            }
        }

        fclose(fptr);
        temp = temp->link;
    }

    return 1;
}

mainnode_t *create_mainnode(char *word)
{
    mainnode_t *main_node = malloc(sizeof(mainnode_t));

    if(main_node == NULL)
    {
        printf("Memory allocation failed\n");
        return NULL;
    }

    strcpy(main_node->word,word);
    main_node->file_count = 1;
    main_node->link = NULL;
    main_node->sublink = NULL;

    return main_node;
}

subnode_t *create_subnode(char *filename)
{
    subnode_t *sub_node = malloc(sizeof(subnode_t));
    if(sub_node == NULL)
    {
        printf("Memory allocation failed for subnode\n");
        return NULL;
    }

    strcpy(sub_node->f_name,filename);
    sub_node->word_count = 1;
    sub_node->link = NULL;

    return sub_node;

}