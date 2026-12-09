#include <compare>
#include <concepts>
#include <format>
#include <iostream>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>
#include <array>
#include <cstdint>

class Bus{
    public:
        Bus() = default;
        Bus(const Bus&) = default;
        Bus(Bus&&) = default;
        Bus& operator=(const Bus&) = default;
        Bus& operator=(Bus&&) = default;
        ~Bus() = default;

        void load_rom(const std::vector<uint8_t>& rom_data);
        void sanity_check() const;

        uint8_t read(uint16_t address);
        uint8_t write(uint16_t address, uint8_t data);
        
        std::array<uint8_t, 8192> wram{};
        std::array<uint8_t, 127> hram{};
    private:
        std::array<uint8_t, 32768> rom{};
        bool is_locked = false;

    };