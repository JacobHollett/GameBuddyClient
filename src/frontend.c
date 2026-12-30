/*
    Frontend drawing functions for the GameBuddy app
    Jacob Hollett 2026
*/

#include "frontend.h"


void draw_G(int x, int y){
    DEC
    CUP(x, y)
    printf("lqqqqqqqqk");
    CUD(1);
    CUB(10);
    printf("x  lqqqqqj");
    CUD(1);
    CUB(10);
    printf("x  x lqqqk");
    CUD(1);
    CUB(10);
    printf("x  x mk  x");
    CUD(1);
    CUB(10);
    printf("x  mqqj  x");
    CUD(1);
    CUB(10);
    printf("mqqqqqqqqj");
    ASCII
}

void draw_A(int x, int y){
    DEC
    CUP(x, y)
    printf("lqqqqqqqqk");
    CUD(1);
    CUB(10);
    printf("x  lqqk  x");
    CUD(1);
    CUB(10);
    printf("x  mqqj  x");
    CUD(1);
    CUB(10);
    printf("x        x");
    CUD(1);
    CUB(10);
    printf("x  lqqk  x");
    CUD(1);
    CUB(10);
    printf("mqqj  mqqj");
    ASCII
}

void draw_M(int x, int y){
    DEC
    CUP(x, y)
    printf("lqqqqqqqqk");
    CUD(1);
    CUB(10);
    printf("x        x");
    CUD(1);
    CUB(10);
    printf("x lqklqk x");
    CUD(1);
    CUB(10);
    printf("x x xx x x");
    CUD(1);
    CUB(10);
    printf("x x xx x x");
    CUD(1);
    CUB(10);
    printf("mqj mj mqj");
    ASCII
}

void draw_E(int x, int y){
    DEC
    CUP(x, y)
    printf("lqqqqqqqqk");
    CUD(1);
    CUB(10);
    printf("x    lqqqj");
    CUD(1);
    CUB(10);
    printf("x    mqqqk");
    CUD(1);
    CUB(10);
    printf("x    lqqqj");
    CUD(1);
    CUB(10);
    printf("x    mqqqk");
    CUD(1);
    CUB(10);
    printf("mqqqqqqqqj");
    ASCII
}

void draw_B(int x, int y){
    DEC
    CUP(x, y)
    printf("lqqqqqqqqk");
    CUD(1);
    CUB(10);
    printf("x  lqqk  x");
    CUD(1);
    CUB(10);
    printf("x  mqqj lj");
    CUD(1);
    CUB(10);
    printf("x  lqqk mk");
    CUD(1);
    CUB(10);
    printf("x  mqqj  x");
    CUD(1);
    CUB(10);
    printf("mqqqqqqqqj");
    ASCII
}

void draw_U(int x, int y){
    DEC
    CUP(x, y)
    printf("lqqk  lqqk");
    CUD(1);
    CUB(10);
    printf("x  x  x  x");
    CUD(1);
    CUB(10);
    printf("x  mqqj  x");
    CUD(1);
    CUB(10);
    printf("x        x");
    CUD(1);
    CUB(10);
    printf("x        x");
    CUD(1);
    CUB(10);
    printf("mqqqqqqqqj");
    ASCII
}

void draw_D(int x, int y){
    DEC
    CUP(x, y)
    printf("lqqqqqqqqk");
    CUD(1);
    CUB(10);
    printf("x   lqqk x");
    CUD(1);
    CUB(10);
    printf("x   x  x x");
    CUD(1);
    CUB(10);
    printf("x   x  x x");
    CUD(1);
    CUB(10);
    printf("x   mqqj x");
    CUD(1);
    CUB(10);
    printf("mqqqqqqqqj");
    ASCII
}

void draw_Y(int x, int y){
    DEC
    CUP(x, y)
    printf("lqk   lqqk");
    CUD(1);
    CUB(10);
    printf("x x   x  x");
    CUD(1);
    CUB(10);
    printf("x mqqqj  x");
    CUD(1);
    CUB(10);
    printf("mqqqqqk  x");
    CUD(1);
    CUB(10);
    printf("   lqqj  x");
    CUD(1);
    CUB(10);
    printf("   mqqqqqj");
    ASCII
}

