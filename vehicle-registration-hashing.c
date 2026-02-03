#include <stdio.h>
#include <stdlib.h>

#define SIZE 10
#define EMPTY -1

int table[SIZE];
int collisions = 0, insertions = 0;

/* Initialize hash table */
void initTable() {
    for (int i = 0; i < SIZE; i++)
        table[i] = EMPTY;
    collisions = insertions = 0;
}

/* Hash function */
int hash(int key) {
    return key % SIZE;
}

/* Display hash table */
void display(const char* method) {
    printf("\n=== %s ===\n", method);
    printf("Index | Vehicle\n");
    printf("------|---------\n");
    for (int i = 0; i < SIZE; i++) {
        if (table[i] == EMPTY)
            printf("  %d   | Empty\n", i);
        else
            printf("  %d   | %d\n", i, table[i]);
    }
    printf("\nInsertions: %d\nCollisions: %d\nLoad Factor: %.1f%%\n",
           insertions, collisions, (float)insertions / SIZE * 100);
}

/* Linear Probing */
void linearProbe(int reg) {
    int idx = hash(reg);
    int probes = 0;

    printf("Inserting %d: %d", reg, idx);

    while (table[idx] != EMPTY) {
        collisions++;
        probes++;
        idx = (idx + 1) % SIZE;
        printf(" -> %d", idx);
    }

    table[idx] = reg;
    insertions++;
    printf(" [%d probes]\n", probes);
}

/* Quadratic Probing */
void quadraticProbe(int reg) {
    int orig = hash(reg);
    int idx = orig;
    int i = 0;

    printf("Inserting %d: %d", reg, idx);

    while (table[idx] != EMPTY && i < SIZE) {
        collisions++;
        i++;
        idx = (orig + i * i) % SIZE;
        printf(" -> %d", idx);
    }

    if (i < SIZE) {
        table[idx] = reg;
        insertions++;
        printf(" [%d probes]\n", i);
    } else {
        printf(" [TABLE FULL]\n");
    }
}

/* Demo */
void demo(int method) {
    int vehicles[] = {1234, 2341, 3412, 4123, 5678};
    initTable();

    printf("\n=== %s PROBING DEMO ===\n", method ? "QUADRATIC" : "LINEAR");

    for (int i = 0; i < 5; i++) {
        if (method)
            quadraticProbe(vehicles[i]);
        else
            linearProbe(vehicles[i]);
    }

    display(method ? "QUADRATIC PROBING" : "LI
