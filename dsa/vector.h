/**
 * @file vector.h
 * @author you
 * @brief Vector exercise.
 *
 * Committing crimes with both direction
 * and magnitude :P Vector is nothing more
 * than a dynamic resizeable array.
 *
 * The trick is to keep track of the capacity,
 * and increase it when you run out. Other than that,
 * it's not crazy. You have to make copies of the data
 * so make sure to allocate enough space!
 *
 */

#pragma once

#include <assert.h>
#include <stdlib.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

typedef enum {
	VECTOR_ERR_OK,
	VECTOR_ERR_ALLOC,
	VECTOR_ERR_IVARG,
	VECTOR_ERR_NOSPC,
	VECTOR_ERR_EMPTY,
} vector_err_e;

/**
 * @brief Resizable array of fixed-size elements.
 * @req
 * - `vector_err_e err`: Status of the last call, including `VECTOR_ERR_OK`.
 * - `size_t n`: Capacity in elements.
 * - `size_t len`: Number of stored elements.
 * - `size_t elem_s`: Element size in bytes.
 * - `size_t total_s`: Capacity in bytes (`n * elem_s`).
 */
typedef struct vector_s {
    vector_err_e err;
    size_t n;
    size_t len;
    size_t elem_s;
    size_t total_s;

    void *data;
} vector_t;

/**
 * @brief Replace one element without changing length or capacity.
 * @param[in,out] vec Initialized vector.
 * @param[in] i Zero-based index.
 * @param[in] elem Source of elem_s bytes.
 * @post If i >= len, set err to VECTOR_ERR_IVARG without replacing an element.
 */
static inline void vector_set(vector_t *const vec, const size_t i, const void *const elem) {
    if (i >= vec->len) {
        vec->err = VECTOR_ERR_IVARG;
        return;
    }

    memcpy((char*)vec->data+i*vec->elem_s, elem, vec->elem_s);
    vec->err = VECTOR_ERR_OK;
}

/**
 * @brief Borrow an element until resize or destruction.
 * @param[in,out] vec Initialized vector.
 * @param[in] i Zero-based index.
 * @return Pointer to elem_s bytes, or NULL if i >= len.
 * @post err is VECTOR_ERR_IVARG if i >= len.
 */
static inline void *vector_get(vector_t *const vec, const size_t i) {
    if (i >= vec->len) {
        vec->err = VECTOR_ERR_IVARG;
        return NULL;
    }

    return (char*)vec->data+i*vec->elem_s;
}

/**
 * @brief Initialize an empty vector in caller-provided storage with total_s = n * elem_s.
 * @param[out] vec Uninitialized or destroyed vector.
 * @param[in] elem_s Positive element size in bytes.
 * @param[in] n Positive initial capacity, including non-powers of two.
 * @post err is VECTOR_ERR_IVARG for zero sizes, VECTOR_ERR_NOSPC for size overflow
 * or VECTOR_ERR_ALLOC on allocation failure.
 */
static inline void vector_pinit(vector_t *const vec, const size_t elem_s, const size_t n) {
    if (elem_s == 0 || n == 0) {
        vec->err = VECTOR_ERR_IVARG;
        return;
    }
    if (n > SIZE_MAX / elem_s) {
        vec->err = VECTOR_ERR_NOSPC;
        return;
    }

    if (vec == NULL) { return; }

    void *data = malloc(elem_s * n);
    if (data == NULL) {
        vec->err = VECTOR_ERR_ALLOC;
        return;
    }

    vec->err = VECTOR_ERR_OK;
    vec->len = 0;
    vec->n = n;
    vec->total_s = elem_s * n;
    vec->elem_s = elem_s;
    vec->data = data;
}

/**
 * @brief Allocate and initialize an empty vector.
 * @param[in] elem_s Positive element size in bytes.
 * @param[in] n Positive initial capacity, including non-powers of two.
 * @return Vector with status from vector_pinit, or NULL if the vector object cannot be allocated.
 */
static inline vector_t *vector_init(const size_t elem_s, const size_t n) {
    vector_t *vec = malloc(sizeof(*vec));
    if (vec == NULL) {
        return NULL;
    }
    vector_pinit(vec, elem_s, n);
    return vec;
}

/**
 * @brief Free vector storage. Element sources remain caller-owned.
 * @param[in,out] vec Initialized vector or NULL.
 * @param[in] free_self Free the vector object if true or reset it if false.
 */
static inline void vector_destroy(vector_t *const vec, const bool free_self) {
    if (vec == NULL) { return; }
    if (vec->data) { free(vec->data); }
    if (free_self) {
        free(vec);
        return;
    }
    memset(vec, 0, sizeof(*vec));
}

/**
 * @brief Append a copy and increment len. When full, double capacity up to the largest representable size.
 * @param[in,out] vec Initialized vector, possibly emptied by pops.
 * @param[in] elem Source of elem_s bytes.
 * @pre If the vector is full, elem must point outside its storage.
 * @post n >= len and total_s == n * elem_s on success.
 * @post If growth fails, preserve the elements and len. Set VECTOR_ERR_NOSPC if
 * another element would overflow the byte count or VECTOR_ERR_ALLOC if allocation fails.
 */
static inline void vector_push_back(vector_t *const vec, const void *const elem) {
    if (vec->len >= vec->n) {
        if (vec->total_s == SIZE_MAX) {
            vec->err = VECTOR_ERR_NOSPC;
            return;
        }

        size_t new_n = 0;
        if (vec->n > SIZE_MAX / 2 / vec->elem_s) {
            new_n = SIZE_MAX / vec->elem_s;
        } else {
            new_n = vec->n * 2;
        }

        void *new_data = realloc(vec->data, new_n * vec->elem_s);
        if (new_data == NULL) {
            vec->err = VECTOR_ERR_ALLOC;
            return;
        }

        vec->data = new_data;
        vec->n = new_n;
        vec->total_s = vec->n * vec->elem_s;
    }

    memcpy((char*)vec->data+vec->len*vec->elem_s, elem, vec->elem_s);
    vec->len += 1;
    vec->err = VECTOR_ERR_OK;
}

/**
 * @brief Remove the last element and decrement len.
 * @param[in,out] vec Initialized vector.
 * @post At or below one-quarter full, halve capacity once, keeping at least one slot.
 * @post total_s == n * elem_s on success. An emptied vector remains reusable.
 * @post err is VECTOR_ERR_EMPTY if empty or VECTOR_ERR_ALLOC if shrinking fails.
 * If shrinking fails, len still decreases by one.
 */
static inline void vector_pop_back(vector_t *const vec) {
    if (vec->len == 0) {
        vec->err = VECTOR_ERR_EMPTY;
        return;
    }

    vec->len -= 1;
    vec->err = VECTOR_ERR_OK;

    if (vec->len * 4 > vec->n) {
        return;
    }

    size_t new_n = vec->n / 2;
    void *new_data = realloc(vec->data, new_n * vec->elem_s);
    if (new_data == NULL) {
        vec->err = VECTOR_ERR_ALLOC;
        return;
    }

    vec->n = new_n;
    vec->total_s = new_n * vec->elem_s;
    vec->data = new_data;
}
