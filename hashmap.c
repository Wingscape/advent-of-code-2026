#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>
#include "hashmap.h"

// l_ means linked list, h_ means hashmap

void
l_push(node_t **head, int data[2]) {
    bool is_exists = false;
    node_t *current = *head;

    while (current != NULL) {
        if (current->data[0] == data[0]) {
            is_exists = true;
            current->data[1] = data[1];
            break;
        }

        current = current->next;
    }

    if (!is_exists) {
        node_t *new_node = malloc(sizeof(node_t));
        new_node->data[0] = data[0];
        new_node->data[1] = data[1];
        new_node->next = *head;
        *head = new_node;
    }
}

int
l_get(node_t *head, int key) {
    node_t *current = head;
    int result = 0;

    while (current != NULL) {
        if (current->data[0] == key) {
            result = current->data[1];
            break;
        }

        current = current->next;
    }

    return result;
}

void
l_print(node_t *head) {
    node_t *current = head;

    while (current != NULL) {
        printf("key: %d, value: %d\n", current->data[0], current->data[1]);
        current = current->next;
    }
}

void
l_free(node_t *head) {
    node_t *current = head;
    node_t *next = NULL;

    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }
}

void
h_put(node_t **buckets, int key, int value) {
    int index = key % BASE_MOD;
    int arr[] = {key, value};
    l_push(&buckets[index], arr);
}

int
h_get(node_t **buckets, int key) {
    int index = key % BASE_MOD;
    return l_get(buckets[index], key);
}

void
h_print(node_t **buckets) {
    for (int i = 0; i < BASE_MOD; i++) {
        l_print(buckets[i]);
    }
}

void
h_free(node_t **buckets) {
    for (int i = 0; i < BASE_MOD; i++) {
        if (buckets[i] != NULL) {
            l_free(buckets[i]);
        }
    }
}

// int
// main(void) {
//     // for future: accept char for key
//     node_t *buckets[BASE_MOD] = {NULL};
//     h_put(buckets, 1, 9);
//     h_put(buckets, 2, 8);
//     h_put(buckets, 3, 7);
//     printf("1 is equal to? %d\n", h_get(buckets, 1));

//     return 0;
// }
