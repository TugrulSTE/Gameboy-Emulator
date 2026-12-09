#include "CPU.hpp"

CPU::CPU(Bus &bus) noexcept
    : bus(bus)
{
}

uint8_t CPU::step()
{
    uint8_t opcode = fetch_byte();
    // Implement the CPU step logic here
    switch (opcode)
    {
    case 0x00: // NOP
        timer += 4; // NOP takes 4 cycles
        break;
    
    default:
        pc -= 1; // Revert PC to point to the opcode for debugging
        std::cerr << "Unknown opcode: 0x" << std::hex << static_cast<int>(opcode) << " at PC: 0x" << std::hex << pc << std::endl;
        throw std::runtime_error("Unknown opcode encountered.");
    }
}

uint8_t CPU::fetch_byte()
{
    uint8_t byte = bus.read(static_cast<uint16_t>(pc));
    // Process the fetched byte as needed
    pc += 1; // Increment the program counter after fetching
    return byte;
}

uint16_t CPU::fetch_word()
{
    uint16_t word = bus.read(static_cast<uint16_t>(pc)) | (bus.read(static_cast<uint16_t>(pc + 1)) << 8);
    pc += 2; // Increment the program counter after fetching
    return word;
}

uint8_t CPU::alu_add(uint8_t value)
{
    uint16_t result = static_cast<uint16_t>(a) + static_cast<uint16_t>(value);
    set_flag(Flag::Z, (result & 0xFF) == 0);
    set_flag(Flag::N, false);
    set_flag(Flag::H, ((a & 0x0F) + (value & 0x0F)) > 0x0F);
    set_flag(Flag::C, result > 0xFF);

    a = static_cast<uint8_t>(result & 0xFF);
    return 0;
}

uint8_t CPU::alu_sub(uint8_t value)
{
    uint16_t result = static_cast<uint16_t>(a) - static_cast<uint16_t>(value);
    set_flag(Flag::Z, (result & 0xFF) == 0);
    set_flag(Flag::N, true);
    set_flag(Flag::H, (a & 0x0F) < (value & 0x0F));
    set_flag(Flag::C, a < value);
    a = static_cast<uint8_t>(result & 0xFF);
    return 0;
}

uint8_t CPU::alu_and(uint8_t value)
{
    uint8_t result = a & value;
    set_flag(Flag::Z, result == 0);
    set_flag(Flag::N, false);
    set_flag(Flag::H, true);
    set_flag(Flag::C, false);
    a = result;
    return 0;
}

uint8_t CPU::alu_or(uint8_t value)
{
    uint8_t result = a | value;
    set_flag(Flag::Z, result == 0);
    set_flag(Flag::N, false);
    set_flag(Flag::H, false);
    set_flag(Flag::C, false);
    a = result;
    return 0;
}

uint8_t CPU::alu_xor(uint8_t value)
{
    uint8_t result = a ^ value;
    set_flag(Flag::Z, result == 0);
    set_flag(Flag::N, false);
    set_flag(Flag::H, false);
    set_flag(Flag::C, false);
    a = result;
    return 0;
}

uint8_t CPU::alu_cp(uint8_t value)
{
    uint16_t result = static_cast<uint16_t>(a) - static_cast<uint16_t>(value);
    set_flag(Flag::Z, (result & 0xFF) == 0);
    set_flag(Flag::N, true);    
    set_flag(Flag::H, (a & 0x0F) < (value & 0x0F));
    set_flag(Flag::C, a < value);

    return 0;
}

uint8_t CPU::alu_inc(uint8_t value)
{
    uint8_t result = value + 1;
    set_flag(Flag::Z, result == 0);
    set_flag(Flag::N, false);
    set_flag(Flag::H, (value & 0x0F) + 1 > 0x0F);
    return result;
}

uint8_t CPU::alu_dec(uint8_t value)
{
    uint8_t result = value - 1;
    set_flag(Flag::Z, result == 0);
    set_flag(Flag::N, true);
    set_flag(Flag::H, (value & 0x0F) == 0);
    return result;
}
