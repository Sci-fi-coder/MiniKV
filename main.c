#include <windows.h>

#include "commands.h"
#include "store.h"
#include "wal.h"

#include <stdio.h>
#include <string.h>

#define INPUT_LEN 512

int main(void)
{
    KVStore store;
    char line[INPUT_LEN];

    SetConsoleOutputCP(CP_UTF8);

    printf("MiniKV - Embedded Key-Value Store\n");
    printf("v1.0\n");

    store_init(&store);
    wal_recover(&store);

    while (1) {
        char *command;
        char *key;
        char *value;

        printf("> ");

        if (fgets(line, sizeof(line), stdin) == NULL) {
            printf("\n");
            break;
        }

        line[strcspn(line, "\n")] = '\0';

        command = strtok(line, " \t");
        if (command == NULL) {
            continue;
        }

        if (strcmp(command, "SET") == 0) {
            key = strtok(NULL, " \t");
            value = strtok(NULL, "");

            if (key != NULL && value != NULL) {
                while (*value == ' ' || *value == '\t') {
                    value++;
                }
                cmd_set(&store, key, value);
            } else {
                printf("Unknown command. Type HELP for usage.\n");
            }
        } else if (strcmp(command, "GET") == 0) {
            key = strtok(NULL, " \t");

            if (key != NULL) {
                cmd_get(&store, key);
            } else {
                printf("Unknown command. Type HELP for usage.\n");
            }
        } else if (strcmp(command, "DELETE") == 0) {
            key = strtok(NULL, " \t");

            if (key != NULL) {
                cmd_delete(&store, key);
            } else {
                printf("Unknown command. Type HELP for usage.\n");
            }
        } else if (strcmp(command, "DUMP") == 0) {
            cmd_dump(&store);
        } else if (strcmp(command, "HELP") == 0) {
            cmd_help();
        } else if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
            break;
        } else {
            printf("Unknown command. Type HELP for usage.\n");
        }
    }

    return 0;
}
