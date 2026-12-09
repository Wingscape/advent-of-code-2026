// include guard
#ifndef __hashmap_h__
#define __hashmap_h__
#define BASE_MOD 997

typedef struct __node_t {
    int data[2];
    struct __node_t *next;
} node_t;

void h_put(node_t **buckets, int key, int value);
int h_get(node_t **buckets, int key);
void h_print(node_t **buckets);
void h_free(node_t **buckets);

#endif
