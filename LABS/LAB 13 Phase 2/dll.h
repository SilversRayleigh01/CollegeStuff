#ifndef DLL_H
#define DLL_H

#define SIZE 5

struct dll_node {
    int key_;
    struct dll_node *prev_;
    struct dll_node *next_;
};
typedef struct dll_node dll_node_t;

struct DLL {
    dll_node_t *head_;
    dll_node_t *tail_;
    int size_;
};
typedef struct DLL dll_t;

void init_dll(dll_t *ptr_dll);
void deinit_dll(dll_t *ptr_dll);
dll_node_t* insert_begin(dll_t *ptr_dll, int key);
void disp_forward(dll_t *ptr_dll);
void delete_end(dll_t *ptr_dll);
dll_node_t* search_dll(dll_t *ptr_dll, int key);

#endif