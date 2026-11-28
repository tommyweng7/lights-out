#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include "lib/bdict.h"
#include "lib/hdict.h"
#include "lib/bitvector.h"


static void* entry_key(hdict_entry e) {
    board_data* bd = (board_data*) e;
    return (void*)&(bd->board);
}


//casts to bitvector_equal for comparison
static bool key_equal(void* a, void* b) {
    bitvector* ka = (bitvector*)a;
    bitvector* kb = (bitvector*)b;
    return bitvector_equal(*ka, *kb);
}

//hashes bitvector key
static size_t key_hash(void* key) {
    bitvector* b = (bitvector*) key;
    size_t h = 0;
    for (index_t i = 0; i < BITVECTOR_LIMIT; i++) {
        if (bitvector_get(*b, i)) {
            h ^= (1UL << (i % (8 * sizeof(size_t))));
    }
    
    //this is used to reduce collisions
    h ^= h >> 16;
    h *= 0x45d9f3b;
    h ^= h >> 16;
    return h;
}



static void entry_free(hdict_entry e) {
    free(e); }



hdict_t bdict_new(size_t capacity) {
    return hdict_new(capacity, entry_key, key_equal, key_hash, entry_free);
}

void bdict_insert(hdict_t H, board_data* DAT) {
    hdict_insert(H, (hdict_entry)DAT);
}


//returns NULL if not found
board_data* bdict_lookup(hdict_t H, bitvector B) {
    return (board_data*) hdict_lookup(H, &B);
}