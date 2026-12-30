#include <array>
#include <cstdint>
#include <iostream>

enum class Opcode : uint8_t {
  NOP = 0x0,
  LDA = 0x1,
  LDB = 0x2,
  ADD = 0x3,
  SUB = 0x4,
  AND = 0x5,
  OR = 0x6,
  NOT = 0x7,
  STA = 0x8,
  JMP = 0x9,
  JZ = 0xA,
  HLT = 0xF
};

struct CPU {
  uint8_t A = 0;
  uint8_t B = 0;
  uint8_t PC = 0;
  uint8_t IR = 0;
  bool zero = false;
  bool carry = false;

  bool halted = false;
  std::array<uint8_t, 16> RAM = {0, 0, 0, 0, 0, 0, 0, 0,
                                 0, 0, 0, 0, 0, 0, 0, 0};
};

int main(int argc, char *argv[]) {

  CPU cpu;

  cpu.RAM[1] = 67;

  std::cout << "A: " << cpu.A << std::endl;
  std::cout << "B: " << cpu.B << std::endl;
  std::cout << "PC: " << cpu.PC << std::endl;
  std::cout << "IR: " << cpu.IR << std::endl;
  std::cout << "ZERO: " << cpu.zero << std::endl;
  std::cout << "carry: " << cpu.carry << std::endl;

  std::cout << "halted: " << cpu.halted << std::endl;

  for (int i = 0; i < cpu.RAM.size(); i++) {
    std::cout << "RAM[" << i << "]: " << static_cast<int>(cpu.RAM[i]) << '\n';
  }

  return 0;
}
