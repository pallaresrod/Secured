# Secured

## About the project

**Secured** is a static C library, `libhashtable.a`, that implements a custom **hash function** and a **separate-chaining hash table**. It is the last project of the *Elementary Programming in C* module. It covers arrays combined with linked lists, function pointers, building a library and hashing algorithms.

## Building

```sh
make          # build libhashtable.a
make clean    # remove object files
make fclean   # remove object files, the library and the test binary
make re       # fclean + all
make test     # build the library and link bonus/main.c into ./test_hashtable
```

To use the library in your own program:

```sh
gcc main.c -Iinclude -L. -lhashtable -o my_program
```

## API

All of these are declared in [include/hashtable.h](include/hashtable.h).

```c
// Hash function
int hash(char *key, int len);

// Create & destroy table
hashtable_t *new_hashtable(int (*hash)(char *, int), int len);
void delete_hashtable(hashtable_t *ht);

// Handle table
int ht_insert(hashtable_t *ht, char *key, char *value);
int ht_delete(hashtable_t *ht, char *key);
char *ht_search(hashtable_t *ht, char *key);
void ht_dump(hashtable_t *ht);
```

| Function | Description | Returns |
|---|---|---|
| `hash` | Hashes `key`. `len` is the size of the table. Returns the raw hash; the caller applies `% len` to get the bucket index. | the hash value |
| `new_hashtable` | Allocates a table with `len` buckets that uses the given hash function. | the table, or `NULL` on error |
| `delete_hashtable` | Frees every node, every stored value and the table itself. | — |
| `ht_insert` | Hashes `key` and stores a copy of `value` in bucket `hash % size`. | `0` on success, `84` on error |
| `ht_delete` | Removes the entry for `key`. | `0` on success, `84` if not found or on error |
| `ht_search` | Looks up `key`. | the stored value, or `NULL` |
| `ht_dump` | Prints every bucket and its entries. | — |

### Data structures

```c
typedef struct node_s {
    int hash;               // full (unreduced) hash of the key
    char *key;              // heap copy of the key
    char *value;            // heap copy of the value
    struct node_s *prev;
    struct node_s *next;
} node_t;

typedef struct hashtable_s {
    node_t **items;         // array of `size` bucket heads
    int size;               // number of buckets
    int (*hash)(char *, int);
} hashtable_t;
```

Each bucket is a **doubly linked list**. When two keys land in the same bucket (a *collision*), the new entry is pushed to the front of that bucket's list. This is called *separate chaining*.

### Hash function

The hash function in [src/main.c](src/main.c) is based on **Adler-32**. It keeps two running sums, `a` and `b`, modulo `65521` (the largest prime below 2¹⁶), and combines them as `(b << 16) | a`. Every byte of the key is used, and the top bit is cleared so the result is never negative. The `len` parameter is not used, because the table applies `% size` itself.

The followed criteria for a good hash function:

1. The output depends only on the input (any constant must be justified).
2. Every byte of the input is used.
3. Two nearly identical inputs give very different outputs.
4. Keys are spread evenly across the table.

## Example

```c
#include "hashtable.h"

int main(void)
{
    hashtable_t *ht = new_hashtable(&hash, 4);

    ht_insert(ht, "Vision", "./Documents/Tournament/Modules/Vision");
    ht_insert(ht, "Kratos", "./Trash/Hollidays_Pics/.secret_folder/kratos.ai");
    ht_insert(ht, "<3", "+33 6 31 45 61 23 71");
    ht_dump(ht);
    delete_hashtable(ht);
    return 0;
}
```

`ht_dump` prints output like this (the hash values depend on the hash function):

```
[0]:
> 13116 - +33 6 31 45 61 23 71
[1]:
> 1769199557 - ./Documents/Tournament/Modules/Vision
[2]:
> 1952572858 - ./Trash/Hollidays_Pics/.secret_folder/kratos.ai
[3]:
```

## Running the tests

The test program is [bonus/main.c](bonus/main.c). It inserts five keys into a table of size 8, dumps the table, deletes `key2`, dumps it again, then frees everything.

```sh
make test          # builds libhashtable.a, then links bonus/main.c into ./test_hashtable
./test_hashtable
```

The first dump should show five entries. The second dump should show the same entries except `key2`.

To add your own checks, edit `bonus/main.c` and run `make test` again.

## Project layout

```
.
├── Makefile
├── include/
│   ├── hashtable.h      # public API (imposed by the subject)
│   ├── my.h             # internal umbrella header
│   ├── utils.h          # string helpers
│   └── mini_printf.h    # minimal printf
├── src/
│   ├── main.c           # hash() and ht_dump()
│   ├── hashtable.c      # new/delete table, insert, delete, search
│   └── utils/           # find_node, mini_printf, my_strlen, my_strdup, my_strcmp
└── bonus/
    └── main.c           # small test program (make test)
```
