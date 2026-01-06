#include "main.h"
#include <stdio.h>

void display_DB(hash hash_table[]) 
{
    printf("%-6s %-13s %-11s %-13s %-10s\n",
           "Index", "Word", "File_Count", "File_Name", "Word_Count");
    printf("---------------------------------------------------------------\n");

    for (int i = 0; i < 27; i++) 
    {
        main_node *mtemp = hash_table[i].hash_link;
        while (mtemp != NULL) 
        {
            sub_node *stemp = mtemp->sub_link;
            int first = 1;

            while (stemp != NULL) 
            {
                if (first) 
                {
                    printf("%-6d %-13s %-11d %-13s %-10d\n",
                           i, mtemp->word, mtemp->file_count,
                           stemp->file_name, stemp->word_count);
                    first = 0;
                } 
                else 
                {
                    printf("%-6s %-13s %-11s %-13s %-10d\n",
                           "", "", "", stemp->file_name, stemp->word_count);
                }
                stemp = stemp->sub_link;
            }
            mtemp = mtemp->main_link;
        }
    }
}
