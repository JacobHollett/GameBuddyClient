/*
    Functions to setup and manage the GameBudyy app terminal
    Jacob Hollett 2026
*/

#include "vt100Header.h"


void terminate(char* msg) {
    /* Fatal error detected - terminate */
    printf("Error: %s\n", msg);
    (void) getchar();
    exit(1);
}


void fetch_screen_size(HANDLE scrout, screenSize* screenSize){

    CONSOLE_SCREEN_BUFFER_INFO ScreenBufferInfo;

    GetConsoleScreenBufferInfo(scrout, &ScreenBufferInfo);
    screenSize->width = ScreenBufferInfo.srWindow.Right - ScreenBufferInfo.srWindow.Left + 1;
    screenSize->height = ScreenBufferInfo.srWindow.Bottom - ScreenBufferInfo.srWindow.Top + 1;
}


void vt100_init(HANDLE scrout, long unsigned* outmode){
    /* VT100 specific boilerplate: */
    if ((scrout = GetStdHandle(STD_OUTPUT_HANDLE)) == INVALID_HANDLE_VALUE)
	    terminate("Can't open output");

    if (!GetConsoleMode(scrout, outmode))
	    terminate("Can't get old console mode!");

    *outmode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    if (!SetConsoleMode(scrout, *outmode))
	    terminate("Can't set console mode!");
}