#ifndef INVERTED_H
#define INVERTED_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>


#define SUCCESS 1
#define FAILURE 2
#define P_SUCCESS 3

extern int update_status;
extern int create_status;

typedef struct sub_node
{
    int w_count;
    char *f_name;
    struct sub_node *link;

} Sub_node;

typedef struct main_node
{
    char *word;
    int f_count;
    int len;
    Sub_node *S_link;
    struct main_node *M_link;
} Main_node;

typedef struct hash_arr
{
    int index;
    Main_node *link;

} Hash_arr;

typedef struct node
{
    char *f_name;
    struct node *link;
} Node;

int cla_validate(int argc, char *argv[], Node **head);
int create_file_list(Node **head, char *word);
int insert_last(Node **head, char *word);
int print_list(Node *head);
int display_database(Hash_arr *arr, int size);
int create_database(Hash_arr *HT_arr, Node *head);
int create_mainNode(Hash_arr *HT_arr, int index, char *word, char *filename);
int search_database(Hash_arr *arr, char *word);
int save_database(Hash_arr *arr);
int update_database(Hash_arr *arr);
int is_file_already_indexed(Hash_arr *HT_arr, char *filename);

#endif
