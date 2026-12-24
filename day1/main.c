#include <stdlib.h>
#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include "../areba-utils/areba_utils.h"

int main(void) {
    // day1 puzle ID is 1.
    short puzzle_id = 1;
    FILE* input_file_ptr = download_input_file(puzzle_id);

    // cleanup any heap allocated memory.
    cleanup:
        if(input_file_ptr != NULL){
           int err_capture = fclose(input_file_ptr);
           if (err_capture != no_error) {
                puts("WARNING: FAILED TO CLOSE INPUT FILE.");
                return EXIT_FAILURE;
           }
        }

    return EXIT_SUCCESS;
};
