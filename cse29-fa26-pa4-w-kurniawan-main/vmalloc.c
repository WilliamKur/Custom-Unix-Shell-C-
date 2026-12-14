#include "vm.h"
#include "vmlib.h"
#include "vmadd.h"

int count = 0;
Header list[100000];
static void *last = NULL;
static size_t last_size = 0;
int seg_s[100000];
int seg_b[100000];
int count_s = 0;
int count_b = 0;
size_t max_s = 0;

void seg_shift(int index, int direction) {
    for (int i = 0; i < count_s; i++) {
        if (seg_s[i] > index)
            seg_s[i] += direction;
    }

    for (int i = 0; i < count_b; i++) {
        if (seg_b[i] > index)
            seg_b[i] += direction;
    }
}
void seg_add(int index){
	if(list[index].size <= 128){
		seg_s[count_s++] = index;

		if(list[index].size > max_s){
			max_s = list[index].size;
		}
	}else{
		seg_b[count_b++] = index;
	}
}

void seg_remove(int index){
	if(list[index].size <= 128){
		for(int i = 0;i < count_s; i++){
			if(seg_s[i] == index){
				seg_s[i] = seg_s[--count_s];
				break;
			}
		}

		if(list[index].size == max_s){
			max_s = 0;

			for(int i = 0; i < count_s;i++){
				if(list[seg_s[i]].size > max_s){
					max_s = list[seg_s[i]].size;
				}
			}
		}
	} else{
		for(int i = 0; i < count_b;i++){
			if(seg_b[i] == index){
				seg_b[i] = seg_b[--count_b];
				break;
			}
		}
	}
}

void *vmalloc(size_t size)
{
	if(heap_start != last || heap_size != last_size){
		count = 0;
		max_s = 0;
		count_s = 0;
		count_b = 0;
		last = heap_start;
		last_size = heap_size;
    }

	size_t tempint = heap_size;
	int tempind = -1;
	Header temp = {
		NULL, 0, 0, 0
	};


	if(count == 0){
		temp.size = heap_size;
		temp.start = heap_start;
		list[count] = temp;
		seg_add(count);
		count++;
	}
//implement size check
	if(size == 0){
		return NULL;
	}

	int loop = 0;
	int* listused;
	if(size>max_s){
		loop = count_b;
		listused = seg_b;
	}else{
		loop = count_s;
		listused = seg_s;
	}

		
	if(count > 0){
		int split = 0;
		for(int i = 0 ; i < loop ;i++){
			int index = listused[i];
			if(list[index].size==size){
				list[index].status =1;
				seg_remove(index);
				return list[index].start;
			}else if(list[index].size>size){
				size_t remaining = list[index].size - size;
				void *next = (char *)list[index].start + size;
				void *aligned = align_me(next);
				size_t pad = (char *)aligned - (char *)next;
				if(pad >= remaining|| remaining - pad < 16 ||count >= 100000){
				    if(remaining < tempint){
						tempint = remaining;
						tempind = index;
						split = 0;
					}
					continue;
				}

				if(remaining - pad < tempint){
					tempint = remaining - pad;
					tempind = index;
					temp.start = aligned;
					temp.padding = pad;
					temp.status = 0;
					temp.size = tempint;
					split = 1;
				}

			}
		}
		if(tempind != -1 && split == 0){
			list[tempind].status = 1;
			seg_remove(tempind);
			return list[tempind].start;
		}
		if(tempind != -1&& split == 1 && count < 100000){
			seg_remove(tempind);
			list[tempind].status = 1;
			
			list[tempind].size = size;
			for(int j = count; 1+tempind<j;j--){
				list[j] =list[j-1];
			}
			seg_shift(tempind,1);
			list[tempind +1] = temp;
			count++;
			seg_add(tempind + 1);
			return list[tempind].start;
			
		}else{
			return NULL;
		}
	}

	return NULL;
}
