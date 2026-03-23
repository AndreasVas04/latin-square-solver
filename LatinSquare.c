#include <stdio.h>
#include <stdlib.h>
#include "LatinSquare.h"
#include "stack.h"

/* ------------------------------------------------------------------ */
/* readLatinSquare                                                      */
/* ------------------------------------------------------------------ */

void readLatinSquare(const char *filename, short ***square, int *size) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: cannot open file \"%s\".\n", filename);
        exit(-1);
    }

    /* read and validate the board dimension */
    if (fscanf(fp, "%d", size) != 1 || *size < 1 || *size > N) {
        printf("Error: invalid board size (must be 1-%d).\n", N);
        fclose(fp);
        exit(-1);
    }

    /* allocate the 2-D board */
    *square = (short **)malloc(*size * sizeof(short *));
    if (*square == NULL) {
        printf("Error: memory allocation failed.\n");
        fclose(fp);
        exit(-1);
    }
    for (int i = 0; i < *size; i++) {
        (*square)[i] = (short *)malloc(*size * sizeof(short));
        if ((*square)[i] == NULL) {
            printf("Error: memory allocation failed for row %d.\n", i);
            /* free previously allocated rows before exiting */
            for (int k = 0; k < i; k++) free((*square)[k]);
            free(*square);
            fclose(fp);
            exit(-1);
        }
    }

    /* read cell values; 0 means empty, negative means fixed/pre-filled */
    for (int i = 0; i < *size; i++) {
        for (int j = 0; j < *size; j++) {
            if (fscanf(fp, "%hd", &(*square)[i][j]) != 1) {
                printf("Error: file contains fewer values than expected.\n");
                fclose(fp);
                exit(-1);
            }
            if (abs((*square)[i][j]) > *size) {
                printf("Error: value %d at (%d,%d) is out of range [1-%d].\n",
                       (*square)[i][j], i, j, *size);
                fclose(fp);
                exit(-1);
            }
        }
    }

    /* reject files with trailing data */
    short extra;
    if (fscanf(fp, "%hd", &extra) == 1) {
        printf("Error: file contains more values than expected.\n");
        fclose(fp);
        exit(-1);
    }

    fclose(fp);
}

/* ------------------------------------------------------------------ */
/* displayLatinSquare                                                   */
/* ------------------------------------------------------------------ */

void displayLatinSquare(short **square, int size) {
    /* top border */
    for (int j = 0; j < size; j++) printf("+-----");
    printf("+\n");

    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (square[i][j] < 0)
                printf("| (%1d) ", (int)-square[i][j]);  /* fixed cell */
            else
                printf("|  %1d  ", (int) square[i][j]);  /* empty / solved */
        }
        printf("|\n");

        /* row separator */
        for (int j = 0; j < size; j++) printf("+-----");
        printf("+\n");
    }
}

/* ------------------------------------------------------------------ */
/* isValidPlacement                                                     */
/* ------------------------------------------------------------------ */

int isValidPlacement(short **square, int size, int row, int col, short value) {
    for (int k = 0; k < size; k++) {
        /* check the entire row, skipping the target cell itself */
        if (k != col && abs(square[row][k]) == value) return 0;
        /* check the entire column, skipping the target cell itself */
        if (k != row && abs(square[k][col]) == value) return 0;
    }
    return 1;
}

/* ------------------------------------------------------------------ */
/* findNextEmpty                                                        */
/* ------------------------------------------------------------------ */

int findNextEmpty(short **square, int size, int *row, int *col) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (square[i][j] == 0) {   /* 0 marks an unsolved cell */
                *row = i;
                *col = j;
                return 1;
            }
        }
    }
    return 0;   /* no empty cell found — board is complete */
}

/* ------------------------------------------------------------------ */
/* solveLatinSquare                                                     */
/*                                                                      */
/* Strategy (iterative backtracking):                                   */
/*   1. Find the next empty cell.                                       */
/*   2. Try candidates 1..size in order.                                */
/*   3. If a candidate is valid, push the current board onto the stack  */
/*      and place the candidate.                                         */
/*   4. If no candidate works, pop the stack to restore the previous    */
/*      board state and advance the candidate for that cell by 1.       */
/* ------------------------------------------------------------------ */

int solveLatinSquare(short **square, int size) {
    /*
     * Each stack frame records the full board state AND the value that
     * was placed at (row, col) when that frame was pushed.  On backtrack
     * we restore the board from the frame and resume trying values
     * starting at (frame.value + 1).
     *
     * We store the tried value inside square[row][col] of the SNAPSHOT
     * so we can read it back after popping.  The live board always shows
     * either 0 (empty) or the currently committed value.
     */
    STACK *stack = initStack();
    if (stack == NULL) return 0;

    int row, col;

    while (1) {
        /* ---- forward phase: find the next empty cell ---- */
        if (!findNextEmpty(square, size, &row, &col)) {
            freeStack(stack, size);
            return 1;   /* no empty cells — solution complete */
        }

        /* try every candidate for this cell from 1 upward */
        int placed = 0;
        for (short v = 1; v <= (short)size; v++) {
            if (isValidPlacement(square, size, row, col, v)) {
                if (push(square, size, row, col, stack) != EXIT_SUCCESS) {
                    freeStack(stack, size);
                    return 0;
                }
                square[row][col] = v;
                placed = 1;
                break;
            }
        }

        if (placed) continue;   /* move forward to the next empty cell */

        /* ---- backtrack phase ---- */
        while (!placed) {
            if (isEmptyStack(stack)) {
                freeStack(stack, size);
                return 0;   /* no solution exists */
            }

            NODE saved;
            pop(stack, &saved);

            /*
             * saved.square is the board state BEFORE the guess was made.
             * The value that was guessed is stored in the live board at
             * (saved.row, saved.col) — read it before restoring.
             */
            short last = square[saved.row][saved.col];

            /* restore board */
            for (int i = 0; i < size; i++) {
                for (int j = 0; j < size; j++)
                    square[i][j] = saved.square[i][j];
                free(saved.square[i]);
            }
            free(saved.square);

            /* try the next candidates for the cell we just un-did */
            for (short v = (short)(last + 1); v <= (short)size; v++) {
                if (isValidPlacement(square, size, saved.row, saved.col, v)) {
                    if (push(square, size, saved.row, saved.col, stack) != EXIT_SUCCESS) {
                        freeStack(stack, size);
                        return 0;
                    }
                    square[saved.row][saved.col] = v;
                    placed = 1;
                    break;
                }
            }
            /* if still !placed, the inner while loop pops another level */
        }
    }
}
