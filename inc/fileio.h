/*
    Header file for managing file 
    reading / transfer
    Jacob Hollett 2026
*/

#pragma once

#include "vt100Header.h"
#include "frontend.h"
#include "COMport.h"

#define FILENAMEBUFFLEN 20

typedef struct {
    char buffer[FILENAMEBUFFLEN+1];
    int index;
} filename_buffer;

int write_sav_file(filename_buffer *filenameBuffer, HANDLE hCOM);

int find_file_size(FILE *fp);