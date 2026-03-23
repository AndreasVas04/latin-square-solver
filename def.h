#ifndef DEF_H
#define DEF_H

/*
 * NODE - a single entry in the backtracking stack.
 *
 * Each node captures a snapshot of the board at the moment a guess
 * was made, together with the cell coordinates where that guess was
 * placed.  When the solver needs to undo a move it pops the node,
 * restores the board from the snapshot, and tries the next candidate
 * value for that cell.
 */
typedef struct node {
    short **square;     /* full copy of the board at the time of the guess */
    int    row;         /* row index of the guessed cell (0-based)          */
    int    col;         /* column index of the guessed cell (0-based)       */
    struct node *next;  /* pointer to the previous stack frame              */
} NODE;

#endif /* DEF_H */
