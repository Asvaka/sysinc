#ifndef _f
#define _f

#include "tx.h"

struct tx_struct {
	uint64_t send_n[KEY_SIZE]; /* 4096 bit sender modulus */
	uint64_t recv_n[KEY_SIZE]; /* 4096 bit recver modulus */
	uint64_t amount; 	/* $\exists$ ~2.1 quadrillion atomics, ~2^50 */
};

struct signed_tx_struct {
	uint64_t send_n[KEY_SIZE];    /* needed to decrypt */
	uint64_t chunks[3][KEY_SIZE]; /* The actual transaction, encrypted by RSA */ /* 3 chunks of up to size 64 */
	uint32_t* digest;		      /* sha256 */
};

struct hash_tree_struct {
	size_t num_tx;
	uint32_t* *merkle; /* malloc to 2 * numx_tx * sizeof(digest) */
	signtx *txtree; /* malloc to 	 numx_tx * sizeof(signtx) */
};

/*hash_tree hash_tree_new(signtx* txs, size_t num_tx) {
	size_t i;
	uint32_t* temp;
	hash_tree h = malloc(sizeof(struct hash_tree_struct));
	h.num_tx = num_tx;
	h.merkle = malloc(2 * num_tx * sizeof(digest));
	h.txtree = malloc(num_tx * sizeof(signtx));

	memcpy(h.txtree, txs, num_tx);

	memset(h.merkle, 0, 2 * num_tx * sizeof(digest));

	for (i = (2*num_tx) - 1; i > num_tx - 1; i--) {
		temp = sha256((void*)txs[i], sizeof(txs));
		memcpy(h.merkle[i], temp, sizeof(uint32_t) * 8);
		free(temp);
	}

	return h;
}*/

uint32_t* get_merkle(signtx* txs, size_t num_tx) {
	size_t i;
	uint32_t* temp;
	void* h_storage = malloc(sizeof(uint32_t) * 8 * 2);
	hash_tree h = {num_tx, malloc(2 * num_tx * sizeof(uint32_t) * 4), malloc(num_tx * sizeof(signtx))};
	
	memcpy(h.txtree, txs, num_tx);

	memset(h.merkle, 0, 2 * num_tx * sizeof(uint32_t) * 8);

	for (i = (2*num_tx) - 1; i > num_tx - 1; i--) {
		temp = sha256(&txs[i-num_tx], sizeof(signtx) * num_tx);
		memcpy(h.merkle[i], temp, sizeof(uint32_t) * 8);
		free(temp);
	}

	for (i = num_tx - 1; i > 0; i--) {
		memcpy(h_storage, h.merkle[(i*2)+1], sizeof(uint32_t) * 8);
		memcpy(h_storage + (sizeof(uint32_t) * 8), h.merkle[(i*2)+2], sizeof(uint32_t) * 8);
		
		temp = sha256((void*) h_storage, sizeof(uint32_t) * 8 * 2);
		memcpy(h.merkle[i], temp, sizeof(uint32_t) * 8);
		free(temp);
	}

	free(h.txtree);
	free(h_storage);

	return h.merkle[1];
}

/*int main() {

	return 0;
}*/

/*void append_tx(hash_tree h, signtx tx) {
	if (h.capacity == h.num_tx) {
		realloc(h.txtree, sizeof(signtx) * h.capacity * 2);
		h.capacity *= 2;
	}

	h.txtree[num_tx] = tx;
	h.num_tx += 1;
}*/

/*digest* get_merkle(hash_tree h) {
	size_t i;

	for (i = h.num_tx - 1; i > 0; i--) {

	}
}*/

#endif
