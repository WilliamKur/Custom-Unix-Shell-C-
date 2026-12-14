#include <stddef.h>
#include <stdint.h>

void* align_me(void* ptr) {
    if((uintptr_t) ptr % 8 == 0){
        return ptr;
    }
    int diff = 8 - ((uintptr_t) ptr % 8);

    return ptr  + diff;
}

