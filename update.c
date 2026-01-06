#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "main.h"

extern int update_done;
extern int create_done;
extern file_list *head;

int update_DB(hash hash_table[])
{
    char filename[50];
    FILE *fp;

    /* -------- RULE CHECK -------- */
    if (create_done == 1)
    {
        printf("ERROR: CREATE is already done. UPDATE is NOT allowed.\n");
        return FAILURE;
    }

    if (update_done == 1)
    {
        printf("ERROR: UPDATE already done once. UPDATE cannot be repeated.\n");
        return FAILURE;
    }

    /* Ask file */
    printf("Enter DB filename to update: ");
    scanf("%s", filename);

    fp = fopen(filename, "r");
    if (fp == NULL)
    {
        printf("ERROR: Unable to open DB file.\n");
        return FAILURE;
    }

    // Check if file is empty
    fseek(fp, 0, SEEK_END);
    long size = ftell(fp);
    rewind(fp);

    if (size == 0) 
    {
        printf("ERROR: %s is EMPTY!\n", filename);
        printf("NOTE:first do create_DB then do update_DB\n");
        fclose(fp);
        return FAILURE;
    }


    int index, filecount;
    char word[50], temp_index[10], temp_filecount[10];

    /* Start reading */
    while (1)
    {
        int ch = fgetc(fp);
        if (ch == EOF)
        {
            break;
        }

        /* Every record MUST begin with '#' */
        if (ch != '#')
        {
            continue;   // skip garbage or newlines
        }

        /* Now read one full main record */
        if (fscanf(fp, "%[^;];%[^;];%[^;];",temp_index, word, temp_filecount) != 3)
        {
            break;
        }
        index = atoi(temp_index);
        filecount = atoi(temp_filecount);

        /* CREATE MAIN NODE */
        main_node *mnode = malloc(sizeof(main_node));
        strcpy(mnode->word, word);
        mnode->file_count = filecount;
        mnode->main_link = NULL;
        mnode->sub_link = NULL;

        /* Insert main node to hash */
        if (hash_table[index].hash_link == NULL)
        {
            hash_table[index].hash_link = mnode;
        }
        else
        {
            main_node *t = hash_table[index].hash_link;
            while (t->main_link != NULL)
            {
                t = t->main_link;
            }
            t->main_link = mnode;
        }

        /* READ SUBNODES */
        for (int i = 0; i < filecount; i++)
        {
            sub_node *snode = malloc(sizeof(sub_node));

            if (fscanf(fp, "%[^;];%[^;];",snode->file_name, temp_filecount) != 2)
            {
                printf("ERROR: Malformed subnode.\n");
                free(snode);
                fclose(fp);
                return FAILURE;
            }

            snode->word_count = atoi(temp_filecount);
            snode->sub_link = NULL;

            /* Insert subnode */
            if (mnode->sub_link == NULL)
            {
                mnode->sub_link = snode;
            }
            else
            {
                sub_node *ts = mnode->sub_link;
                while (ts->sub_link)
                {
                    ts = ts->sub_link;
                }
                ts->sub_link = snode;
            }

            /* Remove matched file from file_list */
            file_list *prev = NULL, *ftemp = head;
            while (ftemp)
            {
                if (strcmp(ftemp->file_name, snode->file_name) == 0)
                {
                    if (prev == NULL)
                    {
                        head = ftemp->file_link;
                    }
                    else
                    {
                        prev->file_link = ftemp->file_link;
                    }
                    free(ftemp);
                    break;
                }
                prev = ftemp;
                ftemp = ftemp->file_link;
            }
        }

        /* Consume the last ';#' end-of-record safely */
        while ((ch = fgetc(fp)) != '\n' && ch != EOF)
        {
            if (ch == '#') break;
        }
    }

    fclose(fp);

    update_done = 1;
    printf("UPDATE completed successfully.\n");
    return SUCCESS;
}
