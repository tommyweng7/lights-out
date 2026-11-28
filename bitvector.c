/**************************************************************************/
/*              COPYRIGHT Carnegie Mellon University 2026                 */
/* Do not post this file or any derivative on a public site or repository */
/* SOLO assignment: you may not work with other students or use AI tools  */
/**************************************************************************/
/* Author:
*/
#include <stdbool.h>
#include "lib/bitvector.h"
#include "lib/contracts.h"

bitvector bitvector_new() {
    return 0;
}

bitvector bitvector_copy(bitvector b) {
    return b;
}

bool bitvector_get(bitvector b, index_t i) {
    REQUIRES(i < BITVECTOR_LIMIT);
    return (b >> i) & 1U;
}

bitvector bitvector_flip(bitvector b, index_t i) {
    REQUIRES(i < BITVECTOR_LIMIT);
    return b ^ ((bitvector)1U << i);
}
\//all bits must be equal
bool bitvector_equal(bitvector b1, bitvector b2) {
    return b1 == b2;
}

void bitvector_free(bitvector b) {
    (void)b; 
}