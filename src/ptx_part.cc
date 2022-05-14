//
// Created by torben on 13.05.22.
//

#include "ptx_part.h"

PtxPart::PtxPart(unsigned int x, unsigned int y, unsigned int z) {
  threads_ = x*y*z;
}

void PtxPart::AddInstruction(const PtxInstruction& instruction) {
  instructions_.push_back(instruction);
}

