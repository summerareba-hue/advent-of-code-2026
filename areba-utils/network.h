#include <stdio.h>

#ifndef AREBLIB_NETWORK_H
#define AREBLIB_NETWORK_H

// Download input file for a given puzzle ID, returns file pointer.
FILE* download_input_file(unsigned short puzzle_id);
static const int no_error = 0;
#endif