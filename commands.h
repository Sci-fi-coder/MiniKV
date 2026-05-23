#ifndef COMMANDS_H
#define COMMANDS_H

#include "store.h"

void cmd_set(KVStore *store, const char *key, const char *value);
void cmd_get(KVStore *store, const char *key);
void cmd_delete(KVStore *store, const char *key);
void cmd_dump(KVStore *store);
void cmd_help(void);

#endif
