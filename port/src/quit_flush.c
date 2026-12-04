// What libntr's SIM_Quit (sim_main.cpp) closes for the port before _Exit: the sound capture and the acore wav, which an atexit
// handler closed while exit() still ran (SIM_Quit skips atexit on purpose: the other threads are still alive then).
#include <stdio.h>
#include <stdlib.h>

extern void acapture_close(void);
extern void ab_wav_close(void);

void bwport_quit_flush(void) {
    acapture_close();
    ab_wav_close();
}

// The host's exit() (port_prefix.h maps it here in port/src's host files, BWPORT_HOST): what SIM_Quit closes, every stream
// flushed (the logs), then _Exit with the status. It never returns, unlike the game's exit() (MSL's, port/src/boot_exit.c),
// and runs no atexit handler while the game's threads are alive.
void PORT_HostExit(int status) {
    bwport_quit_flush();
    fflush(NULL);
    _Exit(status);
}
