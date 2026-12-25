#include <stdlib.h>
#include <stdio.h>
#include "./advent1.h"

int main(void) {
    // downloads and formats input from advent of code
    PuzzleInput* input = create_input_array();

    if (input == NULL){
        puts("Puzzle Input ptr was null.");
        exit(EXIT_FAILURE);
    }

    // using long since multiplying two large integers can exceed integer size
    long result = solution(input);
    // display program result to myself
    printf("PROGRAM RESULT: %ld\n", result);
    // success!
    return EXIT_SUCCESS;
};
