//
// Created by torben on 12.05.22.
//

#ifndef PTX_ANALYSER_SRC_PTX_INSTRUCTION_H_
#define PTX_ANALYSER_SRC_PTX_INSTRUCTION_H_

#include <string>

class PtxInstruction {
  std::string raw_line_;
 public:
  std::string name_;

  PtxInstruction(std::string line, std::string name);

  int weight_ = 1;
};

#endif //PTX_ANALYSER_SRC_PTX_INSTRUCTION_H_

