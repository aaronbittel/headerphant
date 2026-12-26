#undef NDEBUG // Keep test assertions enabled in every build.
#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "helper.h"
#include "fifo.h"

static void test_empty_fifo(void) {
    printf("[HEADERPHANT] (fifo): Checking realloc with empty fifo... ");

    const size_t CAP = 4U;
    fifo_t *fifo = fifo_init(sizeof(int), CAP);
    assert(fifo->err == FIFO_ERR_OK);
    assert(fifo != NULL);

    fifo_realloc(fifo);
    assert(fifo->err == FIFO_ERR_OK);
    assert(fifo->n == CAP*2);
    assert(fifo->len == 0U);
    assert(fifo->push_idx == 0);
    assert(fifo->pop_idx == 0);
    fifo_destroy(fifo, true);

    fifo = fifo_init(sizeof(int), CAP);
    assert(fifo != NULL);
    assert(fifo->err == FIFO_ERR_OK);

    for (size_t i = 0; i < CAP; ++i) {
        int value = (i+1) * 10;
        fifo_push(fifo, &value);
        assert(fifo->err == FIFO_ERR_OK);
    }

    for (size_t i = 0; i < CAP; ++i) {
        int value;
        fifo_pop(fifo, &value);
        assert(fifo->err == FIFO_ERR_OK);
        assert(value == (int)(i+1)*10);
    }

    fifo_realloc(fifo);
    assert(fifo->err == FIFO_ERR_OK);
    assert(fifo->n == 8U);
    assert(fifo->len == 0U);
    assert(fifo->push_idx == 0);
    assert(fifo->pop_idx == 0);
    fifo_destroy(fifo, true);
    PASS();
}

static void test_full_fifo(void) {
    printf("[HEADERPHANT] (fifo): Checking realloc with full fifo... ");

    const size_t CAP = 4;
    fifo_t fifo = {0};
    fifo_pinit(&fifo, sizeof(int), CAP);
    assert(fifo.err == FIFO_ERR_OK);

    int value = 999;
    fifo_push(&fifo, &value);
    assert(fifo.err == FIFO_ERR_OK);

    fifo_pop(&fifo, &value);
    assert(fifo.err == FIFO_ERR_OK);
    assert(value == 999);

    for (size_t i = 0; i < CAP; ++i) {
        int value = (i+1) * 10;
        fifo_push(&fifo, &value);
        assert(fifo.err == FIFO_ERR_OK);
    }

    fifo_realloc(&fifo);
    assert(fifo.err == FIFO_ERR_OK);

    fifo_destroy(&fifo, false);
    assert(fifo.err == FIFO_ERR_OK);
    PASS();
}

static void test_partial_full_fifo_1(void) {
    printf("[HEADERPHANT] (fifo): Checking realloc with partial full fifo... ");

    const size_t CAP = 4U;
    fifo_t *fifo = fifo_init(sizeof(int), CAP);
    assert(fifo->err == FIFO_ERR_OK);
    assert(fifo != NULL);

    for (size_t i = 0; i < CAP/2; ++i) {
        int value = (i+1)*10;
        fifo_push(fifo, &value);
        assert(fifo->err == FIFO_ERR_OK);
    }

    int value = 0;
    fifo_pop(fifo, &value);
    assert(fifo->err == FIFO_ERR_OK);
    assert(value == 10);

    fifo_realloc(fifo);
    assert(fifo->err == FIFO_ERR_OK);
    assert(fifo->n == CAP*2);
    assert(fifo->len == 1U);
    assert(fifo->push_idx == 1);
    assert(fifo->pop_idx == 0);

    for (size_t i = 1; i < 2*CAP; ++i) {
        int value = (i+1)*10;
        fifo_push(fifo, &value);
        assert(fifo->err == FIFO_ERR_OK);
    }

    assert(fifo->err == FIFO_ERR_OK);
    assert(fifo->n == CAP*2);
    assert(fifo->len == CAP*2);
    assert(fifo->push_idx == 0);
    assert(fifo->pop_idx == 0);

    fifo_destroy(fifo, true);
    PASS();
}

static void test_partial_full_fifo_2(void) {
    printf("[HEADERPHANT] (fifo): Checking realloc with partial full fifo... ");

    const size_t CAP = 4U;
    fifo_t *fifo = fifo_init(sizeof(int), CAP);
    assert(fifo->err == FIFO_ERR_OK);
    assert(fifo != NULL);

    for (size_t i = 0; i < CAP; ++i) {
        int value = (i+1)*10;
        fifo_push(fifo, &value);
        assert(fifo->err == FIFO_ERR_OK);
    }

    int value = 0;
    fifo_pop(fifo, &value);
    assert(fifo->err == FIFO_ERR_OK);
    assert(value == 10);

    fifo_pop(fifo, &value);
    assert(fifo->err == FIFO_ERR_OK);
    assert(value == 20);

    value = 999;
    fifo_push(fifo, &value);
    assert(fifo->err == FIFO_ERR_OK);

    fifo_realloc(fifo);
    assert(fifo->err == FIFO_ERR_OK);
    assert(fifo->n == CAP*2);
    assert(fifo->len == 3);
    assert(fifo->push_idx == 3);
    assert(fifo->pop_idx == 0);

    fifo_destroy(fifo, true);
    PASS();
}

