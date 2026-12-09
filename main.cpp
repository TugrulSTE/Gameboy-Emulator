#include "Bus.hpp"

/*
* version: 0.1
* author: Tuğrul Eskinöz
* date: December 9, 2026
*
* This project is a simple Game Boy emulator written in C++. 
* It consists of two main classes: Bus and CPU. 
* The Bus class is responsible for managing memory and I/O operations, 
* while the CPU class handles the execution of instructions.
* It is still under development and currently supports loading a ROM file, 
* performing a sanity check on the ROM, and executing a basic CPU step function that can handle the NOP instruction.
*/
int main() {
    Bus bus;
    bus.load_rom({});
    bus.sanity_check();
    return 0;
}