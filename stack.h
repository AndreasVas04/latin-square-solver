#ifndef STACK_H
#define STACK_H

#include <stdbool.h>
#include "def.h"

/*
 * STACK - a simple linked-list stack used by the backtracking solver.
 *
 * Every time the solver places a speculative value in an empty cell it
 * pushes a NODE onto this stack.  If a contradiction is reached the
 * solver pops the stack, restores the saved board state, and tries the
 * next candidate for that cell.
 */
typedef struct {
    NODE *top;      /* pointer to the most recently pushed node */
    int   length;   /* number of nodes currently on the stack   */
} STACK;

/*
 * initStack  - allocate and initialise an empty stack.
 * Returns a pointer to the new STACK, or NULL on allocation failure.
 */
STACK *initStack(void);

/*
 * push  - copy the current board snapshot and cell coordinates onto the stack.
 *
 * Parameters:
 *   square - the board to snapshot (size x size 2-D short array)
 *   size   - dimension of the square (needed to copy every cell)
 *   row    - row of the cell where the guess was placed
 *   col    - column of the cell where the guess was placed
 *   s      - the stack to push onto
 *
 * Returns EXIT_SUCCESS on success, EXIT_FAILURE on any error.
 */
int push(short **square, int size, int row, int col, STACK *s);

/*
 * pop  - remove the top node, copy its data into retval, and free the node.
 *
 * Parameters:
 *   s      - the stack to pop from
 *   retval - caller-allocated NODE that receives the popped data
 *
 * Returns EXIT_SUCCESS on success, EXIT_FAILURE if the stack is empty
 * or either pointer is NULL.
 *
 * Note: retval->square is a freshly allocated board snapshot owned by
 * the caller after this call; the caller must free it when done.
 */
int pop(STACK *s, NODE *retval);

/*
 * isEmptyStack  - return true if the stack has no elements.
 */
bool isEmptyStack(STACK *stack);

/*
 * freeStack  - release every node and the stack struct itself.
 *
 * Board snapshots stored inside nodes are freed here as well.
 * Pass the board size so each snapshot row can be freed correctly.
 */
void freeStack(STACK *stack, int size);

#endif /* STACK_H */
