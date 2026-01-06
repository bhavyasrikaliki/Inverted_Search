#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "main.h"

/*----- Insert file name -----*/
int insert_file_name(char *filename) 
{
    extern file_list *head;
    file_list *new_node = malloc(sizeof(file_list));
    if (new_node == NULL)
    { 
       return FAILURE;
    }
    strcpy(new_node->file_name, filename);
    new_node->file_link = NULL;

    if (head == NULL) 
    {
        head = new_node;
        return SUCCESS;
    }

    file_list *temp = head;
    while (temp->file_link != NULL) temp = temp->file_link;
    temp->file_link = new_node;

    return SUCCESS;
}
/*----- Read and validate files -----*/
int read_and_validate(int argc, char *argv[]) 
{
    int inserted_any = 0;
    for (int i = 0; i < argc; i++) 
    {
        char *fname = argv[i];
        char *ext = strrchr(fname, '.');
        if (!ext || strcmp(ext, ".txt") != 0) 
        {
            printf("%s : INVALID EXTENSION\n", fname);
            return FAILURE;
        }
        FILE *fp = fopen(fname, "r");
        if (fp == NULL) 
        {
            printf("%s : FILE NOT FOUND\n", fname);
            return FAILURE;
        }
        fseek(fp, 0, SEEK_END);
        if (ftell(fp) == 0) 
        {
            printf("%s : FILE EMPTY\n", fname);
            fclose(fp);
            continue;
        }
        fclose(fp);

        int duplicate = 0;
        for (int j = 0; j < i; j++)
        {    
            if (strcmp(argv[j], fname) == 0)
            { 
               duplicate = 1;
            }
        }
        if (duplicate)
        {
            printf("%s is Duplicate\n",fname);
            continue;
        } 

        if (insert_file_name(fname) == SUCCESS)
        { 
           inserted_any = 1;
        }
    }
    return inserted_any ? SUCCESS : FAILURE;
}

/*----- Create hash table -----*/
int create_hash_table(hash *arr, int size) 
{
    for (int i = 0; i < size; i++) 
    {
        arr[i].index = i;
        arr[i].data = -1;
        arr[i].hash_link = NULL;
    }
    return SUCCESS;
}

/*----- Create main node -----*/
main_node *create_main_node(char *word) 
{
    main_node *new = malloc(sizeof(main_node));
    if(new == NULL)
    {
       return NULL;
    }
    strcpy(new->word, word);
    new->file_count = 1;
    new->main_link = NULL;
    new->sub_link = NULL;
    return new;
}

/*----- Create sub node -----*/
sub_node *create_sub_node(char *filename) 
{
    sub_node *new = malloc(sizeof(sub_node));
    if(new==NULL)
    {
       return NULL;
    }
    strcpy(new->file_name, filename);
    new->word_count = 1;
    new->sub_link = NULL;
    return new;
}
