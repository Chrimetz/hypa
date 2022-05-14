//
// Created by torben on 12.05.22.
//

#include "ptx_instruction.h"

#include <utility>

PtxInstruction::PtxInstruction(std::string line, std::string name) {
  raw_line_ = std::move(line);
  name_ = std::move(name);
}

