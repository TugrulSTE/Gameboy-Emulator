#include <compare>
#include <concepts>
#include <format>
#include <iostream>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>
#include <Bus.hpp>

struct opcode {
    uint8_t code;
    std::string_view name;
    uint8_t length;
    uint8_t cycles;
};

enum class Flag : uint8_t {
    Z = 0x80, // Zero Flag
    N = 0x40, // Subtract Flag
    H = 0x20, // Half Carry Flag
    C = 0x10  // Carry Flag
};

class CPU{
    public:
        explicit CPU(Bus& bus) noexcept;
        CPU(const CPU&) = default;
        CPU(CPU&&) = default;
        CPU& operator=(const CPU&) = default;
        CPU& operator=(CPU&&) = default;
        ~CPU() = default;

        uint8_t step();
        uint8_t fetch_byte();
        uint16_t fetch_word();
        uint8_t alu_add(uint8_t value);
        uint8_t alu_sub(uint8_t value);
        uint8_t alu_and(uint8_t value);
        uint8_t alu_or(uint8_t value);
        uint8_t alu_xor(uint8_t value);
        uint8_t alu_cp(uint8_t value);
        uint8_t alu_inc(uint8_t value);
        uint8_t alu_dec(uint8_t value);
    private:
        Bus& bus;
        uint64_t pc{0x0100}; // Program Counter
        uint8_t sp{0xFFFE};    // Stack Pointer
        //uint8_t a;     // Accumulator Register
        //uint8_t f;     // Flags Register
        //uint8_t bc;    // General Purpose Register BC
        //uint8_t de;    // General Purpose Register DE
        //uint8_t hl;    // General Purpose Register HL
        uint64_t timer = 0; // Timer for CPU cycles

        uint8_t a{0x01};     // Accumulator Register
        uint8_t f{0xB0};     // Flags Register
        uint8_t b{0x00};     // General Purpose Register B
        uint8_t c{0x13};     // General Purpose Register C
        uint8_t d{0x00};     // General Purpose Register D
        uint8_t e{0xD8};     // General Purpose Register E
        uint8_t h{0x01};     // General Purpose Register H
        uint8_t l{0x4D};     // General Purpose Register L

        [[nodiscard]] uint8_t get_flag_c() const noexcept { return (f & static_cast<uint8_t>(Flag::C)) != 0; }
        [[nodiscard]] uint8_t get_flag_h() const noexcept { return (f & static_cast<uint8_t>(Flag::H)) != 0; }
        [[nodiscard]] uint8_t get_flag_n() const noexcept { return (f & static_cast<uint8_t>(Flag::N)) != 0; }
        [[nodiscard]] uint8_t get_flag_z() const noexcept { return (f & static_cast<uint8_t>(Flag::Z)) != 0; } 

        void set_flag(Flag flag, bool value) {
            if (value) {
                f |= static_cast<uint8_t>(flag);
            } else {
                f &= ~static_cast<uint8_t>(flag);
            }
        }
    
        
};