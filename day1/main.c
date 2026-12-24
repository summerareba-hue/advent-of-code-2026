#include <stdlib.h>
#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

int main(void) {
    /**
     * Fetch url content from advent of code
     * 1. format system commands
     * 2. send request
     * 3. handle request failures
     * 4. validate response into a text string
     */
    
    // Parameters for pre-existing input file download.
    int file_not_found = ENOENT;
    int no_error = 0;

    const char* in_filename = "input_day_1.txt";
    const char* mode = "r";

    // error value
    int err_capture = 0;

    // filestream pointer
    FILE* streamptr = NULL;

    // Inform user that we're searching for this file.
    printf("Searching current directory for file: '%s'\n", in_filename);

    // open expected input file location and capture any error state.
    streamptr = fopen(in_filename, mode);
    err_capture = errno;

    // file was successfully found, goto validate_content.
    if (err_capture == no_error & streamptr != NULL){
        goto validate_content;
    }

    // file error was not_found, goto download file
    if (err_capture == file_not_found) {
        goto download_input_file;
    }

    // Inform user of error state and go to cleanup;
    if (err_capture != no_error | streamptr == NULL){
        char* err_message = strerror(err_capture);
        printf("An Error occurred while trying to open file: '%s'\n\tERROR: %s\n", in_filename, err_message);
        goto cleanup;
    }

    // Using wget syscommand to download from advent of code.
    download_input_file:
        const char* url = "https://adventofcode.com/2026/day/1/input";
        printf("File not found.\n\t Downloading advent of code day1 at %s\n", url);
        printf("\t Writing file '%s'.\n", in_filename);

    // Validate the contents of input file local copy.
    validate_content:
        puts("File exists\n\tContent validation executing...");

    // cleanup any heap allocated memory.
    cleanup:
        // heap-allocated pointers
        // close open files
        if(streamptr != NULL){
            fclose(streamptr);
        }
        
    return EXIT_SUCCESS;
}