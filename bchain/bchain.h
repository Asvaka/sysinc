#ifndef _BCHAIN
#define _BCHAIN

#include <stdint.h>
#include <time.h>
#include "list_t.h"
#include "shainc.c"
#include "tx.h"
#include "tx.c"

typedef struct digest_struct digest;

typedef struct block_struct *block;

typedef struct blockchain_struct *bchain;

bchain bchain_new();

/* void bchain_mine(); */

void bchain_append(bchain chain, block new);

block bchain_latest(bchain chain);

block block_new(bchain chain/*, digest m_root*/);

#endif
