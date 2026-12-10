#include <stdio.h>
#include "header.h"

#define CYAN "\033[36m"
#define WHITE "\033[37m"

void Display_database(hash_t *ht)
{
    
    printf("------------------------------------------------------------------------------------------------------------------\n\n");
    printf("                                                   DATABASE                                                 \n\n");
    printf("------------------------------------------------------------------------------------------------------------------\n");
    printf(CYAN"Index.No\t\t Word\t\t  File_count\t\t\t File_name\t\t   Word_count\t\t\n"WHITE);
    for(int i=0;i<HASH_SIZE;i++)
    {
        mainnode_t *main_temp = ht->array[i];
        while(main_temp != NULL)
        {
            subnode_t *sub_temp = main_temp->sublink;
            while(sub_temp != NULL)
            {

                printf("%d\t\t\t%s\t\t\t%d\t\t\t%s\t\t\t%d\n",i,main_temp->word,main_temp->file_count,sub_temp->f_name,sub_temp->word_count);

                sub_temp = sub_temp->link;
            }
            
            main_temp = main_temp->link;
        }
        
    }

}