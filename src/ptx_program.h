//
// Created by torben on 20.04.22.
//

#ifndef PTX_ANALYSER_SRC_PTX_PROGRAM_H_
#define PTX_ANALYSER_SRC_PTX_PROGRAM_H_

#include <string>
#include <vector>

#include "ptx_part.h"

class PtxProgram {
 public:
  std::string version_;
  std::string target_;
  std::string address_size_;
  int instructions_ = 0;
  int weighted_instructions_ = 0;
  int threads_ = 0;
  std::vector<PtxPart> parts_;

  void AddInstruction(const PtxInstruction& i);
  void InitializeNewPart(unsigned int x, unsigned int y, unsigned int z);
  void InitializeNewBlock();
  unsigned int GetInstructionsAllThreads();
  unsigned int GetTotalFPI();
  unsigned int GetCTACount() const;
};

#endif //PTX_ANALYSER_SRC_PTX_PROGRAM_H_

