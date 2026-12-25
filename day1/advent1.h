#ifndef AREBA_ADVENT_DAY1_H
#define AREBA_ADVENT_DAY1_H
// struct of input data
typedef struct {
    // data array value pointer;
    int* data;
    // number of elements in data array;
    int size;
} PuzzleInput;

// Convert day1 input file to an int array, returns pointer;
PuzzleInput* create_input_array();
// Calculates the multiple of top three numbers, returns solution as value;
long solution(PuzzleInput* in);
#endif