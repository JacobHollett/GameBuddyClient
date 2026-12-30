/* 
    Client application for GameBuddy
    Main logic app logic loop     
    Jacob Hollett 2026
*/

#include "vt100Header.h"
#include "frontend.h"
#include "COMport.h"
#include "fileio.h"

#define MAJORVER    0
#define MINORVER    1

int main(int argc, char *argv[]){

    version_info versionInfo;
    versionInfo.sw_major = MAJORVER;
    versionInfo.sw_minor = MINORVER;

    int mode_toggle = ROM;
    bool is_ascii = false;
    bool quit = 0;
    char c;
    filename_buffer *filenameBuffer = malloc(sizeof(filename_buffer));
    filenameBuffer->index = 0;
    int setCom = 0;

    // COM access handle
    HANDLE hCOM = init_port();

    if(hCOM != INVALID_HANDLE_VALUE){
        DCB dcb = init_dcb(hCOM);
        COMMTIMEOUTS timeouts = set_timeouts(hCOM);
        setCom = set_comm(hCOM, &dcb);
        if(!setCom)
            set_default_state(hCOM);
    }

    // VT100 handles
    HANDLE scrout;
    long unsigned outmode;

    vt100_init(&scrout, &outmode);

    // Set Window title
    printf(OSC "2;" "GameBuddy" ESC "\\");

    draw_title_block(2, 2);
    print_window_divs();
    draw_ROM_array();
    draw_sav_array();
    draw_sav_prompt();
    // Only try to communicate to the device if it's there
    if((hCOM != INVALID_HANDLE_VALUE) && (!setCom)){
        fetch_SN(hCOM, &versionInfo);
    }else{
        versionInfo.fw_major = 0;
        versionInfo.fw_minor = 0;
        versionInfo.sn = 0;
    }
    draw_info(&versionInfo);
    MOVETOROM
    
    // main_gui loop
    while(!quit){
        
        c = _getch();

        if((c >= ' ') && (c <= '~'))
            is_ascii = true;

        // if the char is ascii, print it
        if(is_ascii == true)
            printf("%c", c);

        switch(mode_toggle){
            case ROM:
                if((c >= '0') && (c <= '3')){
                    dump_ROM(hCOM, c-'0');
                    MOVETOROM
                }else if(c == '\t'){
                    printf("\b              ");
                    mode_toggle = SAV;
                    MOVETOSAV
                    continue;
                }else{
                    printf("\b              ");
                    PRINT_MSG("Invalid selection!");
                    MOVETOROM
                }
                break;
            case SAV:
                if((c >= '0') && (c <= '3')){
                    dump_SAV(hCOM, c-'0');
                    MOVETOSAV
                }else if(c == '\t'){
                    printf("\b              ");
                    mode_toggle = WRITE_SAV;
                    MOVETOWRITE
                    for(int i = 0; i < filenameBuffer->index; i++)
                        CUF(1)
                    continue;
                }else{
                    printf("\b              ");
                    PRINT_MSG("Invalid selection!");
                    MOVETOSAV
                }
                break;
            case WRITE_SAV:
                if(c == '\r' || c == '\n'){
                    filenameBuffer->buffer[filenameBuffer->index] = '\0';
                    if(!write_sav_file(filenameBuffer, hCOM)){
                        PRINT_MSG("Could not open file!");
                    }
                    MOVETOWRITE
                }else if(c == '\b'){
                    if(filenameBuffer->index > 0){
                        printf("\b \b");
                        filenameBuffer->index--;
                    }
                }else if(c == '\t'){
                    mode_toggle = ROM;
                    MOVETOROM
                    continue;
                }else{
                    /*we've just written a normal charactter*/
                    if(filenameBuffer->index < FILENAMEBUFFLEN)
                        filenameBuffer->buffer[filenameBuffer->index++] = c;
                    else
                        printf("\b \b");
                }
                break;
        }
        // reset is_ascii
        is_ascii = false;
    }

    if (hCOM != INVALID_HANDLE_VALUE)
        CloseHandle(hCOM);
    return 0;
}