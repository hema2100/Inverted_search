#ifndef INVERTED_SEARCH_H
#define INVERTED_SEARCH_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define SUCCESS 0
#define FAILURE -1
#define HT_SIZE 27

typedef struct main_node
{
    char word[50];
    int file_count;
    struct sub_node *sub_link;
    struct main_node *main_link;

} main_node;

typedef struct sub_node
{
    char file_name[50];
    int word_count;
    struct sub_node *sub_link;

} sub_node;

typedef struct file_list
{
    char file_name[50];
    struct file_list *link;

} file_list;

typedef struct main_node *HT_arr[HT_SIZE];

/* Command line argument validation */
int cla_validation(int argc, char *argv[], file_list **head);

/* Hash function */
int hash_function(char *word);

/* Database operations */
int create_database(file_list *head, main_node *HT[]);
int display_database(main_node *HT[]);
int search(main_node *HT[]);
int save_database(main_node *HT[]);
int update_database(main_node *HT[]);
int insert_at_first(main_node **main, sub_node **sub, char *file_name);
/* Print file list */
void print_list(file_list *head);
void free_database(main_node *HT[]);
void free_file_list(file_list **head);

#endif
