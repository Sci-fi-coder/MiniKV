#include "store.h"
#include "wal.h"
#include "commands.h"

#include <stdio.h>

void cmd_set(KVStore *store, const char *key, const char *value)
{
    wal_append(OP_SET, key, value);
    store_set(store, key, value);
    printf("OK\n");
}

void cmd_get(KVStore *store, const char *key)
{
    const char *value = store_get(store, key);

    if (value == NULL) {
        printf("NOT FOUND\n");
        return;
    }

    printf("%s\n", value);
}

void cmd_delete(KVStore *store, const char *key)
{
    wal_append(OP_DELETE, key, "");

    if (store_delete(store, key) == 0) {
        printf("DELETED\n");
        return;
    }

    printf("NOT FOUND\n");
}

void cmd_dump(KVStore *store)
{
    store_dump(store);
}

void cmd_help(void)
{
    printf("Available commands:\n");
    printf("  SET <key> <value>\n");
    printf("  GET <key>\n");
    printf("  DELETE <key>\n");
    printf("  DUMP\n");
    printf("  HELP\n");
    printf("  EXIT\n");
}
