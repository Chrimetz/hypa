//
// Created by torben on 12.05.22.
//

#ifndef PTX_ANALYSER_SRC_PTX_INSTRUCTION_H_
#define PTX_ANALYSER_SRC_PTX_INSTRUCTION_H_

#include <string>

#include "instruction_type.h"

class PtxInstruction {
  std::string raw_line_;
 public:
  std::string name_;
  InstructionType type_;
  unsigned int bit_width_;

  PtxInstruction(std::string line, std::string name);

  int weight_ = 1;
};

#endif //PTX_ANALYSER_SRC_PTX_INSTRUCTION_H_

