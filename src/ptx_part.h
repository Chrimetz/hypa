//
// Created by torben on 13.05.22.
//

#ifndef PTX_ANALYSER_SRC_PTX_PART_H_
#define PTX_ANALYSER_SRC_PTX_PART_H_

#include <list>
#include <map>

#include "ptx_instruction.h"

class PtxPart {
  unsigned int currentBlock_ = 0;
 public:
  unsigned int threads_;
  std::map<unsigned int, std::list<PtxInstruction>> blocks_;

  PtxPart(unsigned int x, unsigned int y, unsigned int z);
  void AddInstruction(const PtxInstruction& instruction);
  void InitializeNewBlock();
};

#endif //PTX_ANALYSER_SRC_PTX_PART_H_

