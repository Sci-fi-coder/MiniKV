#include "store.h"
#include "wal.h"

#include <stdio.h>
#include <string.h>

int wal_append(LogOp op, const char *key, const char *value)
{
    FILE *file = fopen(WAL_FILE, "ab");
    LogEntry entry;

    if (file == NULL) {
        return -1;
    }

    memset(&entry, 0, sizeof(entry));
    entry.op = op;
    strncpy(entry.key, key, MAX_KEY_LEN - 1);
    if (value != NULL) {
        strncpy(entry.value, value, MAX_VAL_LEN - 1);
    }

    if (fwrite(&entry, sizeof(entry), 1, file) != 1) {
        fclose(file);
        return -1;
    }

    if (fflush(file) != 0) {
        fclose(file);
        return -1;
    }

    if (fclose(file) != 0) {
        return -1;
    }

    return 0;
}

int wal_recover(KVStore *store)
{
    FILE *file = fopen(WAL_FILE, "rb");
    LogEntry entry;
    int recovered = 0;

    if (file == NULL) {
        printf("No WAL found, starting fresh.\n");
        return 0;
    }

    while (fread(&entry, sizeof(entry), 1, file) == 1) {
        if (entry.op == OP_SET) {
            store_set(store, entry.key, entry.value);
            recovered++;
        } else if (entry.op == OP_DELETE) {
            store_delete(store, entry.key);
            recovered++;
        }
    }

    fclose(file);
    printf("Recovered %d entries from WAL\n", recovered);
    return 0;
}
