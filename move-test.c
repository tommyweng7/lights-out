/**************************************************************************/
/*              COPYRIGHT Carnegie Mellon University 2026                 */
/* Do not post this file or any derivative on a public site or repository */
/* SOLO assignment: you may not work with other students or use AI tools  */
/**************************************************************************/
/* Author:
*/
#include <stdlib.h>
#include <stdio.h>
#include "lib/boards.h"




int main(int argc, char **argv) {
  // argc and argv is how C handles command-line arguments
  // You don't need to do anything about them
  if (argc != 2) {
    fprintf(stderr, "%s <filename>\n", argv[0]);
    return 1;
  }

  char *filename = argv[1];       // filename passed as argument
  board_t B;                      // the board you'll be using
  (void)filename;  // Silences compiler errors
  (void)B;         // Silences compiler errors

  // Use read_board from lib/boards.h to load the board in B

  // Test the functions make-move and solved you wrote in lightsout.c



  printf("All tests passed!\n");
  return 0;
}
