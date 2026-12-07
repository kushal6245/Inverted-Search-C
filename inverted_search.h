#ifndef INVERTED_SEARCH_H
#define INVERTED_SEARCH_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* Hash table configuration */
#define SIZE 26

/* Function return values */
#define SUCCESS 0
#define FAILURE -1
#define DATA_NOT_FOUND -2
#define FILE_NOT_FOUND -3

/* Maximum sizes */
#define WORD_SIZE 50
#define FILE_NAME_SIZE 50

/* Stores the input file names */
typedef struct file_node
{
    char file_name[FILE_NAME_SIZE];
    struct file_node *link;

} file_node_t;

/* Stores filenames and their word counts */
typedef struct sub_node
{
    char file_name[FILE_NAME_SIZE];
    int word_count;

    struct sub_node *sub_link;

} sub_node_t;

/* Stores each unique word */
typedef struct main_node
{
    char word[WORD_SIZE];
    int file_count;

    sub_node_t *sub_link;
    struct main_node *main_link;

} main_node_t;

/* Represents each hash table index */
typedef struct hash_table
{
    int index;
    main_node_t *link;

} hash_t;

/* Initialize hash table */
void create_hash_table(hash_t *hash_table);

/* Find hash index */
int get_index(char *word);

/* Insert filename into the file linked list */
int insert_file_list(char *file_name, file_node_t **head);

/* Check whether filename already exists */
int search_file_list(char *file_name, file_node_t *head);

/* Create database */
int create_database(hash_t *hash_table, file_node_t *file_head);

/* Read words from input files */
int read_datafile(char *file_name, hash_t *hash_table);

/* Insert words into database */
int insert_word(hash_t *hash_table, char *word, char *file_name);

/* Display database */
void display_database(hash_t *hash_table);

/* Search database */
int search_database(hash_t *hash_table);

/* Update database */
int update_database(hash_t *hash_table, char *file_name);

/* Save database */
int save_database(hash_t *hash_table, char *database_file);

/* Load database */
int load_database(hash_t *hash_table, char *database_file);

/* Free the complete database */
void free_database(hash_t *hash_table);

/* Free the filename linked list */
void free_file_list(file_node_t **head);

/* Display filename linked list */
void display_file_list(file_node_t *head);

#endif