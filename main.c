/*
Documentation:
Name : K. Bhavya
Project Name : INVERTED SEARCH
Description : This project implements an inverted search using a hash table.
              It processes multiple text files and stores each word along with
              the files names and word counts.The project supports creating, 
              searching, displaying, saving,and updating the database through 
              a menu-driven interface.
Date : 15-12-2025
sample I/O : 
./a.out f1.txt f2.txt f3.txt
f1.txt : Inserted Successfully.
f2.txt : Inserted Successfully.
f3.txt : Inserted Successfully.
Hash table created successfully.

==== DATABASE MENU ====
1. Create DB
2. Search DB
3. Display DB
4. Update DB
5. Save DB
6. Exit
Enter your choice: 1
Database created successfully.

==== DATABASE MENU ====
1. Create DB
2. Search DB
3. Display DB
4. Update DB
5. Save DB
6. Exit
Enter your choice: 2
Enter the word to search: how

WORD FOUND!
Word: how
Appears in 2 file(s):
 → f2.txt : 1 times
 → f3.txt : 1 times

==== DATABASE MENU ====
1. Create DB
2. Search DB
3. Display DB
4. Update DB
5. Save DB
6. Exit
Enter your choice: 3
Index  Word          File_Count  File_Name     Word_Count
---------------------------------------------------------------
0      are           2           f2.txt        1
                                 f3.txt        1
0      and           1           f3.txt        1
3      day           1           f3.txt        1
6      good          1           f1.txt        1
6      Good          1           f2.txt        1
7      hi            1           f1.txt        2
7      hello         1           f1.txt        2
7      hii           1           f1.txt        1
7      how           2           f2.txt        1
                                 f3.txt        1
7      How           1           f3.txt        1
12     morning       2           f1.txt        1
                                 f2.txt        1
19     the           1           f3.txt        1
22     welcome       1           f2.txt        1
22     was           1           f3.txt        1
24     you           2           f2.txt        1
                                 f3.txt        1

==== DATABASE MENU ====
1. Create DB
2. Search DB
3. Display DB
4. Update DB
5. Save DB
6. Exit
Enter your choice: 6
Exiting...

*/
#include <stdio.h>
#include <stdlib.h>
#include "main.h"

file_list *head = NULL;   // define head only once
int update_done = 0;      // define update_done only once
int create_done = 0;      // define create_done only once


int main(int argc, char *argv[])
{
    int choice;

    if (argc < 2) 
    {
        printf("Usage: %s <file1.txt> <file2.txt> ...\n", argv[0]);
        return FAILURE;
    }

    /* ---------------- VALIDATE + INSERT FILE NAMES ---------------- */
    if (read_and_validate(argc - 1, &argv[1]) != SUCCESS) 
    {
        return FAILURE;
    }

    // Print all successfully inserted files
    file_list *temp = head;
    while (temp != NULL) 
    {
        printf("%s : Inserted Successfully.\n", temp->file_name);
        temp = temp->file_link;
    }

    //create hash table
    hash hash_table[27];
    if (create_hash_table(hash_table, 27) != SUCCESS) 
    {
        printf("Hash table creation failed.\n");
        return FAILURE;
    }

    printf("Hash table created successfully.\n");

    //Menu
    while (1) 
    {
        printf("\n==== DATABASE MENU ====\n");
        printf("1. Create DB\n");
        printf("2. Search DB\n");
        printf("3. Display DB\n");
        printf("4. Update DB\n");
        printf("5. Save DB\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) 
        {
            case 1:  // CREATE DB
                if (create_done == 1)
                {
                    printf("CREATE already done once. Cannot CREATE again.\n");
                    break;
                }

                if (create_DB(hash_table) == SUCCESS)
                {
                    printf("Database created successfully.\n");
                    create_done = 1;
                }
                else
                    printf("Database creation failed.\n");

                break;

            case 2:  // SEARCH
                search_DB(hash_table);
                break;

            case 3:  // DISPLAY
                display_DB(hash_table);
                break;

            case 4:  // UPDATE DB
                if (update_done == 1)
                {
                    printf("UPDATE already done once. Cannot UPDATE again.\n");
                    break;
                }

                if (update_DB(hash_table) == SUCCESS)
                {
                    printf("Database updated successfully.\n");
                    update_done = 1;
                }
                else
                    printf("Update failed.\n");

                break;

            case 5:  // SAVE
                if (save_DB(hash_table) == SUCCESS)
                    printf("Database saved successfully.\n");
                else
                    printf("Failed to save database.\n");
                break;

            case 6:   // EXIT
                printf("Exiting...\n");
                return SUCCESS;

            default:
                printf("Invalid option.\n");
        }
    }

    return SUCCESS;
}
