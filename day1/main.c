// Library Imports
#include <stdlib.h>
#include <stdio.h>

// Local Imports
#include "./advent1.h"

int main(void) {
    // downloads and formats input from advent of code
    PuzzleInput* input = create_input_array();

    // DEBUG: Error state when processing puzzle input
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
