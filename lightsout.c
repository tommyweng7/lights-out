#include <stdbool.h>
#include <stdlib.h>
#include "lib/boards.h"
#include "lib/solution.h"
#include "lib/bdict.h"
#include "lib/queue.h"

//returns flat 1D index for given row/col pos
static inline index_t idx(board_t B, index_t row, index_t col) {
    return row * B.width + col;
}


//gives a copy of board B with bit i flipped
static inline board_t toggle_square(board_t B, index_t i) {
    B.data = bitvector_flip(B.data, i);
    return B;
}

//applies moe at (row, col) and toggles that square with neighbors in board bounds
board_t make_move(board_t B, index_t row, index_t col) {
    B = toggle_square(B, idx(B, row, col));
    if (row > 0)            B = toggle_square(B, idx(B, row - 1, col));
    if (row < B.height - 1) B = toggle_square(B, idx(B, row + 1, col));
    if (col > 0)            B = toggle_square(B, idx(B, row, col - 1));
    if (col < B.width - 1)  B = toggle_square(B, idx(B, row, col + 1));
    return B;
}

//returns true if all squares are off (0)
bool solved(board_t B) {
    index_t n = B.width * B.height;
    for (index_t i = 0; i < n; i++) {
        if (bitvector_get(B.data, i)) return false;
    }
    return true;
}


//BFS tree node
struct node {
    bitvector board;
    index_t move;
    struct node *parent;
};

//goes down parent chain of solved node back to root, collect moves in reverse
//then enqueues in forward order
solution build_solution(board_t start, board_t target, void *aux) {
    (void)start;
    (void)target;
    struct node *solved_node = (struct node *)aux;
    
    int count = 0;
    struct node *cur = solved_node;
    while (cur->parent != NULL) {
        count++;
        cur = cur->parent;
    }
    
    //get moves in reverse order into a temp array
    index_t *moves = malloc(count * sizeof(index_t));
    cur = solved_node;
    for (int i = count - 1; i >= 0; i--) {
        moves[i] = cur->move;
        cur = cur->parent;
    }
    
    //enqueue moves in forward order into solution
    solution S = new_solution();
    for (int i = 0; i < count; i++) {
        index_t *m = malloc(sizeof(index_t));
        *m = moves[i];
        enq(S, m);
    }
    free(moves);
    return S;
}


//solves board with BFS over all reachable states, returns a solution if one
//exitsts.  else: NULL.  
solution solve(board_t B) {
    if (solved(B)) return new_solution();

    hdict_t H = bdict_new(1024);
    queue_t Q = queue_new();

    queue_t node_queue = queue_new();

    struct node *start_node = malloc(sizeof(struct node));
    start_node->board = B.data;
    start_node->move = 0;
    start_node->parent = NULL;

    board_data *start_data = malloc(sizeof(board_data));
    start_data->board = B.data;
    start_data->move = 0;
    bdict_insert(H, start_data);

    enq(node_queue, start_node);

    while (!queue_empty(node_queue)) {
        struct node *cur_node = (struct node *)deq(node_queue);

        board_t cur_board = B;
        cur_board.data = cur_node->board;


        //try all poss movies
        for (index_t row = 0; row < B.height; row++) {
            for (index_t col = 0; col < B.width; col++) {
                board_t next = make_move(cur_board, row, col);

                //if solved build and return
                if (solved(next)) {
                    struct node *win_node = malloc(sizeof(struct node));
                    win_node->board = next.data;
                    win_node->move = idx(B, row, col);
                    win_node->parent = cur_node;

                    solution S = build_solution(B, next, win_node);

                    queue_free(node_queue, free);
                    queue_free(Q, free);
                    free(win_node);
                    return S;
                }
                //if this state is unvisited, add to to-dos
                if (bdict_lookup(H, next.data) == NULL) {
                    board_data *d = malloc(sizeof(board_data));
                    d->board = next.data;
                    d->move = idx(B, row, col);
                    bdict_insert(H, d);

                    struct node *N = malloc(sizeof(struct node));
                    N->board = next.data;
                    N->move = idx(B, row, col);
                    N->parent = cur_node;
                    enq(node_queue, N);
                }
            }
        }
    }
    
    queue_free(node_queue, free);
    queue_free(Q, free);
    return NULL;
}