// Library Imports
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

// Local Imports
#include "../areba-utils/network.h"
#include "../areba-utils/heap.h"
#include "./advent1.h"

long solution(PuzzleInput* in) {
    int arr[] = {16, 14, 10, 8, 7, 9, 3, 2, 4, 1,
        -1,-1,-1,
        2, 4, 1,-1,-1,-1,2, 4, 2, 4, 1,-1,-1,-1,2, 4};
    int arr_len = sizeof(arr)/sizeof(int);

    // Build heap struct
    Heap* heap_ptr = calloc(1, sizeof(Heap));
    heap_ptr->data_ptr = arr;
    heap_ptr->count = arr_len;

    print_heap(heap_ptr);

    // If nothing else, return 0;
    return 0;
}

PuzzleInput* create_input_array() {
        // day1 puzle ID is 1.
    const short puzzle_id = 1;
    FILE* input_file_ptr = download_input_file(puzzle_id);
    
    // Calculated expected decimal digit / char count of largest possible integer;
    int max_digits = snprintf(NULL, 0, "%d", INT_MAX);
    // size for maximal chars in an integer, plus 1 for \n null terminator
    int buff_size = max_digits + 1;
    char read_buf[buff_size];

    // For readability, sharing the pointer value
    FILE* fstream = input_file_ptr;

    // Reset fileptr to beginning;
    rewind(fstream);

    // Calculate number of lines i.e. size of input value array;
    int arr_size = 0;
    while(feof(fstream) == 0 & fgets(read_buf, sizeof(read_buf), fstream) != NULL) {
        if(ferror(fstream) | read_buf == NULL){
            puts("ERROR: Input File 'error' indicator set during read line by line.");
            goto cleanup;
        }
        // increment line count;
        arr_size++;
    }

    // Initialize input value array;
    int* input_values = calloc(arr_size, sizeof(*input_values));
    int indx = 0;

    // Reset fileptr to beginning again;
    rewind(fstream);

    // Begin line by line processing
    puts("Processing integers from input file into memory");
    do {

        // Get next read_buf from file stream
        fgets(read_buf, sizeof(read_buf), fstream);

        // Check for error indicator
        if(ferror(fstream) | read_buf == NULL){
            puts("ERROR: Input File 'error' indicator set during read line by line.");
            goto cleanup;
        }

        // Replace newline with null-terminator
        int end = strlen(read_buf)-1;
        if (read_buf[end] == '\n' | read_buf[end] == '\r'){
            read_buf[end] = '\0';
        }

        // Convert str to integer;
        int value = atoi(read_buf);
        input_values[indx] = value;
        indx++;

        // continue while line is available and fstream is not EOF
    } while (read_buf != NULL && feof(fstream) == 0);

    // Build return ptr
    puts("Finish processing file.");
    PuzzleInput* return_ptr = calloc(1, sizeof(PuzzleInput));
    // Set values for int arr data, and element count
    return_ptr->data = input_values;
    return_ptr->size = arr_size;

    // cleanup any heap allocated memory.
    cleanup:
        if(input_file_ptr != NULL){
           int err_capture = fclose(input_file_ptr);
           if (err_capture != no_error) {
                puts("WARNING: FAILED TO CLOSE INPUT FILE.");
                exit(EXIT_FAILURE);
           }
        }

    return return_ptr;
}