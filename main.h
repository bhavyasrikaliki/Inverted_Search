#ifndef MAIN
#define MAIN

#define SUCCESS 0
#define FAILURE 1

typedef struct file_node 
{
    char file_name[20];
    struct file_node *file_link;
} file_list;

typedef struct sub_node_tag 
{
    char file_name[20];
    int word_count;   
    struct sub_node_tag *sub_link;
} sub_node;

typedef struct main_node_tag
{
    char word[20];
    int file_count;  
    struct main_node_tag *main_link;
    struct sub_node_tag *sub_link;
} main_node;

typedef struct hash_node_tag 
{
    int index;
    int data;
    main_node *hash_link;
} hash;

// Function prototypes
int read_and_validate(int argc, char *argv[]);
int insert_file_name(char *filename);
int create_hash_table(hash *arr, int size);
int update_DB(hash hash_table[]);
int create_DB(hash hash_table[]);
void display_DB(hash hash_table[]);
void search_DB(hash hash_table[]);
int save_DB(hash hash_table[]);
main_node *create_main_node(char *word);
sub_node *create_sub_node(char *filename);

#endif
