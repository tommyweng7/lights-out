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
#include "lib/contracts.h"
#include "lib/bitvector.h"

// You are welcome to define helper functions for your tests

//helper: check single bit

void expect_bit(bitvector b, index_t i, bool expected){
  assert(i < BITVECTOR_LIMIT);
  assert(bitvector_get(b, i) == expected);
  
}
int main() {
  // Create a few bitvectors
  bitvector b0 = bitvector_new();                // fully false
  bitvector b1 = bitvector_flip(b0, 2);         // flip bit 2
  bitvector b2 = bitvector_flip(b1, 2);         // flip bit 2 again
  bitvector b3 = bitvector_new();
  b3 = bitvector_flip(b3, 0);                   // flip first bit
  b3 = bitvector_flip(b3, BITVECTOR_LIMIT - 1); // flip last bit
  bitvector b4 = bitvector_copy(b3);            // copy b3
  bitvector b5 = bitvector_flip(b4, 0);         // flip first bit on copy

  // Using them, test the functions you wrote in file bitvector.c

  // initializes all bits to false
  for (index_t i = 0; i < BITVECTOR_LIMIT; i++){
    expect_bit(b0, i, false);
  }

  // test flip
  expect_bit(b1, 2, true);

  // original doesn't change
  expect_bit(b0, 2, false);

  // flipping twice restores original
  expect_bit(b2, 2, false);
  assert(bitvector_equal(b0, b2));

  // multiple flips
  expect_bit(b3, 0, true);
  expect_bit(b3, BITVECTOR_LIMIT - 1, true);

  for (index_t i = 1; i < BITVECTOR_LIMIT - 1; i++) {
    expect_bit(b3, i, false);
  }

  // copy works
  assert(bitvector_equal(b3, b4));

  // modifying copy keeps original the same
  expect_bit(b5, 0, false);
  expect_bit(b3, 0, true);

  // check equality
  assert(!bitvector_equal(b5, b3));

  // free all bitvectors
  bitvector_free(b0);
  bitvector_free(b1);
  bitvector_free(b2);
  bitvector_free(b3);
  bitvector_free(b4);
  bitvector_free(b5);

  printf("All tests passed!\n");
  return 0;
}