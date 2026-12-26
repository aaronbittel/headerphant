/**
 * @file fifo.h
 * @author you
 * @brief FIFO exercise.
 *
 * FIFO stands for First In, First Out
 * which is exactly how this 'queue-esque'
 * data structure behaves. There are 2
 * main operations, push and pop. To push
 * means to put something on the queue, to
 * pop means to remove it.
 *
 * It follows then that the order in which
 * elements are pushed, is the order in which
 * they are popped :)
 *
 * As a hint, consider using a circular array
 * technique with this where your marker(s) can
 * wrap around with modulo.
 *
 */

#pragma once

#include <assert.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define DBG(fmt, var) printf(#var" = "fmt"\n", (var))

typedef enum {
	FIFO_ERR_OK,
	FIFO_ERR_ALLOC,
	FIFO_ERR_IVARG,
	FIFO_ERR_EMPTY
} fifo_err_e;

/**
 * @brief Queue of fixed-size elements.
 * @req
 * - `fifo_err_e err`: Status of the last call, including `FIFO_ERR_OK`.
 * - `size_t n`: Capacity in elements.
 * - `size_t len`: Number of unread elements.
 */
typedef struct fifo_s {
    fifo_err_e err;
    size_t n;
    size_t len;
    size_t elem_s;
    void *data;
    size_t push_idx;
    size_t pop_idx;
} fifo_t;

/**
 * @brief Initialize an empty queue in caller-provided storage.
 * @param[out] fifo Uninitialized or destroyed queue.
 * @param[in] elem_s Positive element size in bytes.
 * @param[in] n Positive initial capacity.
 * @post err is FIFO_ERR_IVARG for zero sizes or size overflow.
 * @post err is FIFO_ERR_ALLOC on allocation failure.
 */
static inline void fifo_pinit(fifo_t *const fifo, const size_t elem_s, const size_t n) {
    if (fifo == NULL) return;

    *fifo = (fifo_t){0};

    if (elem_s == 0 || n == 0 || n > SIZE_MAX / elem_s) {
        fifo->err = FIFO_ERR_IVARG;
        return;
    }

    void *data = malloc(elem_s * n);
    if (data == NULL) {
        fifo->err = FIFO_ERR_ALLOC;
        return;
    }

    fifo->err      = FIFO_ERR_OK;
    fifo->data     = data;
    fifo->n        = n;
    fifo->elem_s   = elem_s;
    fifo->len      = 0;
    fifo->push_idx = 0;
    fifo->pop_idx  = 0;
}

/**
 * @brief Allocate and initialize an empty queue.
 * @param[in] elem_s Positive element size in bytes.
 * @param[in] n Positive initial capacity.
 * @return Queue with status from fifo_pinit, or NULL if the queue object cannot be allocated.
 */
static inline fifo_t *fifo_init(const size_t elem_s, const size_t n) {
    fifo_t *fifo = malloc(sizeof(*fifo));
    if (fifo == NULL) { return NULL; }
    fifo_pinit(fifo, elem_s, n);
    return fifo;
}

/**
 * @brief Free queue storage. Stored pointers remain caller-owned.
 * @param[in,out] fifo Initialized queue or NULL.
 * @param[in] free_self Free the queue object if true or reset it if false.
 */
static inline void fifo_destroy(fifo_t *const fifo, const bool free_self) {
    if (fifo == NULL) { return; }
    if (fifo->data) { free(fifo->data); }
    if (free_self) {
        free(fifo);
        return;
    }
    memset(fifo, 0, sizeof(*fifo));
}

/**
 * @brief Double capacity while preserving len and FIFO order across wraparound.
 * @param[in,out] fifo Initialized queue.
 * @post On size overflow or allocation failure, set FIFO_ERR_ALLOC and keep the original queue usable.
 */
