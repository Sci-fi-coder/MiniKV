#ifndef STORE_H
#define STORE_H

#define MAX_KEYS 256
#define MAX_KEY_LEN 64
#define MAX_VAL_LEN 256

typedef struct Entry {
    char key[MAX_KEY_LEN];
    char value[MAX_VAL_LEN];
    int occupied;
} Entry;

typedef struct KVStore {
    Entry entries[MAX_KEYS];
    int count;
} KVStore;

void store_init(KVStore *store);
int store_set(KVStore *store, const char *key, const char *value);
const char *store_get(KVStore *store, const char *key);
int store_delete(KVStore *store, const char *key);
void store_dump(KVStore *store);

#endif
