/*
    COM port management for the GameBuddy app
    Jacob Hollett 2026
*/

#include "COMport.h"

static const int rom_size[] = {4194304, 8388608, 16777220, 33554430};
static const char * const rom_size_ascii[] = {"4194304\r", "8388608\r", "16777220\r", "33554430\r"};

static const int sav_size[] = {8192, 32768, 65536, 131072};
static const char * const sav_size_ascii[] = {"8192\r", "32768\r", "65536\r", "131072\r"};

HANDLE init_port(){

    HANDLE hCOM;
    char com[] = "\\\\.\\COM";
    char temp[10];
    // Enumerating to find correct COM port
    for(int i = 0; i <= 99; i++){
        char num[3] = "0";
        if(i > 9){
            num[0] = i/10+'0';
            num[1] = i%10+'0';
        }else
            num[0] = i+'0';
        
        strcpy(temp, com);
        strcat(temp, num);

        // COM access handle
        HANDLE hCOM = CreateFile(
            temp,
            GENERIC_READ | GENERIC_WRITE,
            0,
            NULL,
            OPEN_EXISTING,
            0,
            NULL
        );
        if (hCOM != INVALID_HANDLE_VALUE) {
            PRINT_MSG("Gamebuddy COM opened");
            return hCOM;
        }
    }

    PRINT_MSG("Gamebuddy COM not found!");
    return hCOM;
}

DCB init_dcb(HANDLE hCOM){
    DCB dcb;                        // Device Control Block
    ZeroMemory(&dcb, sizeof(dcb));
    dcb.DCBlength = sizeof(dcb);

    if (!GetCommState(hCOM, &dcb)) {
        PRINT_MSG("Failed to read COM port state!");
        CloseHandle(hCOM);
    }

    dcb.BaudRate = 921600;
    dcb.ByteSize = 8;
    dcb.Parity = NOPARITY;
    dcb.StopBits = ONESTOPBIT;
    dcb.fDsrSensitivity = FALSE;
    dcb.fOutxCtsFlow = FALSE;
    dcb.fOutxDsrFlow = FALSE;
    dcb.fDtrControl = DTR_CONTROL_ENABLE;
    dcb.fRtsControl = RTS_CONTROL_ENABLE;
    return dcb;
}

COMMTIMEOUTS set_timeouts(HANDLE hCOM){
    COMMTIMEOUTS timeouts;
    ZeroMemory(&timeouts, sizeof(timeouts));

    timeouts.ReadIntervalTimeout = 50;
    timeouts.ReadTotalTimeoutMultiplier = 0;
    timeouts.ReadTotalTimeoutConstant = 100;
    timeouts.WriteTotalTimeoutMultiplier = 0;
    timeouts.WriteTotalTimeoutConstant = 100;

    if (!SetCommTimeouts(hCOM, &timeouts)) {
        PRINT_MSG("Failed to set timeouts!");
        CloseHandle(hCOM);
    }
    return timeouts;
}

int set_comm(HANDLE hCOM, DCB *dcb_ptr){
    if (!SetCommState(hCOM, dcb_ptr)) {
        PRINT_MSG("Failed to configure COM port!");
        CloseHandle(hCOM);
        return 1;
    }
    return 0;
}

BOOL ClearComm(HANDLE hCOM) {
    return PurgeComm(hCOM, PURGE_RXCLEAR | PURGE_TXCLEAR);
}

void set_default_state(HANDLE hCOM){
    DWORD bytes_written = 0;
    DWORD bytes_read = 0;
    BOOL comm_cleared = 0;

    unsigned char dump_buffer[50];
    unsigned char clr_cmd[2] = "\r\n";

    while(!comm_cleared){
        comm_cleared = ClearComm(hCOM);
    }
    WriteFile(hCOM, clr_cmd, sizeof(clr_cmd), &bytes_written, NULL);
    ReadFile(hCOM, dump_buffer, sizeof(dump_buffer), &bytes_read, NULL);
    WriteFile(hCOM, clr_cmd, sizeof(clr_cmd), &bytes_written, NULL);
    ReadFile(hCOM, dump_buffer, sizeof(dump_buffer), &bytes_read, NULL);

    comm_cleared = 0;
    while(!comm_cleared){
        comm_cleared = ClearComm(hCOM);
    }
}

