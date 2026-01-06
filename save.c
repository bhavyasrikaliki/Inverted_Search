#include <stdio.h>
#include <string.h>
#include "main.h"


int save_DB(hash hash_table[])
{
    char filename[50];
    printf("Enter filename to save database: ");
    scanf("%s", filename);

    /* Validate extension .txt */
    int len = strlen(filename);
    if (len < 4 || strcmp(filename + len - 4, ".txt") != 0)
    {
        printf("ERROR: File must end with .txt\n");
        return FAILURE;
    }

    FILE *fp = fopen(filename, "w");
    if (fp == NULL)
    {
        printf("ERROR: Unable to open file\n");
        return FAILURE;
    }

    /* Loop through all 27 hash indexes */
    for (int i = 0; i < 27; i++)
    {
        main_node *mtemp = hash_table[i].hash_link;

        while (mtemp)
        {
            /* Count subnodes */
            int file_count = 0;
            sub_node *ctemp = mtemp->sub_link;
            while (ctemp)
            {
                file_count++;
                ctemp = ctemp->sub_link;
            }

            /* Start format */
            fprintf(fp, "#%d;%s;%d;", i, mtemp->word, file_count);

            /* Write all filenames + count */
            sub_node *stemp = mtemp->sub_link;
            while (stemp)
            {
                fprintf(fp, "%s;%d;", stemp->file_name, stemp->word_count);
                stemp = stemp->sub_link;
            }

            /* End format */
            fprintf(fp, "#\n");

            mtemp = mtemp->main_link;
        }
    }

    fclose(fp);

    return SUCCESS;
}
