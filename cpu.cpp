#include <array>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <sched.h>

enum class Stage { FETCH, DECODE, EXECUTE, HALT };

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
  Stage stage = Stage::FETCH;

  uint8_t A = 0;
  uint8_t B = 0;
  uint8_t PC = 0;
  uint8_t IR = 0;
  bool zero = false;
  bool carry = false;

  bool halted = false;
  std::array<uint8_t, 16> RAM = {0, 0, 0, 0, 0, 0, 0, 0,
                                 0, 0, 0, 0, 0, 0, 0, 0};
  void executeInstruction() {
    Opcode opcode = static_cast<Opcode>(IR >> 4);
    uint8_t operand = IR & 0x0F;
    switch (opcode) {
    case Opcode::NOP:
      break;

    case Opcode::LDA: {
      A = operand;
      break;
    }
    case Opcode::LDB: {

      B = operand;
      break;
    }
    case Opcode::ADD: {
      A = A + B;
      break;
    }
    case Opcode::SUB: {
      A = A - B;
      break;
    }
    case Opcode::AND: {
      A = A && B;
      break;
    }
    case Opcode::OR: {
      A = A || B;
      break;
    }
    case Opcode::NOT: {
      A = !A;
      break;
    }
    case Opcode::STA: {
      RAM[operand] = A;
      break;
    }
    case Opcode::JMP: {
      if (zero)
        PC = operand;
      break;
    }
    case Opcode::JZ: {
      PC = 0;
      break;
    }
    case Opcode::HLT: {
      halted = true;
      break;
    }
    default:
      std::cout << "NOTHING HAPPENED SKIPPING" << std::endl;
      break;
    }
  }

  void clock() {
    Opcode opcode = static_cast<Opcode>(IR >> 4);
    uint8_t operand = IR & 0x0F;

    if (halted)
      return;

    switch (stage) {

    case Stage::FETCH:
      IR = RAM[PC];
      PC = (PC + 1) & 0x0F;
      stage = Stage::DECODE;
      break;

    case Stage::DECODE:
      opcode = static_cast<Opcode>(IR >> 4);
      operand = IR & 0x0F;
      stage = Stage::EXECUTE;
      break;

    case Stage::EXECUTE:
      executeInstruction();
      stage = halted ? Stage::HALT : Stage::FETCH;
      break;

    case Stage::HALT:
      halted = true;
      break;
    }
  }
};

uint8_t encode(Opcode opcode, uint8_t operand) {
  return (static_cast<uint8_t>(opcode) << 4) | (operand & 0x0F);
}

int main() {
  CPU cpu;

  // Program:
  // LDA 5
  // LDB 3
  // ADD
  // STA 10
  // HLT

  cpu.RAM[0] = encode(Opcode::LDA, 5);
  cpu.RAM[1] = encode(Opcode::LDB, 3);
  cpu.RAM[2] = encode(Opcode::ADD, 0);
  cpu.RAM[3] = encode(Opcode::STA, 10);
  cpu.RAM[4] = encode(Opcode::HLT, 0);

  int cycle = 0;

  while (!cpu.halted) {
    cpu.clock();

    cycle++;

    std::cout << "\n===== CYCLE " << cycle << " =====\n"
              << "Stage: " << static_cast<int>(cpu.stage) << '\n'
              << "PC: " << (int)cpu.PC << '\n'
              << "IR: " << (int)cpu.IR << '\n'
              << "A: " << (int)cpu.A << '\n'
              << "B: " << (int)cpu.B << '\n'
              << "ZERO: " << cpu.zero << '\n'
              << "CARRY: " << cpu.carry << '\n';
  }

  std::cout << "\n===== FINAL STATE =====\n";

  std::cout << "A: " << (int)cpu.A << '\n';
  std::cout << "B: " << (int)cpu.B << '\n';
  std::cout << "RAM[10]: " << (int)cpu.RAM[10] << '\n';
  std::cout << "Halted: " << cpu.halted << '\n';

  // Verify the CPU's behaviour.
  assert(cpu.A == 8);
  assert(cpu.B == 3);
  assert(cpu.RAM[10] == 8);
  assert(cpu.halted);

  std::cout << "\nALL TESTS PASSED!\n";

  return 0;
}
