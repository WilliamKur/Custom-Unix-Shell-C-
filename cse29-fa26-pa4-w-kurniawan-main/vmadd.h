#ifndef VMADD_H
#define VMADD_H

int is_aligned(void *ptr);
void* align_me(void *ptr);

typedef struct{
	char* start;
	size_t padding;
	size_t size;
	int status;
} Header;

	

extern Header list[100000];
extern int seg_s[100000];
extern int seg_b[100000];
extern int count_s;
extern int count_b;
extern int count;
extern size_t max_s;

void seg_add(int index);
void seg_remove(int index);
void seg_shift(int index, int direction);
#endif
