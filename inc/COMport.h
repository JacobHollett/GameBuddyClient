/*
    Header file for managing COM port 
    connectivity
    Jacob Hollett 2026
*/

#pragma once

#include "vt100Header.h"
#include "frontend.h"

#define NUMSAVSIZES 4

enum modes {ROM, SAV, WRITE_SAV};


HANDLE init_port();

DCB init_dcb(HANDLE hCOM);

COMMTIMEOUTS set_timeouts(HANDLE hCOM);

int set_comm(HANDLE hCOM, DCB *dcb_ptr);

BOOL ClearComm(HANDLE hCOM);

void set_default_state(HANDLE hCOM);

void dump_ROM(HANDLE hCOM, int rom_index);

void dump_SAV(HANDLE hCOM, int sav_index);

void start_sending_SAV(HANDLE hCOM, int savSize);
/*
    Returns bytes written 
    should always be 1
*/
int send_byte_to_port(HANDLE hCOM, unsigned char byte);

int fetch_SN(HANDLE hCOM, version_info *versionInfo);