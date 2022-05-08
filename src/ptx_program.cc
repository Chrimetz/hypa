//
// Created by torben on 20.04.22.
//

#include "ptx_program.h"

void PtxProgram::AddInstruction(int weight) {
  ++this->instructions_;
  this->weighted_instructions_ += weight;
}

