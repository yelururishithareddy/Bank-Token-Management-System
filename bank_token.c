/*
 * Bank Token Management System
 * Data Structure: Circular Queue (array based), written from scratch.
 * Each service counter has TWO circular queues: Senior Citizen and Normal.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_SIZE 10       /* capacity of every circular queue */
#define NUM_COUNTERS 3
#define NAME_LEN 30

const char *COUNTER_NAMES[NUM_COUNTERS] = {"Cash", "Loan", "Enquiry"};

typedef struct {
    int number;
    char name[NAME_LEN];
    int counter;      /* 0..NUM_COUNTERS-1 */
    bool senior;
} Token;

/* Invariant: rear = (front + count - 1) % MAX_SIZE */
typedef struct {
    Token data[MAX_SIZE];
    int front, rear, count;
} CircularQueue;

/* ---------------- Circular Queue operations ---------------- */

void initQueue(CircularQueue *q) {
    q->front = 0;
    q->rear = -1;
    q->count = 0;
}

bool isEmpty(const CircularQueue *q) { return q->count == 0; }
bool isFull(const CircularQueue *q)  { return q->count == MAX_SIZE; }

/* O(1) */
bool enqueue(CircularQueue *q, Token t) {
    if (isFull(q)) return false;
    q->rear = (q->rear + 1) % MAX_SIZE;      /* wrap-around */
    q->data[q->rear] = t;
    q->count++;
    return true;
}

/* O(1) */
bool dequeue(CircularQueue *q, Token *out) {
    if (isEmpty(q)) return false;
    *out = q->data[q->front];
    q->front = (q->front + 1) % MAX_SIZE;    /* wrap-around */
    q->count--;
    return true;
}

/* O(1) */
bool peek(const CircularQueue *q, Token *out) {
    if (isEmpty(q)) return false;
    *out = q->data[q->front];
    return true;
}

/* O(n): 0-based position from front, -1 if not found */
int search(const CircularQueue *q, int tokenNo) {
    for (int i = 0; i < q->count; i++) {
        if (q->data[(q->front + i) % MAX_SIZE].number == tokenNo) return i;
    }
    return -1;
}

/* O(n): is this name already waiting in this queue? */
bool containsName(const CircularQueue *q, const char *name) {
    for (int i = 0; i < q->count; i++) {
        if (strcmp(q->data[(q->front + i) % MAX_SIZE].name, name) == 0) return true;
    }
    return false;
}

/* O(n): remove a token from the middle (customer leaves), order preserved */
bool cancelToken_q(CircularQueue *q, int tokenNo) {
    int idx = search(q, tokenNo);
    if (idx == -1) return false;
    for (int i = idx; i < q->count - 1; i++) {
        q->data[(q->front + i) % MAX_SIZE] = q->data[(q->front + i + 1) % MAX_SIZE];
    }
    q->rear = (q->rear - 1 + MAX_SIZE) % MAX_SIZE;
    q->count--;
    return true;
}

/* O(n) */
void displayQueue(const CircularQueue *q) {
    if (isEmpty(q)) {
        printf("    (empty)\n");
        return;
    }
    for (int i = 0; i < q->count; i++) {
        const Token *t = &q->data[(q->front + i) % MAX_SIZE];
        printf("    [%d] Token %d - %s\n", i + 1, t->number, t->name);
    }
}

void showPointers(const CircularQueue *q) {
    printf("    front=%d rear=%d count=%d/%d\n", q->front, q->rear, q->count, MAX_SIZE);
}

/* ---------------- Bank data ---------------- */

CircularQueue normalQ[NUM_COUNTERS];
CircularQueue seniorQ[NUM_COUNTERS];
int nextToken = 1;

/* ---------------- Input helpers (invalid input handling) ---------------- */

int readInt(const char *prompt, int lo, int hi) {
    char line[64];
    while (true) {
        printf("%s", prompt);
        if (fgets(line, sizeof(line), stdin) == NULL) {
            clearerr(stdin);
            continue;
        }
        char *end;
        long v = strtol(line, &end, 10);
        while (*end == ' ' || *end == '\t') end++;      /* allow trailing spaces */
        if (end != line && (*end == '\n' || *end == '\0') && v >= lo && v <= hi)
            return (int)v;
        printf("  Invalid input. Enter a number between %d and %d.\n", lo, hi);
    }
}

void readName(char *name, int maxLen) {
    while (true) {
        printf("Customer name: ");
        if (fgets(name, maxLen, stdin) == NULL) {
            clearerr(stdin);
            continue;
        }
        size_t len = strlen(name);
        if (len > 0 && name[len - 1] == '\n') {
            name[len - 1] = '\0';
        } else {                                        /* too long: flush the rest */
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}
            printf("  Name too long (max %d chars).\n", maxLen - 1);
            continue;
        }
        if (strlen(name) == 0) {
            printf("  Name cannot be empty.\n");
            continue;
        }
        return;
    }
}

