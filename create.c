#include "main.h"
#include <stdio.h>
#include <string.h>

extern int update_done;
extern int create_done;

int create_DB(hash hash_table[]) 
{
    /* ---------------- RULE ENFORCEMENT ---------------- */

    // if (update_done == 0)
    // {
    //     printf("ERROR: You must perform UPDATE before CREATE.\n");
    //     return FAILURE;
    // }

    if (create_done == 1)
    {
        printf("ERROR: CREATE already done. Cannot perform CREATE again.\n");
        return FAILURE;
    }

    /* Mark CREATE done */
    create_done = 1;

    extern file_list *head;
    file_list *temp = head;

    while (temp != NULL) 
    {
        FILE *fp = fopen(temp->file_name, "r");
        if (!fp) 
        {
            temp = temp->file_link;
            continue;
        }

        char word[50];
        while (fscanf(fp, "%s", word) != EOF) 
        {
            int index;
            char ch = word[0];
            if (ch >= 'A' && ch <= 'Z') index = ch - 'A';
            else if (ch >= 'a' && ch <= 'z') index = ch - 'a';
            else index = 26;

            main_node *mtemp = hash_table[index].hash_link;
            main_node *prev_main = NULL;
            int main_found = 0;

            /* SEARCH MAIN NODES */
            while (mtemp != NULL) 
            {
                if (strcmp(mtemp->word, word) == 0) 
                {
                    main_found = 1;
                    break;
                }
                prev_main = mtemp;
                mtemp = mtemp->main_link;
            }

            /* IF MAIN EXISTS */
            if (main_found) 
            {
                sub_node *stemp = mtemp->sub_link;
                sub_node *last_sub = NULL;
                int file_found = 0;

                while (stemp != NULL) 
                {
                    if (strcmp(stemp->file_name, temp->file_name) == 0) 
                    {
                        stemp->word_count++;
                        file_found = 1;
                        break;
                    }
                    last_sub = stemp;
                    stemp = stemp->sub_link;
                }

                if (!file_found) 
                {
                    sub_node *new_sub = create_sub_node(temp->file_name);
                    if (last_sub) last_sub->sub_link = new_sub;
                    else mtemp->sub_link = new_sub;
                    mtemp->file_count++;
                }
            }

            /* IF MAIN DOES NOT EXIST */
            else 
            {
                main_node *new_main = create_main_node(word);
                sub_node *new_sub = create_sub_node(temp->file_name);
                new_main->sub_link = new_sub;

                if (prev_main) 
                    prev_main->main_link = new_main;
                else 
                    hash_table[index].hash_link = new_main;
            }
        }

        fclose(fp);
        temp = temp->file_link;
    }

    return SUCCESS;
}

