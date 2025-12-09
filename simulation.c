#include <stdio.h>
#include <stdlib.h>

#define Q_MAX 20

typedef struct {
    int data[Q_MAX];
    int front;
    int rear;    
} LinearQueue;

void q_init(LinearQueue *q) {
    q->front = 0;
    q->rear = 0;
}

int q_is_empty(const LinearQueue *q) {
    return q->front == q->rear;
}

int q_is_full(const LinearQueue *q) {
    return q->rear == Q_MAX;
}

int q_enqueue(LinearQueue *q, int val) {
    if (q_is_full(q)) return 0;
    q->data[q->rear] = val;
    q->rear++;
    return 1;
}

int q_dequeue(LinearQueue *q, int *out) {
    if (q_is_empty(q)) return 0;
    *out = q->data[q->front];
    q->front++;
    return 1;
}

int q_peek(const LinearQueue *q, int *out) {
    if (q_is_empty(q)) return 0;
    *out = q->data[q->front];
    return 1;
}

void q_display(const LinearQueue *q) {
    printf("\n--- Linear Queue Internal State ---\n");
    printf("capacity = %d, elements = %d\n", Q_MAX, q->rear - q->front);
    printf("front index = %d, rear index = %d\n", q->front, q->rear);
    printf("buffer (index:value):\n");

    for (int i = 0; i < Q_MAX; i++) {
        if (i >= q->front && i < q->rear) {
            printf(" [%2d] : %d", i, q->data[i]);
            if (i == q->front) printf("  <-- front");
            if (i == q->rear - 1) printf("  <-- rear-1");
            printf("\n");
        } else {
            printf(" [%2d] : --\n", i);
        }
    }

    printf("-----------------------------------\n");
}

void auto_demo() {
    LinearQueue q;
    q_init(&q);
    printf("\nAuto Demo: enqueue 1..8, dequeue 3 elements\n");
    for (int i = 1; i <= 8; i++) {
        q_enqueue(&q, i);
        printf("\nEnqueued %d\n", i);
        q_display(&q);
    }
    
    for (int i = 0; i < 3; i++) {
        int out;
        q_dequeue(&q, &out);
        printf("\nDequeued %d\n", out);
        q_display(&q);
    }
    printf("\nAuto demo finished.\n");
}

/* interactive menu */
void interactive() {
    LinearQueue q;
    q_init(&q);
    int choice;
    while (1) {
        printf("\n--- Linear Queue Menu ---\n");
        printf("1. Enqueue\n");
        printf("2. Dequeue\n");
        printf("3. Peek\n");
        printf("4. Display internal state\n");
        printf("5. Auto Demo\n");
        printf("6. Exit\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) { while (getchar() != '\n'); continue; }
        while (getchar() != '\n');  // clear buffer
        if (choice == 1) {
            int v;
            printf("Enter value to enqueue: ");
            if (scanf("%d", &v) != 1) { while (getchar() != '\n'); printf("Invalid.\n"); continue; }
            while (getchar() != '\n');
            if (!q_enqueue(&q, v))
                printf("Enqueue failed: queue overflow\n");
            else {
                printf("Enqueued %d\n", v);
                q_display(&q);
            }
            
        } else if (choice == 2) {
            int out;
            if (!q_dequeue(&q, &out))
                printf("Dequeue failed: queue underflow\n");
            else {
                printf("Dequeued %d\n", out);
                q_display(&q);
            }

        } else if (choice == 3) {
            int out;
            if (!q_peek(&q, &out))
                printf("Queue empty\n");
            else
                printf("Front element = %d\n", out);

        } else if (choice == 4) {
            q_display(&q);

        } else if (choice == 5) {
            auto_demo();

        } else if (choice == 6) {
            printf("Exiting.\n");
            break;

        } else {
            printf("Invalid choice.\n");
        }
    }
}

int main() {
    printf("Linear Queue Simulation\n");
    interactive();
    return 0;
}
