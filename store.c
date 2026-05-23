#include "store.h"

#include <stdio.h>
#include <string.h>

static unsigned long hash_key(const char *key)
{
    unsigned long hash = 5381;
    int c;

    while ((c = *key++) != '\0') {
        hash = ((hash << 5) + hash) + (unsigned char)c;
    }

    return hash;
}

void store_init(KVStore *store)
{
    memset(store, 0, sizeof(*store));
}

int store_set(KVStore *store, const char *key, const char *value)
{
    unsigned long hash = hash_key(key);

    for (int i = 0; i < MAX_KEYS; i++) {
        int index = (int)((hash + i) % MAX_KEYS);
        Entry *entry = &store->entries[index];

        if (!entry->occupied || strcmp(entry->key, key) == 0) {
            if (!entry->occupied) {
                store->count++;
            }

            strncpy(entry->key, key, MAX_KEY_LEN - 1);
            entry->key[MAX_KEY_LEN - 1] = '\0';
            strncpy(entry->value, value, MAX_VAL_LEN - 1);
            entry->value[MAX_VAL_LEN - 1] = '\0';
            entry->occupied = 1;
            return 0;
        }
    }

    return -1;
}

const char *store_get(KVStore *store, const char *key)
{
    unsigned long hash = hash_key(key);

    for (int i = 0; i < MAX_KEYS; i++) {
        int index = (int)((hash + i) % MAX_KEYS);
        Entry *entry = &store->entries[index];

        if (entry->occupied && strcmp(entry->key, key) == 0) {
            return entry->value;
        }
    }

    return NULL;
}

int store_delete(KVStore *store, const char *key)
{
    unsigned long hash = hash_key(key);

    for (int i = 0; i < MAX_KEYS; i++) {
        int index = (int)((hash + i) % MAX_KEYS);
        Entry *entry = &store->entries[index];

        if (entry->occupied && strcmp(entry->key, key) == 0) {
            entry->occupied = 0;
            store->count--;
            return 0;
        }
    }

    return -1;
}

void store_dump(KVStore *store)
{
    for (int i = 0; i < MAX_KEYS; i++) {
        Entry *entry = &store->entries[i];

        if (entry->occupied) {
            printf("%s -> %s\n", entry->key, entry->value);
        }
    }
}
