#include "stack.h"
#include <stdlib.h>
#include <stdio.h>

/* ------------------------------------------------------------------ */
/* Internal helper: deep-copy a size x size short** board.            */
/* Returns a freshly allocated copy, or NULL on failure.              */
/* ------------------------------------------------------------------ */
static short **copyBoard(short **square, int size) {
    short **copy = (short **)malloc(size * sizeof(short *));
    if (copy == NULL) return NULL;

    for (int i = 0; i < size; i++) {
        copy[i] = (short *)malloc(size * sizeof(short));
        if (copy[i] == NULL) {
            /* free whatever was allocated so far before returning */
            for (int k = 0; k < i; k++) free(copy[k]);
            free(copy);
            return NULL;
        }
        for (int j = 0; j < size; j++) {
            copy[i][j] = square[i][j];
        }
    }
    return copy;
}

/* ------------------------------------------------------------------ */

STACK *initStack(void) {
    STACK *stack = (STACK *)malloc(sizeof(STACK));
    if (stack == NULL) {
        printf("Error: stack allocation failed.\n");
        return NULL;
    }
    stack->top    = NULL;
    stack->length = 0;
    return stack;
}

int push(short **square, int size, int row, int col, STACK *s) {
    if (s == NULL) return EXIT_FAILURE;

    NODE *p = (NODE *)malloc(sizeof(NODE));
    if (p == NULL) return EXIT_FAILURE;

    /* store a deep copy of the board so later mutations don't affect it */
    p->square = copyBoard(square, size);
    if (p->square == NULL) {
        free(p);
        return EXIT_FAILURE;
    }

    p->row    = row;
    p->col    = col;
    p->next   = s->top;
    s->top    = p;
    (s->length)++;
    return EXIT_SUCCESS;
}

int pop(STACK *s, NODE *retval) {
    if (s == NULL || s->length == 0) return EXIT_FAILURE;
    if (retval == NULL)              return EXIT_FAILURE;

    /* transfer ownership of the board snapshot to the caller */
    retval->square = s->top->square;
    retval->row    = s->top->row;
    retval->col    = s->top->col;

    NODE *old = s->top;
    s->top = old->next;
    (s->length)--;
    free(old);   /* free the node struct only; snapshot now owned by caller */
    return EXIT_SUCCESS;
}

bool isEmptyStack(STACK *stack) {
    return stack == NULL || stack->top == NULL;
}

void freeStack(STACK *stack, int size) {
    if (stack == NULL) return;

    NODE *current = stack->top;
    while (current != NULL) {
        NODE *next = current->next;
        /* free the deep-copied board snapshot stored in each node */
        if (current->square != NULL) {
            for (int i = 0; i < size; i++) free(current->square[i]);
            free(current->square);
        }
        free(current);
        current = next;
    }
    free(stack);
}
