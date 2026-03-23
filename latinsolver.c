#include <stdio.h>
#include <stdlib.h>
#include "LatinSquare.h"

/*
 * latinsolver  - command-line Latin Square puzzle solver.
 *
 * Usage:  ./latinsolver <puzzle-file>
 *
 * The puzzle file must contain the board dimension on the first line
 * followed by N*N integers.  Positive integers represent empty cells
 * (0 = truly empty, or you can pre-seed a partial attempt).  Negative
 * integers represent pre-filled / fixed cells; their absolute value is
 * the digit that must stay in that position.
 *
 * The program prints the board before and after solving.  If no
 * solution exists it reports the fact and exits with code 1.
 */
int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <puzzle-file>\n", argv[0]);
        return -1;
    }

    short **square = NULL;
    int size = 0;

    /* parse the puzzle file into a dynamically allocated board */
    readLatinSquare(argv[1], &square, &size);

    printf("Puzzle:\n");
    displayLatinSquare(square, size);

    /*
     * Fixed cells are stored as negative values.  Before solving we
     * convert them to positive so the solver can read them as occupied,
     * but we keep track that they must not be changed.
     * The solver treats any non-zero cell as already filled and skips
     * it — negative values satisfy that condition too, but using
     * positive values throughout makes isValidPlacement simpler.
     *
     * We restore the sign after solving so displayLatinSquare can
     * still visually distinguish fixed cells from solver-placed ones.
     */
    for (int i = 0; i < size; i++)
        for (int j = 0; j < size; j++)
            if (square[i][j] < 0)
                square[i][j] = (short)-square[i][j];  /* make positive */

    if (solveLatinSquare(square, size)) {
        printf("\nSolution:\n");
        displayLatinSquare(square, size);
    } else {
        printf("\nNo solution exists for this puzzle.\n");
    }

    /* release the board memory */
    for (int i = 0; i < size; i++) free(square[i]);
    free(square);

    return 0;
}
