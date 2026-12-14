#include <stdint.h>
#include <stdint.h>
int is_aligned(void* ptr) {
    if((uintptr_t)ptr % 8 == 0){
        return 1;
    }
    return 0;
}

