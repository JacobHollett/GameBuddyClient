/*
    file IO management for the GameBuddy app
    Jacob Hollet 2026
*/

#include "fileio.h"

int write_sav_file(filename_buffer *filenameBuffer, HANDLE hCOM){
    HIDE
    int file_size, temp_size;
    unsigned char outbyte;

    unsigned char dump_buffer[1];
    DWORD bytes_read;

    set_default_state(hCOM);

    FILE *fp = fopen(filenameBuffer->buffer, "rb");

    if (fp == NULL){
        SHOW
        return 0;
    }

    file_size = find_file_size(fp);
    temp_size = file_size/2;

    start_sending_SAV(hCOM, file_size);
    
    PRINT_MSG("Clearing SAV");

    for(int i=0; i<=3; i++){
        Sleep(1000);
        printf(".");
    }

    while(temp_size > 0){
        fread(&outbyte, 1, 1, fp);
        temp_size -= send_byte_to_port(hCOM, outbyte);
        PRINTF_MSG("%i - bytes left", (temp_size+(file_size/2)));
        ReadFile(hCOM, dump_buffer, sizeof(dump_buffer), &bytes_read, NULL);
        #ifdef DEBUG
        CUU(1);
        printf("Byte in: %02x Byte out: %02x ", outbyte, dump_buffer[0]);
        if(outbyte != dump_buffer[0]){
            printf("BYTES DO NOT MATCH!");
            getchar();
            CLRLN
        }
        #endif
    }

    temp_size = file_size/2;

    while(temp_size > 0){
        fread(&outbyte, 1, 1, fp);
        temp_size -= send_byte_to_port(hCOM, outbyte);
        PRINTF_MSG("%i - bytes left", temp_size);
        ReadFile(hCOM, dump_buffer, sizeof(dump_buffer), &bytes_read, NULL);
        #ifdef DEBUG
        CUU(1);
        printf("Byte in: %02x Byte out: %02x ", outbyte, dump_buffer[0]);
        if(outbyte != dump_buffer[0]){
            printf("BYTES DO NOT MATCH!");
            getchar();
            CLRLN
        }
        #endif
    }

    PRINT_MSG("Write Complete!");

    fclose(fp);
    SHOW
    return 1;
}


int find_file_size(FILE *fp){
    
    int size = 0;
    
    fseek(fp, 0, SEEK_END);
    size = ftell(fp);
    rewind(fp);
    return size;
}