static inline void fifo_realloc(fifo_t *const fifo) {
    if (fifo->n > SIZE_MAX / 2 / fifo->elem_s) {
        fifo->err = FIFO_ERR_ALLOC;
        return;
    }

    size_t new_n = fifo->n * 2;

    if (fifo->len == 0) {
        void *new_data = realloc(fifo->data, new_n*fifo->elem_s);
        if (new_data == NULL) {
            fifo->err = FIFO_ERR_ALLOC;
            return;
        }
        fifo->push_idx = 0;
        fifo->pop_idx  = 0;
        fifo->err      = FIFO_ERR_OK;
        fifo->data     = new_data;
        fifo->n        = new_n;
        return;
    }

    if (fifo->len == fifo->n) {
        assert(fifo->push_idx == fifo->pop_idx);
        void *new_data = malloc(new_n * fifo->elem_s);
        if (new_data == NULL) {
            fifo->err = FIFO_ERR_ALLOC;
            return;
        }
        int c = fifo->len-fifo->pop_idx;
        char* start_pos = (char*)fifo->data + fifo->pop_idx*fifo->elem_s;
        memcpy(new_data, start_pos, c * fifo->elem_s);
        char *next = (char*)new_data + c * fifo->elem_s;
        memcpy(next, fifo->data, (fifo->len-c)*fifo->elem_s);
        free(fifo->data);

        fifo->push_idx = fifo->len;
        fifo->pop_idx  = 0;
        fifo->err      = FIFO_ERR_OK;
        fifo->data     = new_data;
        fifo->n        = new_n;
        return;
    }

    if (fifo->push_idx > fifo->pop_idx) {
        void *new_data = malloc(new_n * fifo->elem_s);
        if (new_data == NULL) {
            fifo->err = FIFO_ERR_ALLOC;
            return;
        }

        int c = fifo->push_idx - fifo->pop_idx;
        void *pos = (char*)fifo->data + fifo->pop_idx * fifo->elem_s;
        memcpy(new_data, pos, c * fifo->elem_s);
        free(fifo->data);

        fifo->push_idx = fifo->len;
        fifo->pop_idx  = 0;
        fifo->err      = FIFO_ERR_OK;
        fifo->data     = new_data;
        fifo->n        = new_n;
        return;
    } else {
        void *new_data = malloc(new_n * fifo->elem_s);
        if (new_data == NULL) {
            fifo->err = FIFO_ERR_ALLOC;
            return;
        }

        int c1 = (fifo->n - fifo->pop_idx);
        int c1_bytes = c1 * fifo->elem_s;
        void *pop_pos = (char*)fifo->data + c1_bytes;
        memcpy(new_data, pop_pos, c1_bytes);
        void *new_pos = (char*) new_data + c1_bytes;
        int c2 = fifo->push_idx;
        int c2_bytes = c2 * fifo->elem_s;
        memcpy(new_pos, fifo->data, c2_bytes);

        free(fifo->data);
        fifo->push_idx = fifo->len;
        fifo->pop_idx  = 0;
        fifo->err      = FIFO_ERR_OK;
        fifo->data     = new_data;
        fifo->n        = new_n;
        return;
    }
}

/**
 * @brief Append a copy and increment len. Reuse freed slots or grow when full.
 * @param[in,out] fifo Initialized queue.
 * @param[in] elem Source of elem_s bytes.
 * @pre If the queue is full, elem must point outside its storage.
 * @post If growth fails, set FIFO_ERR_ALLOC and preserve the unread elements and len.
 *
 * HINT: in a FIFO queue, the head can lead the tail, or the tail can lead the head
 * due to the wrap-around behaviour. You gotta consider both of these when
 * reallocating :)
 */
static inline void fifo_push(fifo_t *const fifo, const void *const elem) {
    if (fifo->len >= fifo->n) {
        fifo_realloc(fifo);
        if (fifo->err != FIFO_ERR_OK) { return; }
    }

    char *storage = (char*)fifo->data + fifo->push_idx * fifo->elem_s;
    memcpy(storage, elem, fifo->elem_s);
    fifo->push_idx += 1;
    fifo->push_idx %= fifo->n;
    fifo->len += 1;
    fifo->err = FIFO_ERR_OK;
}

/**
 * @brief Copy out the oldest element and decrement len.
 * @param[in,out] fifo Initialized queue.
 * @param[out] container Destination for elem_s bytes.
 * @post If empty, set err to FIFO_ERR_EMPTY and leave the destination untouched.
 * @post Popping the last element retains capacity for subsequent pushes.
 */
static inline void fifo_pop(fifo_t *const fifo, void *const container) {
    if (fifo->len == 0) {
        fifo->err = FIFO_ERR_EMPTY;
        return;
    }

    char *storage = (char*)fifo->data + fifo->pop_idx * fifo->elem_s;
    memcpy(container, storage, fifo->elem_s);

    fifo->pop_idx += 1;
    fifo->pop_idx %= fifo->n;
    fifo->len -= 1;
    fifo->err = FIFO_ERR_OK;
}
