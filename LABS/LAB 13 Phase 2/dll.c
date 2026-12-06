#include <stdio.h>
#include <stdlib.h>
#include "dll.h"
#include "hash.h"

void init_dll(dll_t *ptr_dll)
{
    ptr_dll->head_ = ptr_dll->tail_ = NULL;
    ptr_dll->size_ = 0;
}

void deinit_dll(dll_t *ptr_dll)
{
    dll_node_t *pres = ptr_dll->head_;
    while (pres != NULL) {
        dll_node_t *temp = pres;
        pres = pres->next_;
        free(temp);
    }
    ptr_dll->head_ = ptr_dll->tail_ = NULL;
    ptr_dll->size_ = 0;
}

static dll_node_t* create_node(int key)
{
    dll_node_t *temp = (dll_node_t*)malloc(sizeof(dll_node_t));
    if (temp == NULL) {
        printf("Memory allocation failed\n");
        exit(1);
    }
    temp->key_ = key;
    temp->prev_ = NULL;
    temp->next_ = NULL;
    return temp;
}

dll_node_t* insert_begin(dll_t *ptr_dll, int key)
{
    dll_node_t *temp = create_node(key);
    temp->next_ = ptr_dll->head_;
    temp->prev_ = NULL;
    if (ptr_dll->head_ == NULL)
        ptr_dll->tail_ = temp;
    else 
        ptr_dll->head_->prev_ = temp;
    ptr_dll->head_ = temp;
    return temp;
}

void disp_forward(dll_t *ptr_dll)
{
    dll_node_t *temp = ptr_dll->head_;
    printf("Forward: ");
    while (temp != NULL) {
        printf("%d ", temp->key_);
        temp = temp->next_;
    }
    printf("\n");
}

void delete_end(dll_t *ptr_dll)
{
    dll_node_t *temp = ptr_dll->tail_;
    if (temp == NULL) {
        printf("List is empty\n");
        return;
    }
    ptr_dll->tail_ = temp->prev_;
    if (ptr_dll->tail_ == NULL)
        ptr_dll->head_ = NULL;
    else
        ptr_dll->tail_->next_ = NULL;
    free(temp);
}

/* Integrated LRU Access using Hash Table for O(1) lookup */
void access(dll_t *ptr_dll, hash_table_t *ptr_hash, int key)
{
    // 1. Look up location directly in the hash table instead of traversing the DLL
    dll_node_t *temp = search_hash(ptr_hash, key);

    // 2. If key exists, move node to the front of the DLL
    if (temp != NULL) {
        if (temp == ptr_dll->head_) {
            return;
        }
        if (temp == ptr_dll->tail_) {
            ptr_dll->tail_ = temp->prev_;
            ptr_dll->tail_->next_ = NULL;
        } else {
            temp->prev_->next_ = temp->next_;
            temp->next_->prev_ = temp->prev_;
        }
        temp->next_ = ptr_dll->head_;
        temp->prev_ = NULL;
        ptr_dll->head_->prev_ = temp;
        ptr_dll->head_ = temp;
    }
    // 3. Key does not exist: evict LRU if full, insert at front, and update hash table
    else {
        if (ptr_dll->size_ == SIZE) {
            int lru_key = ptr_dll->tail_->key_;
            printf("removing the last node : key : %d\n", lru_key);
            
            delete_hash_key(ptr_hash, lru_key); // Remove evicted key from hash table
            delete_end(ptr_dll);                // Remove evicted node from DLL
            --ptr_dll->size_;
        }
        printf("adding %d in the beginning\n", key);
        dll_node_t *new_node = insert_begin(ptr_dll, key);
        insert_hash(ptr_hash, key, new_node);   // Store new DLL node address in hash table
        ++ptr_dll->size_;
    }
}