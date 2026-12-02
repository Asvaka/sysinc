#include "heap_t.h"
#include <stdio.h>
#include <stdint.h>

struct heap_struct {
    /* These may be changed, but probably are okay */
    size_t ele_size; /* size of element */
    size_t num_eles; /* number of elements */
    size_t capacity; /* current capacity of the heap */
    bool (*gt)(void *, void *); /* for "greater than" */
    /* You must store all data elements s.t. reachable from 1 pointer */
    void *eles;
};

heap_t heap(size_t ele_size, bool (*gt)(void *, void *)) {
	heap_t h = malloc(sizeof(struct heap_struct));
	h->ele_size = ele_size;
	h->num_eles = 0;
	h->capacity = 1;
	h->gt = gt;
	h->eles = malloc(ele_size);

	return h;
}

void insert(heap_t h, void *ele_ptr) {
	size_t i, li;
	if (h->num_eles == h->capacity) {
		h->eles = realloc(h->eles, h->capacity * 2 * h->ele_size);
		h->capacity *= 2;
	}

	i = h->num_eles;
	li = 0;
	while (i > 0 && i != li) {
		if (h->gt(ele_ptr, h->eles + ((i - 1) / 2) * h->ele_size)) {
			*(size_t*)(h->eles + i * h->ele_size) = *(size_t*)(h->eles + ((i - 1) / 2) * h->ele_size);
			li = i;
			i = (i - 1) / 2;
		}
	}

	*(size_t*)(h->eles + i * h->ele_size) = *(size_t*)ele_ptr;
	h->num_eles += 1;
}

void *maxpop(heap_t h) {
	void * result = malloc(h->ele_size);
	size_t tmp;
	size_t i;

	memcpy(result, h->eles, h->ele_size);

	*(size_t*)h->eles = *(size_t*)(h->eles + (h->num_eles - 1) * h->ele_size);

	h->num_eles -= 1;

	i = 0;

	while (i < h->num_eles) {
		if (h->gt(h->eles + ((i * 2) + 1) * h->ele_size, h->eles + ((i * 2) + 2) * h->ele_size)) {
			if (h->gt(h->eles + ((i * 2) + 1) * h->ele_size, h->eles + i * h->ele_size)) {
				tmp = *(size_t*)(h->eles + i * h->ele_size);
				*(size_t*)(h->eles + i * h->ele_size) = *(size_t*)(h->eles + ((i * 2) + 1) * h->ele_size);
				*(size_t*)(h->eles + ((i * 2) + 1) * h->ele_size) = tmp;
				i = (i * 2) + 1;
			}
			else {
				break;
			}
		}
		else {
			if (h->gt(h->eles + ((i * 2) + 2) * h->ele_size, h->eles + i * h->ele_size)) {
				tmp = *(size_t*)(h->eles + i * h->ele_size);
				*(size_t*)(h->eles + i * h->ele_size) = *(size_t*)(h->eles + ((i * 2) + 2) * h->ele_size);
				*(size_t*)(h->eles + ((i * 2) + 2) * h->ele_size) = tmp;
				i = (i * 2) + 2;
			}
			else {
				break;
			}
		}
	}

	return result;
}

void heap_free(heap_t h) {
	free(h->eles);
	free(h);
	return;
}

/*bool gt_uint8_t(void *a, void *b) {
    return (*(uint8_t *)a > *(uint8_t *)b);
}

int main() {
	heap_t h = heap(sizeof(size_t), gt_uint8_t);
	size_t i, j = 9, k = 10, l = 11;
	size_t *p;

	for (i = 0; i < 10; i++) {
		insert(h, &i);
	}

	for (i = 0; i < h->num_eles; i++) {
		printf("Element %lu: %lu\n", i, *(size_t*)(h->eles + i * h->ele_size));
	}

	p = maxpop(h);

	printf("Max Popped: %lu\n", *p);

	for (i = 0; i < h->num_eles; i++) {
		printf("Element %lu: %lu\n", i, *(size_t*)(h->eles + i * h->ele_size));
	}

	free(p);

	p = maxpop(h);

	printf("Max Popped: %lu\n", *p);

	for (i = 0; i < h->num_eles; i++) {
		printf("Element %lu: %lu\n", i, *(size_t*)(h->eles + i * h->ele_size));
	}

	free(p);
	heap_free(h);
	return 0;
}*/
