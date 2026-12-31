
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

#define SUCCESS 0
#define FAILURE -1

#define SIZE 27

typedef struct Node
{
    char filename[30];
    struct Node *link;
}flist;

typedef struct subnode
{
    int word_count;
    char filename[30];
    struct subnode *link;
}subnode_t;

typedef struct mainnode
{
    char word[25];
    int file_count;
    subnode_t *sublink;
    struct mainnode *link;
}mainnode_t;

int insert_at_last(flist **head, char *data);

void print_list(flist *head);

int delete_element(flist **head, char *data);

int create_database(flist **head,mainnode_t **hash);

int find_index(char *wordb);

int display(mainnode_t **hash);

int search_database(mainnode_t **hash);

int save_database(mainnode_t **hash);

int update_database(mainnode_t **hash,flist **head);

int validate_files(flist **head,char *name);

