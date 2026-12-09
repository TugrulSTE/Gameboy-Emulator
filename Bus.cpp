#include "Bus.hpp"
#include <fstream>
#include <span>
#include <string_view>
#include <stdio.h>

void Bus::load_rom(const std::vector<uint8_t> &rom_data)
{
    if (is_locked) {
        throw std::runtime_error("ROM is locked. Cannot load new ROM data.");
    }
    std::ifstream rom_file("01-special.gb", std::ios::binary);
    bool is_open = rom_file.is_open();
    if (!is_open) {
        throw std::runtime_error("Failed to open ROM file.");
    }
    rom_file.read(reinterpret_cast<char*>(rom.data()), rom.size());
    rom_file.close();
    is_locked = true;
}

void Bus::sanity_check() const
{
    auto slice = std::span{rom}.subspan(0x134, 0x143 - 0x134 + 1);
    std::string_view title{reinterpret_cast<const char*>(slice.data()), slice.size()};

    auto first_commands = std::span{rom}.subspan(0x100, 0x103 - 0x100 + 1);
    std::cout << "First commands: ";
    for (const auto& byte : first_commands) {
        std::cout << std::hex << static_cast<int>(byte) << " ";
    }
    // std::cout << "ROM Title: " << title << std::endl;
}

uint8_t Bus::read(uint16_t address)
{
    if (address < 0x8000) {
        return rom[address];
    } else if (address >= 0xC000 && address < 0xE000) {
        return wram[address - 0xC000];
    } else if (address >= 0xE000 && address < 0xFDFF) {
        return hram[address - 0xE000];
    } else if (address == 0xFF44) {
        return 0x90; // Placeholder - implement actual read logic for this address
    } 
    return 0xFF; // Return 0xFF for unmapped addresses
}

uint8_t Bus::write(uint16_t address, uint8_t data)
{
    return 0;
}
