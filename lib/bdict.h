/**************************************************************************/
/*              COPYRIGHT Carnegie Mellon University 2026                 */
/* Do not post this file or any derivative on a public site or repository */
/* SOLO assignment: you may not work with other students or use AI tools  */
/**************************************************************************/
/* Author:
*/
/*
 * Hash tables wrapper
 *
 * 15-122 Principles of Imperative Computation */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>

#include "bitvector.h"
#include "hdict.h"

#ifndef BDICT_H
#define BDICT_H

struct board_data_header {
  bitvector board;   // key
  index_t move;
};
typedef struct board_data_header board_data;

/* IMPORTANT: You must respect the hash set interface in hdict.h when
 * writing your implementation of these functions! */

/* Initializes a new hash table with the given capacity */
hdict_t bdict_new(size_t capacity)
  /*@requires capacity > 0; @*/
  /*@ensures \result != NULL; @*/ ;

/* bdict_lookup(H,B) returns
 * NULL if no struct containing the board B exists in H
 * A struct containing the board B if one exists in H.
 */
board_data *bdict_lookup(hdict_t H, bitvector B)
  /*@requires H != NULL; @*/ ;

/* bdict_insert(H,e) has no return value, because it should have as
 * a precondition that no struct currently in the hashtable contains
 * the same board as DAT->board.
 */
void bdict_insert(hdict_t H, board_data *DAT)
  /*@requires H != NULL; @*/ ;

#endif  // BDICT_H
