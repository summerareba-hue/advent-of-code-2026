#include <stdlib.h>
#include <stdio.h>
#include "./advent1.h"

int main(void) {
    // downloads and formats input from advent of code
    int* input = create_input_array();
    // using long since multiplying two large integers can exceed integer size
    long result = solution(input);
    // display program result to myself
    printf("PROGRAM RESULT: %ld", result);
    // success!
    return EXIT_SUCCESS;
};
