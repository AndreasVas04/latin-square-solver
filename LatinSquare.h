#ifndef LATIN_SQUARE_H
#define LATIN_SQUARE_H

#define N 9   /* maximum supported board dimension */

/*
 * readLatinSquare  - parse a Latin-square puzzle from a text file.
 *
 * File format (first line is the dimension, then N*N space-separated
 * integers):
 *
 *   4
 *   -1  2  3  4
 *    2 -1  4  3
 *    3  4 -1  2
 *    4  3  2 -1
 *
 * Positive values are empty cells; negative values are pre-filled
 * (fixed) cells whose absolute value is the given digit.  The board
 * dimension must be between 1 and N (inclusive).
 *
 * Parameters:
 *   filename - path to the puzzle file
 *   square   - output: pointer to the freshly allocated board
 *   size     - output: board dimension read from the file
 *
 * The function calls exit(-1) on any I/O or validation error.
 */
void readLatinSquare(const char *filename, short ***square, int *size);

/*
 * displayLatinSquare  - print the board to stdout in a grid layout.
 *
 * Fixed (pre-filled) cells are shown as "(d)", where d is the digit.
 * Empty or solver-placed cells are shown as " d ".
 */
void displayLatinSquare(short **square, int size);

/*
 * isValidPlacement  - return 1 if placing `value` at (row, col) does
 * not violate the Latin-square constraint (no duplicate in the same
 * row or column), 0 otherwise.
 *
 * The board is read as-is; the cell at (row, col) is ignored so it
 * can be checked before the value is actually written.
 */
int isValidPlacement(short **square, int size, int row, int col, short value);

/*
 * solveLatinSquare  - solve the puzzle in-place using iterative
 * backtracking via an explicit stack (no recursion).
 *
 * Returns 1 if a solution was found (board is updated), 0 if the
 * puzzle has no solution.
 */
int solveLatinSquare(short **square, int size);

/*
 * findNextEmpty  - scan the board in row-major order and set *row / *col
 * to the first cell whose value is 0 (unknown).
 *
 * Returns 1 if an empty cell was found, 0 if the board is complete.
 */
int findNextEmpty(short **square, int size, int *row, int *col);

#endif /* LATIN_SQUARE_H */
