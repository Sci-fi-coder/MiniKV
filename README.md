# MiniKV

MiniKV is a small embedded key-value store written in C with an in-memory hash table, write-ahead logging, and an interactive REPL.

## Features

- In-memory hash table using djb2 hashing and linear probing
- Write-ahead log (WAL) crash recovery
- Interactive REPL for setting, reading, deleting, and listing keys
- Clean Makefile build for Unix-like environments

## Project Structure

```text
MiniKV/
├── main.c          # Program entry point and REPL loop
├── store.c         # In-memory hash table implementation
├── store.h         # Store constants, structs, and function declarations
├── wal.c           # Write-ahead log append and recovery logic
├── wal.h           # WAL constants, structs, and function declarations
├── commands.c      # REPL command handlers
├── commands.h      # Command handler declarations
├── Makefile        # Build, run, and clean targets
├── README.md       # Project documentation
└── data/
    └── .gitkeep    # Keeps the data directory in version control
```

## Build & Run

### Windows

Compile with GCC:

```powershell
gcc -Wall -Wextra -g -o minikv.exe main.c store.c wal.c commands.c
```

Run:

```powershell
.\minikv.exe
```

### Linux / Mac

Build with Make:

```sh
make
```

Run:

```sh
make run
```

Clean generated files:

```sh
make clean
```

## REPL Commands

| Command | Usage | Description |
| --- | --- | --- |
| `SET` | `SET <key> <value>` | Stores or updates a key-value pair. |
| `GET` | `GET <key>` | Prints the value for a key, or `NOT FOUND`. |
| `DELETE` | `DELETE <key>` | Deletes a key if it exists. |
| `DUMP` | `DUMP` | Prints all occupied entries as `key -> value`. |
| `HELP` | `HELP` | Prints available commands and usage. |
| `EXIT` | `EXIT` | Exits the REPL cleanly. `QUIT` is also supported. |

## How WAL Works

MiniKV writes each mutating operation to `data/wal.log` before applying it to the in-memory store. This write-ahead logging guarantee means that, after a restart, MiniKV can replay the WAL and recover the latest known state. `SET` records restore values, while `DELETE` records remove keys during recovery.

## Future Improvements

- Persistence via snapshots
- TTL/expiry for keys
- TCP server for remote access
- LRU eviction
