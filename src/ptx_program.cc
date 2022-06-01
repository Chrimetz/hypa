//
// Created by torben on 20.04.22.
//

#include "ptx_program.h"

void PtxProgram::AddInstruction(const PtxInstruction& i) {
  ++instructions_;
  if (parts_.empty()) {
    PtxPart p = PtxPart(1,1,1);
    parts_.push_back(p);
  }
  parts_[parts_.size()-1].AddInstruction(i);
  weighted_instructions_ += i.weight_;
}

void PtxProgram::InitializeNewPart(unsigned int x, unsigned int y, unsigned int z) {
  threads_ += x*y*z;
  PtxPart p = PtxPart(x,y,z);
  parts_.push_back(p);
}

void PtxProgram::InitializeNewBlock() {
  parts_[parts_.size()-1].InitializeNewBlock();
}

unsigned int PtxProgram::GetInstructionsAllThreads() {
  unsigned int count = 0;

  for (const PtxPart &e : parts_) {
    for (const auto& [key, value] : e.blocks_) {
      count += (value.size() * e.threads_);
    }
  }

  return count;
}

unsigned int PtxProgram::GetTotalFPI() {
  unsigned int count = 0;

  for (const PtxPart &e : parts_) {
    for (const auto& [key, value] : e.blocks_) {
      for (const PtxInstruction &i : value) {
        if (i.type_ == kFloatingPoint) {
          count += e.threads_;
        }
      }
    }
  }

  return count;
}

unsigned int PtxProgram::GetCTACount() const {
  return parts_.size();
}

