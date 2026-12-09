#include "bchain.h"
#include <time.h>
#include <stdint.h>
#include "bigrsa.c"

#define KEY_SIZE 4096 / 8 * sizeof(uint64_t)

typedef struct signed_tx_struct signtx;

typedef struct hash_tree_struct hash_tree;

hash_tree hash_tree_new();

void append_tx(hash_tree h, signtx tx);

uint32_t* get_merkle(signtx* txs, size_t num_tx);
