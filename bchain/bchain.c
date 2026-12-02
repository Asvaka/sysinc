#include "bchain.h"

struct digest_struct {
	/* sha256 - 8 * 32 = 256 */
	uint32_t h[8];
};

struct blockchain_struct {
	/* hash of previous block */
	digest prev_h;
	/* hash of transaction tree */
	digest tree_h;
	/* time stamp */
	time_t time_s;
}

int main() {
	return 0;
}
