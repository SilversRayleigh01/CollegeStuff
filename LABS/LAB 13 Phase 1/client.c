#include <stdio.h>
#include "dll.h"

/* Forward declarations so dll.h doesn't need to be modified */
void move_to_front(dll_t *ptr_dll, int key);
void lru_access(dll_t *ptr_dll, int key, int capacity);

int main()
{
    dll_t mydll;
    init_dll(&mydll);
    int capacity = 3;

    lru_access(&mydll, 10, capacity);
    lru_access(&mydll, 20, capacity);
    lru_access(&mydll, 30, capacity);
    disp_forward(&mydll);
    disp_backward(&mydll);

    printf("\nAccessing 10 (moves to front):\n");
    lru_access(&mydll, 10, capacity);
    disp_forward(&mydll);

    printf("\nInserting 40 (capacity exceeded, drops 20):\n");
    lru_access(&mydll, 40, capacity);
    disp_forward(&mydll);
    disp_backward(&mydll);

    deinit_dll(&mydll);
    return 0;
}