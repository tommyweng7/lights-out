/**************************************************************************/
/*              COPYRIGHT Carnegie Mellon University 2026                 */
/* Do not post this file or any derivative on a public site or repository */
/* SOLO assignment: you may not work with other students or use AI tools  */
/**************************************************************************/
/* Author:
*/

#include <stdbool.h>
#include <stdio.h>
#include <stdint.h>
#include <assert.h>
#include "lib/contracts.h"
#include "lib/xalloc.h"
#include "lib/bitvector.h"
#include "lib/bdict.h"

typedef int move_t;

board_data* make_board_data(bitvector b, move_t m) {
    board_data* bd = xmalloc(sizeof(board_data));
    bd->board = b;
    bd->move = m;
    return bd;
}

int main() {
  bitvector b0 = bitvector_new();
  bitvector b1 = bitvector_flip(b0, 2);
  bitvector b2 = bitvector_flip(b0, 0);

  board_data* bd0 = make_board_data(b0, 0);
  board_data* bd1 = make_board_data(b1, 1);
  board_data* bd2 = make_board_data(b2, 2);

  hdict_t dict = bdict_new(5); 

  bdict_insert(dict, bd0);
  bdict_insert(dict, bd1);
  bdict_insert(dict, bd2);

  board_data* lookup0 = bdict_lookup(dict, b0);
  board_data* lookup1 = bdict_lookup(dict, b1);
  board_data* lookup2 = bdict_lookup(dict, b2);

  printf("bd0=%p\n", (void*)bd0);
  printf("lookup0=%p\n", (void*)lookup0);
  printf("b0 value=%lu\n", (unsigned long)b0);

  printf("bd0=%p\n", (void*)bd0);
  printf("lookup0=%p\n", (void*)lookup0);
  printf("b0 value=%lu\n", (unsigned long)b0);

  assert(lookup0 != NULL && lookup0->move == 0);
  assert(lookup1 != NULL && lookup1->move == 1);
  assert(lookup2 != NULL && lookup2->move == 2);

  bitvector b3 = bitvector_flip(b0, 5);
 assert(bdict_lookup(dict, b3) == NULL);

  b0 = bitvector_flip(b0, 1);
  assert(bdict_lookup(dict, b0) == NULL);

  hdict_free(dict);
  printf("All tests passed!\n");
  return 0;
}