/**************************************************************************/
/*              COPYRIGHT Carnegie Mellon University 2026                 */
/* Do not post this file or any derivative on a public site or repository */
/* SOLO assignment: you may not work with other students or use AI tools  */
/**************************************************************************/
/* Author:
*/
// A solution is represented as a queue

#ifndef SOLUTION_H
#define SOLUTION_H

#include "boards.h"
#include "queue.h"

typedef queue_t solution;

// Create a new empty solution
solution new_solution();

// Read off a solution from data structure aux
solution build_solution(board_t start, board_t target, void *aux);

// Verify that S is a valid solution starting from board B
bool verify_solution(solution S, board_t B);

// Print solution S for a width x height board
void print_solution(solution S, index_t width, index_t height);

// Replay solution S starting from board B
void play_solution(solution S, board_t B);

// Free solution S
void free_solution(solution S);

#endif // SOLUTION_H
