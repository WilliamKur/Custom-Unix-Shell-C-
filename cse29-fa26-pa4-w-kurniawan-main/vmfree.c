#include "vm.h"
#include "vmlib.h"
#include "vmadd.h"
#include <stdio.h>
#include <stdint.h>

void vmfree(void *ptr)
{
	/*Header temp = {
		NULL, 0, 0, 0
	};
	*/
	if(ptr == NULL){
        fprintf(stderr,"free: invalid pointer\n");
        return;
    }

    int er = 0;
	int left = 0;
	int right = count -1;
	int index = -1;
	while(left <= right){
		int mid = left + (right -left)/2;
		if(list[mid].start == ptr){	
            if(list[mid].status == 0){
                fprintf(stderr,"free: double free detected\n");
                return;
            }

			list[mid].status = 0;
			er = 1;
			index = mid;
			break;
		}else if((uintptr_t)list[mid].start < (uintptr_t)ptr){
			left = mid +1;
		}else{
			right = mid - 1;
		}
	}

/*
    for(int i = 0;i < count;i++){
        if(list[i].start == ptr){
            if(list[i].status == 0){
                fprintf(stderr,"free: double free detected\n");
                return;
            }
            list[i].status = 0;
            er = 1;
            break;
        }
    }
*/
    if(er == 0){
        fprintf(stderr,"free: invalid pointer\n");
        return;
    }
	if(index > 0 && list[index-1].status == 0){
		seg_remove(index-1);

		list[index-1].size +=
			list[index].size + list[index].padding;

		for(int j = index; j < count-1; j++){
			list[j] = list[j+1];
		}

		seg_shift(index, -1);
		count--;
		index--;
	}
	if(index+1 < count && list[index+1].status == 0){
		seg_remove(index+1);

		list[index].size +=
			list[index+1].size + list[index+1].padding;

		for(int j = index+1; j < count-1; j++){
			list[j] = list[j+1];
		}

		seg_shift(index+1, -1);
		count--;
	}

	seg_add(index);
		/*int write = 0;

    for(int j = 0;j < count;j++){
        if(write > 0 && list[write-1].status == 0 && list[j].status == 0){
            list[write-1].size += list[j].size + list[j].padding;
        }else{
            list[write] = list[j];
            write++;
        }
    }

    count = write;
	seg_update();
	*/
	/*
	if(ptr == NULL){
		fprintf(stderr,"free: invalid pointer\n");
		return;
	}
	int status = 0;
	int index = 0;
	int er = 0;
	for(int i = 0;i < count;i++){
		if(list[i].start == ptr){

			if(list[i].status == 0){
				fprintf(stderr,"free: double free detected\n");
				return;
			}
			list[i].status = 0;
			er = 1;
			break;
		}
	}
	if(er == 0){
		fprintf(stderr,"free: invalid pointer\n");
		return;
	}
	
	for(int j = 0;j < count;j++){
		if(list[j].status == 1){
			if(status == 1){
				status = 0;
			}
			continue;
		}else if(status == 0&&list[j].status == 0){
			index = j;
			status = 1;
		}else if(status == 1 && list[j].status == 0){
			list[index].size =list[index].size + list[j].size + list[j].padding;
			for(int k = j ; k < count-1;k++){
				list[k] = list[k+1];
			}
			j--;
			count -- ;
		}
	}
	*/
}
