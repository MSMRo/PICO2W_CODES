#include <stdio.h>

#define BUF_SIZE 4

typedef struct {
    int data[BUF_SIZE];
    int head;
    int tail;
    int count;
} RingBuffer;

/* Initialize the buffer to an empty state */
void rb_init(RingBuffer *rb) {
    rb->head = 0;
    rb->tail = 0;
    rb->count = 0;
}

/* Push a value; returns 1 on success, 0 if full */
int rb_push(RingBuffer *rb, int value) {
    if (rb->count == BUF_SIZE) {
        return 0; /* Buffer full */
    }
    rb->data[rb->head] = value;
    rb->head = (rb->head + 1) % BUF_SIZE;
    rb->count++;
    return 1;
}

/* Pop a value into *out; returns 1 on success, 0 if empty */
int rb_pop(RingBuffer *rb, int *out) {
    if (rb->count == 0) {
        return 0; /* Buffer empty */
    }
    *out = rb->data[rb->tail];
    rb->tail = (rb->tail + 1) % BUF_SIZE;
    rb->count--;
    return 1;
}

int main(void) {
    RingBuffer rb;
    int val;

    rb_init(&rb);

    rb_push(&rb, 10);
    rb_push(&rb, 20);
    rb_push(&rb, 30);

    while (rb_pop(&rb, &val)) {
        printf("Read: %d\n", val);
    }

    return 0;
}