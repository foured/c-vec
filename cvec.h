#ifndef CVEC_H
#define CVEC_H

#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    size_t size;
    size_t capacity;
} vector_header;

#define vec__hdr(v) ((vector_header*)((char*)(v) - sizeof(vector_header)))

#define vec_free(v) ((v) ? (free(vec__hdr(v)), (v)=NULL) : 0)
#define vec_size(v) ((v) ? vec__hdr(v)->size : 0)
#define vec_capacity(v) ((v) ? vec__hdr(v)->capacity : 0)
#define vec_clear(v) ((v) ? vec__hdr(v)->size = 0 : 0)

static void* vec__realloc(void* vec, size_t element_size, size_t new_capacity) {
    const size_t mem_size = sizeof(vector_header) + new_capacity * element_size;

    vector_header* header = malloc(mem_size);
    if (!header) {
        puts("Error to grow vector.");
        exit(1);
    }

    if (vec) {
        memcpy(header + 1, vec, vec__hdr(vec)->size * element_size);
        header->size = vec__hdr(vec)->size;
        free(vec__hdr(vec));
    }
    else {
        header->size = 0;
    }
    header->capacity = new_capacity;
    return header + 1;
}

static void* vec__reserve(void* vec, size_t element_size, size_t elements_needed) {
    const size_t has_free = ((vec) ? (vec__hdr(vec)->capacity - vec__hdr(vec)->size) : 0);
    if (has_free >= elements_needed) {
        return vec;
    }
    return vec__realloc(vec, element_size, vec_size(vec) + elements_needed);
}

#define vec_reserve(v, elements_needed) (v) = vec__reserve(v, sizeof(*(v)), elements_needed)
#define vec_push(v, val) \
((!(v) || vec_size(v) >= vec_capacity(v)) ? \
((v) = vec__realloc(v, sizeof(*(v)), ((v) ? vec__hdr(v)->capacity * 2 : 2))) : 0, \
(v)[vec__hdr(v)->size++] = (val))

#endif //CVEC_H
