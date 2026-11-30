#ifndef HEADER_H
#define HEADER_H

#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>

#define SUCCESS 0
#define FAILURE -1

#define HASH_SIZE 27

#define MAX_FILE_NAME 256
#define MAX_WORD_SIZE 100

typedef struct file_name_node
{
    char filename[MAX_FILE_NAME];
    struct file_name_node *link;
} FileNameNode;
typedef FileNameNode Flist;

typedef struct sub_node
{
    char filename[MAX_FILE_NAME];
    int w_count;
    struct sub_node *link;
}sub_node;

typedef struct main_node
{
    char word[MAX_WORD_SIZE];
    int f_count;
    sub_node *sub_link;
    struct main_node *link;
}main_node;

typedef  struct hash
{
    int index;
    main_node *link;
}hash_t;

int cla_validation(int argc, char *argv[], FileNameNode **head);

int insert_at_last(FileNameNode **head, const char *filename);
void print_list(FileNameNode *head);
int create_database(Flist *head, hash_t HT_arr[]);
void display_database(hash_t HT_arr[]);
int search_database(hash_t HT_arr[], const char *word);
int save_database(hash_t HT_arr[], const char *filename);
int update_database(Flist *head, hash_t HT_arr[], const char *filename);

#endif



