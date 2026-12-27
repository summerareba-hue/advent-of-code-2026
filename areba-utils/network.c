// Library Imports
#include <stdlib.h>
#include <errno.h>
#include <stdio.h>
#include <string.h>

// Local Imports
#include "./network.h"

FILE* download_input_file(unsigned short puzzle_id) {
    // input validaton;
    if (puzzle_id < 1 | puzzle_id > 12) {
        puts("ERROR: Puzzle ID %d is invalid. Expected ID from 1 to 12.");
        exit(EXIT_FAILURE);
    }

    // Parameters for pre-existing input file download.
    int file_not_found = ENOENT;

    const char* in_filename = "build/day1.input";
    const char* mode = "r";

    // error value
    int err_capture = 0;

    // filestream pointer
    FILE* file_ptr = NULL;

    // Inform user that we're searching for this file.
    printf("Searching current directory for file: '%s'\n", in_filename);

    // open expected input file location and capture any error state.
    file_ptr = fopen(in_filename, mode);
    err_capture = errno;

    // file was successfully found, goto validate_content.
    if (err_capture == no_error & file_ptr != NULL){
        goto validate_content;
    }

    // file error was not_found, goto download file
    if (err_capture == file_not_found) {
        goto download_input_file;
    }

    // Inform user of error state and go to cleanup;
    if (err_capture != no_error | file_ptr == NULL){
        char* err_message = strerror(err_capture);
        printf("An Error occurred while trying to open file: '%s'\nERROR: %s\n", in_filename, err_message);
        goto cleanup;
    }

    // Using wget syscommand to download from advent of code.
    download_input_file:
        // variables for downloading input file
        const char* cookies_var = "ADVENT_COOKIES";

        // Inform user we are starting a download from network operation.
        puts("File not found.");
        puts("Checking Advent of Code connection details...\n"); 
        
        // Read environment for location of site cookies
        const char* env_ptr = getenv(cookies_var);
        if(env_ptr == NULL){
            printf("Environment variable %s not found\n", cookies_var);
            goto cleanup;
        }

        // Format wget command (non-interactive downloader from GNU)
        const char* command_fmt = "wget --load-cookies %s %s --output-document %s";
        const char* cookies_file_path = env_ptr;
        const char* url = "https://adventofcode.com/2026/day/1/input";
        const char* download_filename = in_filename;

        // Buffer for command string charachters, let's say up to 170 chars allowed
        char command_buf[170];
        // Sprintf writes to this var, total length of strings, regardless of buffer size.
        int data_len = snprintf(command_buf, sizeof(command_buf), command_fmt, cookies_file_path, url, download_filename);
        
        // check that data was not truncated
        if (strlen(command_buf) < data_len) {
            printf("Program Error: Command Buffer has truncated data.\n%s\n", command_buf);
            goto cleanup;
        }

        printf("Downloading from url: %s\n", url);
        if (!system(NULL)) {
            printf("Fatal Error: Command processor not found!\n");
            goto cleanup;
        }

        // SYSCall GNU Wget for downloading 
        system("echo \"Using system installed GNU wget tools\"");
        system(command_buf);

        // Confirm download was successful, open file_ptr to downloaded input file
        file_ptr = fopen(in_filename, mode);
        err_capture = errno;
        if (file_ptr == NULL){
            char* err_message = strerror(err_capture);
            printf("An Error occurred while trying to open downloaded file: '%s'\nERROR: %s\n", in_filename, err_message);
            goto cleanup;
        }

        puts("Download confirmed.");

    // Validate the contents of input file local copy.
    validate_content:
        puts("File found. \n Checking contents...");
        // Confirm file content is non-empty;
        fseek(file_ptr, 0, SEEK_END);
        int position = ftell(file_ptr);

        // If SEEK_END ends at position 0, then file is empty
        if(position == 0){
            // DEBUG: non-fatal, but log empty file.
            printf("\tWARNING: Input File %s contents are empty.", in_filename);
        }

        // Inform user that file is ready.
        puts("Input File is ready to be used.");
        return file_ptr;

    // cleanup any heap allocated memory.
    cleanup:
        // heap-allocated pointers
        // close open files
        if(file_ptr != NULL){
            fclose(file_ptr);
        }
    
    return NULL;
};