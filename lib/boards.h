/**************************************************************************/
/*              COPYRIGHT Carnegie Mellon University 2026                 */
/* Do not post this file or any derivative on a public site or repository */
/* SOLO assignment: you may not work with other students or use AI tools  */
/**************************************************************************/
/* Author:
*/
/*
 * Board utilities
 *
 * 15-122 Principles of Imperative Computation  */

#include <stdbool.h>
#include <stdint.h>
#include "bitvector.h"

#ifndef BOARDS_H
#define BOARDS_H

/* lightsout board representation */
struct board_header {
  bitvector data;
  index_t height;
  index_t width;
};
typedef struct board_header board_t;


/* Check whether a width and height ar valid boards,
 * representable as bit vectors */
bool is_valid_boardsize(index_t width, index_t height);

/* Check whether row and column are valid boards for the given width
 * and height */
bool is_valid_pos(index_t row, index_t col, index_t width, index_t height)
  /*@requires is_valid_boardsize(width, height); @*/ ;

/* Get the index for a position (standard row-major ordering used in
 * the image and lightsout assignments) */
index_t get_index(index_t row, index_t col, index_t width, index_t height)
  /*@requires is_valid_boardsize(width, height); @*/
  /*@requires is_valid_pos(row, col, width, height); @*/ ;

/* Tries to read a lightboard from the file 'path'
 * Failure: returns false
 * Success: writes the board in 'B_out'
 *
 * Requires: All non-NULL pointers, path must be a string
 * Ensures: !\result || is_valid_boardsize(B_out->width, B_out->height) */
bool read_board(char *path, board_t *B_out)
  /*@requires path != NULL && B_out != NULL; @*/
  /*@ensures !\result || is_valid_boardsize(B_out->width, B_out->height); @*/ ;

/* Prints a representation of the board to standard error */
void print_board(board_t B)
  /*@requires is_valid_boardsize(B.width, B.height); @*/ ;

/* Returns a deep copy of B */
board_t copy_board(board_t B);

/* Returns the board obtained by making the move (row,col) on board B */
board_t make_move(board_t B, index_t row, index_t col);

/* Returns whether B is the solved board */
bool solved(board_t B);

/* frees B */
void free_board(board_t B);

#endif  // BOARDS_H
