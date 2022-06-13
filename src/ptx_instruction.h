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
  int weight_ = 1;

  PtxInstruction(std::string line, std::string name);
  const std::string &GetRawLine();
};

#endif //PTX_ANALYSER_SRC_PTX_INSTRUCTION_H_

