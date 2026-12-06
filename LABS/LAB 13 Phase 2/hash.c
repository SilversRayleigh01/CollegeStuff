#include <stdio.h>
#include <stdlib.h>
#include "hash.h"

void init_hash_table(hash_table_t *ptr_hash_table)
{
    for (int i = 0; i < TABLESIZE; ++i) {
        ptr_hash_table->head_[i] = NULL;
    }
}

void deinit_hash_table(hash_table_t *ptr_hash_table)
{
    hash_node_t *pres;
    for (int index = 0; index < TABLESIZE; ++index) {
        hash_node_t *temp = ptr_hash_table->head_[index];
        while (temp) {
            pres = temp;
            temp = temp->next_;
            free(pres);
        }
        ptr_hash_table->head_[index] = NULL;
    }
}

static hash_node_t* make_hash_node(int key, dll_node_t *dll_loc)
{
    hash_node_t *temp = (hash_node_t*)malloc(sizeof(hash_node_t));
    if (temp == NULL) {
        printf("Memory allocation failed\n");
        exit(1);
    }
    temp->key_ = key;
    temp->dll_loc_ = dll_loc;
    temp->next_ = NULL;
    return temp;
}

void insert_hash(hash_table_t *ptr_hash_table, int key, dll_node_t *dll_loc)
{
    hash_node_t *temp = make_hash_node(key, dll_loc);
    int index = key % TABLESIZE;
    
    temp->next_ = ptr_hash_table->head_[index];
    ptr_hash_table->head_[index] = temp;
}

void delete_hash_key(hash_table_t *ptr_hash_table, int key)
{
    int index = key % TABLESIZE;
    hash_node_t *pres = ptr_hash_table->head_[index];
    hash_node_t *prev = NULL;

    while (pres != NULL && pres->key_ != key) {
        prev = pres;
        pres = pres->next_;
    }

    if (pres != NULL) {
        if (prev == NULL) {
            ptr_hash_table->head_[index] = pres->next_;
        } else {
            prev->next_ = pres->next_;
        }
        free(pres);
    }
}

void disp_hash_table(hash_table_t *ptr_hash_table)
{
    for (int index = 0; index < TABLESIZE; ++index) {
        hash_node_t *temp = ptr_hash_table->head_[index];
        if (temp) {
            printf("index : %d\n", index);
        }
        while (temp) {
            printf("  key : %d -> DLL node addr : %p (val: %d)\n", 
                   temp->key_, (void*)temp->dll_loc_, temp->dll_loc_->key_);
            temp = temp->next_;
        }
    }
}

dll_node_t* search_hash(hash_table_t *ptr_hash_table, int key) 
{
    int index = key % TABLESIZE;
    hash_node_t *temp = ptr_hash_table->head_[index];
    while (temp != NULL && temp->key_ != key) {
        temp = temp->next_;
    }
    return (temp == NULL) ? NULL : temp->dll_loc_;
}