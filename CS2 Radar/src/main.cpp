#include "gui.h"
#include "memory.h"
#include "game.h"

//Most of our work is done in the gui.cpp. We just call our primary functions here
int main(){
    //Needed for WICTextureLoader - this initializes COM for our texture loading library
    CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    //Initialize GUI and call our render function
    GUI gui;
    gui.initializeGUI();
    //Attach to our process to prepare for memory reads
    memory::attachToProcess();
    //Render active game
    gui.Render();
    //Unitialize COM
    CoUninitialize();
    return 0;
}