void draw_title_block(int x, int y){

    int start_x = x;

    draw_G(x, y);
    draw_A(x+=13, y);
    draw_M(x+=12, y);
    draw_E(x+=12, y);
    draw_B(start_x, y+=7);
    draw_U(start_x+=13, y);
    draw_D(start_x+=12, y);
    draw_D(start_x+=12, y);
    draw_Y(start_x+=12, y);
}

void draw_ROM_array(){
    CUP(3, 17)
    printf("Select ROM size");
    CUD(1)
    CUB(15) 
    printf("---------------");
    CUD(1)
    CUB(15) 
    printf("0 - 4  MiB");
    CUD(1)
    CUB(10) 
    printf("1 - 8  MiB");
    CUD(1)
    CUB(10) 
    printf("2 - 16 MiB");
    CUD(1)
    CUB(10) 
    printf("3 - 32 MiB");
    CUD(1)
    CUB(10) 
    printf("---------------");
    CUD(1)
    CUB(15) 
    printf("> ");
}

void draw_sav_array(){
    CUP(30, 17)
    printf("Select SAV size");
    CUD(1)
    CUB(15) 
    printf("---------------");
    CUD(1)
    CUB(15) 
    printf("0 - 8   KiB");
    CUD(1)
    CUB(11) 
    printf("1 - 32  KiB");
    CUD(1)
    CUB(11) 
    printf("2 - 64  KiB");
    CUD(1)
    CUB(11) 
    printf("3 - 128 KiB");
    CUD(1)
    CUB(11) 
    printf("---------------");
    CUD(1)
    CUB(15) 
    printf("> ");
}

void draw_sav_prompt(){
    CUP(60, 17)
    printf("Input SAV file ");
    CUD(1)
    CUB(15) 
    printf("---------------");
    CUD(1)
    CUB(15)
    printf("please input a ");
    CUD(1)
    CUB(15)
    printf("complete path  ");
    CUD(1)
    CUB(15)
    printf("to a .sav file!");
    CUD(2)
    CUB(15)
    printf("---------------");
    CUD(1)
    CUB(15) 
    printf("> ");
}

void draw_horiz_div(int start_x, int start_y, int len){
    CUP(start_x, start_y)
    for(int i=0; i < len;i++){
        printf("q");
    }
}

void draw_vert_div(int start_x, int start_y, int len){
    CUP(start_x, start_y)
    for(int i=0; i < len;i++){
        printf("x");
        CUD(1)
        CUB(1)
    }
}

void print_window_divs(){
    DEC
    CUP(0,0)
    printf("l");
    draw_horiz_div(2,0,61);
    printf("w");
    draw_horiz_div(64,0,21);
    printf("k");

    draw_vert_div(0,2,13);
    printf("t");

    draw_vert_div(63,2,13);
    printf("v");

    draw_vert_div(85,2,13);
    printf("u");

    draw_vert_div(0,16,12);
    printf("t");

    draw_vert_div(85,16,12);
    printf("u");

    draw_vert_div(0, 29, 1);
    printf("m");

    draw_horiz_div(2, 28, 83);
    draw_horiz_div(2, 30, 83);
    printf("j");

    draw_horiz_div(2,15,61);
    draw_horiz_div(64,15,21);
    CUP(85, 29); 
    printf("x"); 
    ASCII
}

void draw_info(version_info *versionInfo){
    CUP(65, 3);
    printf("GameBuddy\r\n");
    CUF(64);
    printf("-------------\r\n\r\n");
    CUF(64);
    printf("Client Ver.\t%i.%i\r\n\r\n", versionInfo->sw_major, versionInfo->sw_minor);
    CUF(64);
    printf("Hardware Ver.\t%i.%i\r\n\r\n", versionInfo->fw_major, versionInfo->fw_minor);
    CUF(64);
    printf("Serial Number\t%03i", versionInfo->sn);
}