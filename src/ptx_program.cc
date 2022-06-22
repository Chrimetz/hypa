//
// Created by torben on 20.04.22.
//

#include "ptx_program.h"

#include <iostream>
#include <boost/regex.hpp>

void PtxProgram::AddInstruction(const PtxInstruction &i) {
  ++instructions_;
  if (parts_.empty()) {
    PtxPart p = PtxPart(1, 1, 1);
    parts_.push_back(p);
  }
  parts_[parts_.size() - 1].AddInstruction(i);
  weighted_instructions_ += i.weight_;
}

void PtxProgram::InitializeNewPart(unsigned int x, unsigned int y, unsigned int z) {
  threads_ += x * y * z;
  PtxPart p = PtxPart(x, y, z);
  parts_.push_back(p);
}

void PtxProgram::InitializeNewBlock() {
  parts_[parts_.size() - 1].InitializeNewBlock();
}

unsigned int PtxProgram::GetInstructionsAllThreads() {
  unsigned int count = 0;

  for (const PtxPart &e : parts_) {
    for (const auto &[key, value] : e.blocks_) {
      count += (value.size() * e.threads_);
    }
  }

  return count;
}

unsigned int PtxProgram::GetTotalFPI() {
  unsigned int count = 0;

  for (const PtxPart &e : parts_) {
    for (const auto &[key, value] : e.blocks_) {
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

void PtxProgram::AddRegister(const std::string &name, Type type, RegisterState state) {
  if (parts_.empty()) {
    PtxPart p = PtxPart(1, 1, 1);
    parts_.push_back(p);
  }
  parts_[parts_.size() - 1].AddRegister(name, type, state);
}

unsigned int PtxProgram::GetNumberRegisters(const RegisterState &rs) {
  unsigned int count = 0;

  for (const PtxPart &p : parts_) {
    count += p.GetNumberRegisters(rs);
  }

  return count;
}

Graph &PtxProgram::GetGraphRef() {
  return parts_[parts_.size() - 1].GetGraphRef();
}

void PtxProgram::ExportGraphs(std::string folder) {
  for (size_t i = 0; i < parts_.size(); i++) {
    parts_[i].ExportGraph(folder + "/Part_" + std::to_string(i) + ".dot");
  }
}