static void pinit_ops(void) {
    const size_t capacity = 4U;
    const size_t removed = 2U;
    fifo_t fifo;
    size_t value;

    // # INVALID DIMENSIONS AND SIZE OVERFLOW #

    printf("[HEADERPHANT] (fifo): Checking invalid sizes and in-place initialization...");

    fifo_pinit(&fifo, 0U, capacity);
    assert(fifo.err == FIFO_ERR_IVARG);
    fifo_destroy(&fifo, false);

    fifo_pinit(&fifo, sizeof(value), 0U);
    assert(fifo.err == FIFO_ERR_IVARG);
    fifo_destroy(&fifo, false);

    fifo_pinit(&fifo, sizeof(value), SIZE_MAX / sizeof(value) + 1U);
    assert(fifo.err == FIFO_ERR_IVARG);
    fifo_destroy(&fifo, false);

    fifo_pinit(&fifo, sizeof(value), capacity);
    assert(fifo.err == FIFO_ERR_OK && fifo.n == capacity && fifo.len == 0U);

    PASS();

    // # EXPLICIT GROWTH OF A PARTIALLY FULL WRAPPED QUEUE #

    printf("[HEADERPHANT] (fifo): Growing a wrapped queue before it fills...");

    for (size_t i = 0U; i < capacity; i++) {
        fifo_push(&fifo, &i);
        assert(fifo.err == FIFO_ERR_OK);
    }
    for (size_t i = 0U; i < removed; i++) {
        fifo_pop(&fifo, &value);
        assert(fifo.err == FIFO_ERR_OK && value == i);
    }
    fifo_push(&fifo, &capacity);
    assert(fifo.err == FIFO_ERR_OK);

    fifo_realloc(&fifo);
    assert(fifo.err == FIFO_ERR_OK && fifo.n == capacity * 2U);
    assert(fifo.len == capacity - removed + 1U);

    value = capacity + 1U;
    fifo_push(&fifo, &value);
    assert(fifo.err == FIFO_ERR_OK);
    for (size_t i = removed; i <= capacity + 1U; i++) {
        fifo_pop(&fifo, &value);
        assert(fifo.err == FIFO_ERR_OK && value == i);
    }
    assert(fifo.len == 0U);

    fifo_destroy(&fifo, false);
    PASS();
}

static bool int_ops(void) {
    bool ret = false;

    static const char prefix[] = "[HEADERPHANT] (fifo): ";

    const size_t capacity = 4U;
    const size_t removed = capacity / 2U;
    const size_t target_size = capacity + removed + 1U;

    fifo_t *const fifo = fifo_init(sizeof(size_t), capacity);
    size_t value, input;

    printf("%s===BEGIN FIFO_INT_OPS===\n", prefix);

    if (fifo == NULL || fifo->err != FIFO_ERR_OK) {
        goto FIFO_INT_OPS_TEARDOWN;
    }

    // # FILL AND PARTIALLY DRAIN THE QUEUE #

    printf("%sFilling the queue and removing its first elements...", prefix);

    for (size_t i = 0U; i < capacity; i++) {
        fifo_push(fifo, &i);
        if (fifo->err != FIFO_ERR_OK) {
            goto FIFO_INT_OPS_TEARDOWN;
        }
    }

    for (size_t i = 0U; i < removed; i++) {
        fifo_pop(fifo, &value);
        if (fifo->err != FIFO_ERR_OK) {
            goto FIFO_INT_OPS_TEARDOWN;
        }

        assert(memcmp(&value, &i, sizeof(value)) == 0);
    }

    PASS();

    // # GROWTH AFTER WRAPAROUND #

    printf("%sWrapping and growing beyond capacity...", prefix);

    for (size_t i = capacity; i < target_size; i++) {
        fifo_push(fifo, &i);
        if (fifo->err != FIFO_ERR_OK) {
            goto FIFO_INT_OPS_TEARDOWN;
        }
    }

    assert(fifo->len == target_size - removed);
    assert(fifo->n > capacity);

    PASS();

    // # FIFO ORDER AFTER GROWTH #

    printf("%sChecking FIFO order after growth...", prefix);

    for (size_t i = removed; i < target_size; i++) {
        fifo_pop(fifo, &value);
        if (fifo->err != FIFO_ERR_OK) {
            goto FIFO_INT_OPS_TEARDOWN;
        }

        assert(memcmp(&value, &i, sizeof(value)) == 0);
    }

    assert(fifo->len == 0U);

    // # POP FROM AN EMPTY QUEUE #

    fifo_pop(fifo, &value);
    assert(fifo->err == FIFO_ERR_EMPTY);

    PASS();

    // # REUSE ACROSS HEAD AND TAIL WRAPAROUND #

    printf("%sChecking reuse across head and tail wrap...", prefix);

    for (size_t i = 0U; i < fifo->n; i++) {
        input = target_size + i;
        fifo_push(fifo, &input);
        if (fifo->err != FIFO_ERR_OK) {
            goto FIFO_INT_OPS_TEARDOWN;
        }

        fifo_pop(fifo, &value);
        if (fifo->err != FIFO_ERR_OK) {
            goto FIFO_INT_OPS_TEARDOWN;
        }

        assert(memcmp(&value, &input, sizeof(value)) == 0);
    }

    PASS();

    ret = true;

FIFO_INT_OPS_TEARDOWN:
    fifo_destroy(fifo, true);
    return ret;
}

int main(void) {
    test_empty_fifo();
    test_full_fifo();
    test_partial_full_fifo_1();
    test_partial_full_fifo_2();
    fifo_destroy(NULL, false);
    fifo_destroy(NULL, true);
    pinit_ops();

    if (!int_ops()) {
        fprintf(stderr, "MAIN: FIFO integer test failed.\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
