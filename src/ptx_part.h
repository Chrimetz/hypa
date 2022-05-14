//
// Created by torben on 13.05.22.
//

#ifndef PTX_ANALYSER_SRC_PTX_PART_H_
#define PTX_ANALYSER_SRC_PTX_PART_H_

#include <list>

#include "ptx_instruction.h"

class PtxPart {
 public:
  unsigned int threads_;
  std::list<PtxInstruction> instructions_;

  PtxPart(unsigned int x, unsigned int y, unsigned int z);
  void AddInstruction(const PtxInstruction& instruction);
};

#endif //PTX_ANALYSER_SRC_PTX_PART_H_