void dump_ROM(HANDLE hCOM, int rom_index){
    HIDE
    // command to be written
    char dump_cmd[5] = "dump ";
    DWORD bytes_written = 0;

    // Buffer bytes written into
    unsigned char buffer[1024];
    // buffer that gets dropped
    unsigned char dump_buffer[2];
    DWORD bytes_read = 0;

    int temp_size = rom_size[rom_index];

    set_default_state(hCOM);

    // Clear the comm buffer
    BOOL comm_cleared = ClearComm(hCOM);
    // Write the dump command to the COM
    WriteFile(hCOM, dump_cmd, sizeof(dump_cmd), &bytes_written, NULL);
    // write size
    WriteFile(hCOM, rom_size_ascii[rom_index], strlen(rom_size_ascii[rom_index]), &bytes_written, NULL);
    // Consume the CRLF at the start of the stream
    ReadFile(hCOM, dump_buffer, sizeof(dump_buffer), &bytes_read, NULL);

    FILE *fptr = fopen("rom.gba", "wb");
    PRINTF_MSG("\r%i Bytes left!", temp_size);

    while(temp_size > 0){
        ReadFile(hCOM, buffer, sizeof(buffer)/sizeof(buffer[0]), &bytes_read, NULL);
        fwrite(buffer, sizeof(char), sizeof(buffer)/sizeof(buffer[0]), fptr);

        temp_size-=bytes_read;

        PRINTF_MSG("%i Bytes left!", temp_size);
    }
    PRINT_MSG("Done!");
    fclose(fptr);
    SHOW
}

void dump_SAV(HANDLE hCOM, int sav_index){
    HIDE
    // command to be written
    char dump_cmd[5] = "peek ";
    DWORD bytes_written = 0;

    // Buffer bytes written into
    unsigned char buffer[1024];
    // buffer that gets dropped
    unsigned char dump_buffer[2];
    DWORD bytes_read = 0;

    int temp_size = sav_size[sav_index];

    set_default_state(hCOM);

    // Clear the comm buffer
    BOOL comm_cleared = ClearComm(hCOM);

    FILE *fptr = fopen("savegame.sav", "wb");
    PRINTF_MSG("%i Bytes left!", temp_size);
    
    // Write the dump command to the COM
    WriteFile(hCOM, dump_cmd, sizeof(dump_cmd), &bytes_written, NULL);
    // write size
    WriteFile(hCOM, sav_size_ascii[sav_index], strlen(sav_size_ascii[sav_index]), &bytes_written, NULL);
    // Consume the CRLF at the start of the stream
    ReadFile(hCOM, dump_buffer, sizeof(dump_buffer), &bytes_read, NULL);

    while(temp_size > 0){
        ReadFile(hCOM, buffer, sizeof(buffer)/sizeof(buffer[0]), &bytes_read, NULL);
        fwrite(buffer, sizeof(char), sizeof(buffer)/sizeof(buffer[0]), fptr);

        temp_size-=bytes_read;

        PRINTF_MSG("%i Bytes left!", temp_size);
    }
    PRINT_MSG("Done!");
    fclose(fptr);
    SHOW
}

void start_sending_SAV(HANDLE hCOM, int savSize){
    // command to be written
    char dump_cmd[6] = "write ";
    int sav_index = 0;
    DWORD bytes_written = 0;
    DWORD bytes_read = 0;

    unsigned char dump_buffer[2];

    for(int i = 0; i < NUMSAVSIZES; i++){
        if(sav_size[i] == savSize)
            sav_index = i;
    }

    // Clear the comm buffer
    BOOL comm_cleared = ClearComm(hCOM);
    // Write write
    WriteFile(hCOM, dump_cmd, sizeof(dump_cmd), &bytes_written, NULL);
    // write size
    WriteFile(hCOM, sav_size_ascii[sav_index], strlen(sav_size_ascii[sav_index]), &bytes_written, NULL);
    // Consume the CRLF at the start of the stream
    ReadFile(hCOM, dump_buffer, sizeof(dump_buffer), &bytes_read, NULL);
}

int send_byte_to_port(HANDLE hCOM, unsigned char byte){

    DWORD bytes_written = 0;
    char buffer[1];
    buffer[0] = byte;

    WriteFile(hCOM, buffer, 1, &bytes_written, NULL);

    return bytes_written;
}

int fetch_SN(HANDLE hCOM, version_info *versionInfo){

    int sn = 0;
    char buffer[75];
    char cmd[6] = "help\r";
    DWORD bytes_written;
    DWORD bytes_read;
    /* write help to device*/
    WriteFile(hCOM, cmd, sizeof(cmd), &bytes_written, NULL);
    ReadFile(hCOM, buffer, sizeof(buffer), &bytes_read, NULL);
    
    versionInfo->fw_major = buffer[15] - '0';
    versionInfo->fw_minor = buffer[17] - '0';

    /*REWRITE*/
    sn+=(buffer[24]-'0')*100;
    sn+=(buffer[25]-'0')*10;
    sn+=(buffer[26]-'0');
    versionInfo->sn = sn;

    return sn;
}