#ifndef HASH_H
#define HASH_H

#include "dll.h"

#define TABLESIZE 19

struct hash_node {
    int key_;
    dll_node_t *dll_loc_; 
    struct hash_node *next_;
};
typedef struct hash_node hash_node_t;

struct hash_table {
    hash_node_t *head_[TABLESIZE];
};
typedef struct hash_table hash_table_t;

void init_hash_table(hash_table_t *ptr_hash);
void deinit_hash_table(hash_table_t *ptr_hash);
void insert_hash(hash_table_t *ptr_hash, int key, dll_node_t *dll_loc);
void delete_hash_key(hash_table_t *ptr_hash, int key);
void disp_hash_table(hash_table_t *ptr_hash);
dll_node_t* search_hash(hash_table_t *ptr_hash, int key);
void access(dll_t *ptr_dll, hash_table_t *ptr_hash, int key);

#endif