int chooseCounter(void) {
    printf("Counters: ");
    for (int i = 0; i < NUM_COUNTERS; i++) printf("%d=%s  ", i + 1, COUNTER_NAMES[i]);
    printf("\n");
    return readInt("Select counter: ", 1, NUM_COUNTERS) - 1;
}

/* ---------------- Bank operations ---------------- */

void issueToken(void) {
    Token t;
    readName(t.name, NAME_LEN);
    t.counter = chooseCounter();
    t.senior = readInt("Senior citizen? (1=Yes, 0=No): ", 0, 1) == 1;

    /* duplicate check */
    if (containsName(&normalQ[t.counter], t.name) || containsName(&seniorQ[t.counter], t.name)) {
        printf("  Duplicate: %s is already waiting at %s.\n", t.name, COUNTER_NAMES[t.counter]);
        return;
    }

    t.number = nextToken;
    CircularQueue *q = t.senior ? &seniorQ[t.counter] : &normalQ[t.counter];
    if (!enqueue(q, t)) {
        printf("  Queue FULL at %s. Please try later.\n", COUNTER_NAMES[t.counter]);
        return;
    }
    nextToken++;
    printf("  Token %d issued to %s for %s%s.\n", t.number, t.name,
           COUNTER_NAMES[t.counter], t.senior ? " (Senior queue)" : "");
}

void serveNext(void) {
    int c = chooseCounter();
    Token t;
    /* senior citizens are served first */
    if (dequeue(&seniorQ[c], &t) || dequeue(&normalQ[c], &t)) {
        printf("  Now serving Token %d - %s at %s%s.\n", t.number, t.name,
               COUNTER_NAMES[c], t.senior ? " (Senior)" : "");
    } else {
        printf("  No customers waiting at %s (queue EMPTY).\n", COUNTER_NAMES[c]);
    }
}

void peekNext(void) {
    int c = chooseCounter();
    Token t;
    if (peek(&seniorQ[c], &t) || peek(&normalQ[c], &t)) {
        printf("  Next up at %s: Token %d - %s\n", COUNTER_NAMES[c], t.number, t.name);
    } else {
        printf("  No customers waiting at %s (queue EMPTY).\n", COUNTER_NAMES[c]);
    }
}

void cancelToken(void) {
    int no = readInt("Token number to cancel: ", 1, 100000);
    for (int c = 0; c < NUM_COUNTERS; c++) {
        if (cancelToken_q(&seniorQ[c], no) || cancelToken_q(&normalQ[c], no)) {
            printf("  Token %d cancelled from %s.\n", no, COUNTER_NAMES[c]);
            return;
        }
    }
    printf("  Token %d not found.\n", no);
}

void searchToken(void) {
    int no = readInt("Token number to search: ", 1, 100000);
    for (int c = 0; c < NUM_COUNTERS; c++) {
        int p = search(&seniorQ[c], no);
        if (p != -1) {
            printf("  Token %d is at %s (Senior queue), %d customer(s) ahead.\n",
                   no, COUNTER_NAMES[c], p);
            return;
        }
        p = search(&normalQ[c], no);
        if (p != -1) {
            printf("  Token %d is at %s, %d customer(s) ahead (seniors go first).\n",
                   no, COUNTER_NAMES[c], p + seniorQ[c].count);
            return;
        }
    }
    printf("  Token %d not found.\n", no);
}

void displayAll(void) {
    for (int c = 0; c < NUM_COUNTERS; c++) {
        printf("\n=== %s Counter ===\n", COUNTER_NAMES[c]);
        printf("  Senior queue:\n");
        displayQueue(&seniorQ[c]);
        showPointers(&seniorQ[c]);
        printf("  Normal queue:\n");
        displayQueue(&normalQ[c]);
        showPointers(&normalQ[c]);
    }
}

int main(void) {
    for (int i = 0; i < NUM_COUNTERS; i++) {
        initQueue(&normalQ[i]);
        initQueue(&seniorQ[i]);
    }

    printf("====== BANK TOKEN MANAGEMENT SYSTEM (Circular Queue) ======\n");
    while (true) {
        printf("\n1. Issue token\n2. Serve next customer\n3. Peek next customer\n"
               "4. Cancel token\n5. Search token\n6. Display all queues\n0. Exit\n");
        int ch = readInt("Enter choice: ", 0, 6);
        switch (ch) {
            case 1: issueToken(); break;
            case 2: serveNext(); break;
            case 3: peekNext(); break;
            case 4: cancelToken(); break;
            case 5: searchToken(); break;
            case 6: displayAll(); break;
            case 0: printf("Thank you. Goodbye!\n"); return 0;
        }
    }
}
