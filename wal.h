#ifndef WAL_H
#define WAL_H

#include "store.h"

#define WAL_FILE "data/wal.log"

typedef enum LogOp {
    OP_SET,
    OP_DELETE
} LogOp;

typedef struct LogEntry {
    LogOp op;
    char key[MAX_KEY_LEN];
    char value[MAX_VAL_LEN];
} LogEntry;

int wal_append(LogOp op, const char *key, const char *value);
int wal_recover(KVStore *store);

#endif
