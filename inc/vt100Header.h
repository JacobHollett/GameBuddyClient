/*
    Header file with includes for VT100 terminal emulation
    functionality and standard includes
    Jacob Hollett 2026
*/

#pragma once

#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include <conio.h>
#include <string.h>
#include <io.h>

// Some useful definitions

#define NUL "\0"
#define ESC "\x1b"      // escape
#define CSI "\x1b["     // control sequence introducer
#define OSC "\x1b]"     // Operating system command 

#define TRUE    1
#define FALSE   0

// Some common VT-100 commands

#define CUP(c,r)    printf(CSI "%d;%dH", (r), (c));     // Move cursor position to col, row
#define CUU(r)      printf(CSI "%dA", (r));             // Move cursor up
#define CUD(r)      printf(CSI "%dB", (r));             // Move cursor down
#define CUF(r)      printf(CSI "%dC", (r));             // Move cursor Forward
#define CUB(r)      printf(CSI "%dD", (r));             // Move cursor backward

#define SETCOLOR(r) printf(CSI "%dm", (r));             // Set text color
#define EL(r)		printf(CSI "%d;1H" CSI "K", (r));   // Erase in Line
#define CLRSCR		printf(CSI "2J");                   // Clear the screen
#define CLRLN       printf(CSI "K");                    // Clear the current line
#define HIDE        printf(CSI "?25l");                 // Hide the cursor
#define SHOW        printf(CSI "?25h");

#define DEC         printf(ESC "(0");                   // Enter line drawing mode
#define ASCII       printf(ESC "(B");                   // ASCII mode

// Terminal Color Codes

enum VT100_COLOURS {
    FGRED = 31,
    FGWHITE = 32,
    FGBLUE = 34,
    BGRED = 41,
    BGGREEN = 42, 
    BGYELLOW = 43,
    BGBLUE = 44,
    BGCYAN = 46,
    BGBLACK = 49
};

typedef struct {
    int width;
    int height;
} screenSize;

typedef struct {
    int fw_major;
    int fw_minor;
    int sn;
    int sw_major;
    int sw_minor;
} version_info;

/*
    Terminate with an error message
    @param msg message text
*/
void terminate(char* msg);

/* 
    Fetch the current screen size
    @param scrout screen HANDLE
    @param screenSize pointer to screenSize object
*/
void fetch_screen_size(HANDLE scrout, screenSize* screenSize);


void vt100_init(HANDLE scrout, long unsigned* outmode);