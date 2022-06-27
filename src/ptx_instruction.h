//
// Created by torben on 12.05.22.
//

#ifndef PTX_ANALYSER_SRC_PTX_INSTRUCTION_H_
#define PTX_ANALYSER_SRC_PTX_INSTRUCTION_H_

#include <string>
#include <vector>

#include "instruction_type.h"
#include "graph.h"

class PtxInstruction {
  unsigned int id_;
  std::string raw_line_;

  static std::vector<std::string> GetArgs(const std::string &line);
  static std::string ExtractReg(const std::string &r);
 public:
  std::string name_;
  InstructionType type_;
  unsigned int bit_width_;
  int weight_ = 1;

  PtxInstruction(unsigned int id, std::string line, std::string name, Graph<std::string> &g);
  const std::string &GetRawLine() const;
  std::string GetDstReg() const;
};

#endif //PTX_ANALYSER_SRC_PTX_INSTRUCTION_H_

