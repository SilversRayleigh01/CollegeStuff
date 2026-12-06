#include <stdio.h>
#include "dll.h"
#include "hash.h"
int get_option()
{
    int opt;
    printf("1. access 2. display 3. hash table 0. exit : ");
    scanf("%d", &opt);
    return opt;
}
int main()
{
    dll_t mydll;
    hash_table_t myhash;
    int key;

    init_dll(&mydll);
    init_hash_table(&myhash);

    int opt = get_option();
    while (opt)
    {
        switch (opt)
        {
            case 1:
                printf("enter a key : ");
                scanf("%d", &key);
                access(&mydll, &myhash, key);
                break;
            case 2:
                disp_forward(&mydll);
                break;
            case 3:
                disp_hash_table(&myhash);
                break;
        }
        opt = get_option();
    }

    deinit_hash_table(&myhash);
    deinit_dll(&mydll);
    return 0;
}