#ifndef HEADER_H
#define HEADER_H

#include <stdio.h>
#include <string.h>

#define FNAME_SIZE 100
#define WORD_SIZE 50
#define HASH_SIZE 26





typedef struct sub
{
    int word_count;
    char f_name[FNAME_SIZE];
    struct sub *link;
}subnode_t;

typedef struct file
{
    char filename[FNAME_SIZE];
    struct file *link;
}filenames_t;

typedef struct mainnode
{
    int file_count;
    char word[WORD_SIZE];
    struct mainnode *link;
    struct sub *sublink;
}mainnode_t;

typedef struct hashtable
{
    int index;
    mainnode_t *array[HASH_SIZE];
}hash_t;


int create_database(hash_t *ht, filenames_t *head);
void Display_database(hash_t *ht);
void search(const char *str,hash_t *ht);
void save(hash_t *ht);
void update_database(hash_t *ht);

mainnode_t *create_mainnode(char *word);
subnode_t *create_subnode(char *filename);
int hash_function(char *word);
void initialize_database(hash_t *ht);


#endif

