#include <stdio.h>
#include <string.h>
#include "main.h"

void search_DB(hash hash_table[])
{
    char word[50];
    printf("Enter the word to search: ");
    scanf("%s", word);

    int index;
    char ch = word[0];

    if (ch >= 'A' && ch <= 'Z')
        index = ch - 'A';
    else if (ch >= 'a' && ch <= 'z')
        index = ch - 'a';
    else
        index = 26;  // special / digits

    main_node *mtemp = hash_table[index].hash_link;

    // Search in main node list
    while (mtemp != NULL)
    {
        if (strcmp(mtemp->word, word) == 0)
        {
            printf("\nWORD FOUND!\n");
            printf("Word: %s\n", mtemp->word);
            printf("Appears in %d file(s):\n", mtemp->file_count);

            sub_node *stemp = mtemp->sub_link;

            while (stemp != NULL)
            {
                printf(" → %s : %d times\n",stemp->file_name,stemp->word_count);
                stemp = stemp->sub_link;
            }

            return;
        }
        mtemp = mtemp->main_link;
    }

    printf("\nWord NOT found in database.\n");
}
