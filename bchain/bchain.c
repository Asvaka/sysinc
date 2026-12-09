#include "bchain.h"

/* So I access for dev purposes (and cause I'm out of time) */
#include "tx.c"

struct digest_struct {
	/* sha256 - 8 * 32 = 256 */
	uint32_t h[8];
};

struct block_struct {
	/* hash of previous block */
	digest prev_h;
	/* hash of transaction tree */
	digest tree_h;
	/* time stamp */
	time_t time_s;
	/* number used once */
	digest n_once; /* Nonce has to be digest sized. Why? */
};

struct blockchain_struct {
	/* List holding all of the blocks in the blockchain */
	list_t chain;
	size_t num_blocks;
};

bchain bchain_new() {
	bchain b = malloc(sizeof(struct blockchain_struct));
	b->chain = list_new();
	b->num_blocks = 0;

	block genesis = malloc(sizeof(struct block_struct));
	memset(genesis->prev_h.h, 0, 4 * 8);
	memset(genesis->tree_h.h, 0, 4 * 8);
	genesis->time_s = 0;
	memset(genesis->n_once.h, 0, 4 * 8);
	
	bchain_append(b, genesis);

	return b;
}

void bchain_append(bchain chain, block new) {
	/* For right now just gonna attach stuff, but this could be used to verify transactions/compare timestamps */
	list_append(chain->chain, (void*)new);
	chain->num_blocks += 1;
}

block bchain_latest(bchain chain) {
	return (block)list_get(chain->chain, chain->num_blocks-1);
}

block block_new(bchain chain/*, digest m_root*/) {
	block b = malloc(sizeof(struct block_struct));
	uint32_t* temp;
	/*FILE *fp = fopen("/dev/urandom", "r");
	size_t l;*/
	temp = sha256((void*)bchain_latest(chain), sizeof(struct block_struct));
	memcpy(b->prev_h.h, temp, 32);:
	/*b->tree_h = m_root;*/
	b->time_s = 0;

	/*l = fread(b->n_once, 4, 8, fp);
	fclose(fp);*/


	
	free(temp);

	return b;
}

/*uint16_t generateRandom16Bit() {
	FILE *fp = fopen("/dev/urandom", "r");
	uint16_t rd_num;
	size_t l;

	/ Now returns 16 bit int /
	l = fread(&rd_num, 2, 1, fp);
	(void)l;
	fclose(fp);

	rd_num = rd_num % (5460 - 10000 - 1) + 5460;

	return rd_num;
}*/

int main() {
	bchain b = bchain_new();
	block bl, g;
	int i;

	/* Couldn't implement transaction tracking in time */
	/*signtx stx;
	digest d;
	uint32_t* temp;
	
	memset(stx.send_n, 1, 64);
	memset(stx.chunks, 2, 64 * 3);
	stx.digest = malloc(32);
	memset(stx.digest, 0, 32);

    temp = get_merkle(&stx, 1);
	memcpy(d.h, temp, 32);*/

	bl = block_new(b/*, d*/);

	printf("First block prev_h:\n");
	for (i = 0; i < 8; i++) {
		printf("%08x", bl->prev_h.h[i]);
	}
	printf("\n");

	g = bchain_latest(b);

	printf("Starting (empty) block:\n");
	for (i = 0; i < 8; i++) {
		printf("%08x", g->prev_h.h[i]);
	}
	printf("\n");
	 
	printf("Blockchain starting pointer:\n");
	printf("%p\n", g);

	bchain_append(b, bl);

	g = bchain_latest(b);

	printf("First block after appending to blockchain:\n");
	for (i = 0; i < 8; i++) {
		printf("%08x", g->prev_h.h[i]);
	}
	printf("\n");

	printf("First block pointer:\n");
	printf("%p\n", g);

	return 0;
}
