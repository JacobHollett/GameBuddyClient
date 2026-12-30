/*
    Header file with includes for graphic
    drawing
    Jacob Hollett 2026
*/

#pragma once

#include "vt100Header.h"

#define MOVETOROM           CUP(5, 24)
#define MOVETOSAV           CUP(32, 24)
#define MOVETOWRITE         CUP(62, 24)
#define MOVETOMSG           CUP(3, 29)
#define CLRMSG              printf("                                                                             ");
#define PRINT_MSG(msg)      MOVETOMSG CLRMSG MOVETOMSG printf("> "); printf(msg);
#define PRINTF_MSG(msg, s)  MOVETOMSG CLRMSG MOVETOMSG printf("> "); printf(msg, s);

/*
    Draw a G position specified by x,y
    @param x x position to draw
    @param y y position to draw
*/
void draw_G(int x, int y);
/*
    Draw a A position specified by x,y
    @param x x position to draw
    @param y y position to draw
*/
void draw_A(int x, int y);
/*
    Draw a M position specified by x,y
    @param x x position to draw
    @param y y position to draw
*/
void draw_M(int x, int y);
/*
    Draw a E position specified by x,y
    @param x x position to draw
    @param y y position to draw
*/
void draw_E(int x, int y);
/*
    Draw a B position specified by x,y
    @param x x position to draw
    @param y y position to draw
*/
void draw_B(int x, int y);
/*
    Draw a U position specified by x,y
    @param x x position to draw
    @param y y position to draw
*/
void draw_U(int x, int y);
/*
    Draw a D position specified by x,y
    @param x x position to draw
    @param y y position to draw
*/
void draw_D(int x, int y);
/*
    Draw a Y position specified by x,y
    @param x x position to draw
    @param y y position to draw
*/
void draw_Y(int x, int y);
/*
    Draw the title at a position specified by x,y
    @param x x position to draw
    @param y y position to draw
*/
void draw_title_block(int x, int y);

/*
    Draw the ROM size array at a position specified by x,y
    @param x x position to draw
    @param y y position to draw
*/
void draw_ROM_array();

void draw_sav_array();

void draw_sav_prompt();

void draw_horiz_div(int start_x, int start_y, int len);

void draw_vert_div(int start_x, int start_y, int len);

void print_window_divs();

void draw_info(version_info *versionInfo);