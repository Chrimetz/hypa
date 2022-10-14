//
// Created by torben on 13.05.22.
//

#include "ptx_part.h"
#include "../data_structures/ptx_register.h"
#include "../iss/iss.h"

#include <ranges>
#include <boost/regex.hpp>
#include <iostream>

PtxPart::PtxPart(unsigned int id, unsigned int x, unsigned int y, unsigned int z) {
  threads_ = x * y * z;
  ctaid_x = id;
}

void PtxPart::AddInstruction(PtxInstruction &i) {
  i.SetBlockId(currentBlock_);
  if (blocks_.empty()) {
    std::pair<unsigned int, std::string> p(0, "");
    blocks_.insert({p, std::list<PtxInstruction>({i})});
  } else {
    blocks_.rbegin()->second.push_back(i);
  }

  boost::sregex_token_iterator
      sregx_it(i.GetRawLine().begin(), i.GetRawLine().end(), boost::regex("%[a-zA-Z0-9]*"), 0);
  boost::sregex_token_iterator end;

#if VERBOSE
  std::cout << "Register Search - ";
#endif
  for (; sregx_it != end; ++sregx_it) {
#if VERBOSE
    std::cout << ":" << *sregx_it << ":";
#endif
    std::map<std::string, unsigned int>::iterator mit;
    std::string name(*sregx_it);

    mit = regUses_.find(name.substr(1));
    if (mit != regUses_.end()) {
      ++regUses_[name.substr(1)];
    }
  }
#if VERBOSE
  std::cout << " - Line: " << i.GetRawLine() << std::endl;
#endif
}

void PtxPart::InitializeNewBlock(const std::string &name) {
  std::pair<unsigned int, std::string> p(++currentBlock_, name);
  blocks_.insert({p, std::list<PtxInstruction>()});
}

void PtxPart::AddRegister(const std::string &name, Type type, RegisterState state) {
  boost::smatch mname;
  boost::smatch m;
  if (boost::regex_search(name, mname, boost::regex("[a-z_0-9A-Z]+"))) {
#if VERBOSE
    std::cout << "Type: " << type << std::endl;
    std::cout << "State: " << state << std::endl;
    std::cout << "Name: " << mname[0] << std::endl;
#endif
  }
  if (boost::regex_search(name, m, boost::regex("<[0-9]+"))) {
    int range = std::stoi(m[0].str().substr(1, m[0].str().length()));
#if VERBOSE
    std::cout << "Range: " << range << std::endl;
#endif
    for (int i = 0; i < range; i++) {
      regState_["%" + mname[0] + std::to_string(i)] = state;
      regType_["%" + mname[0] + std::to_string(i)] = type;
      regUses_["%" + mname[0] + std::to_string(i)] = 0;
    }
  } else {
    regState_["%" + mname[0]] = state;
    regType_["%" + mname[0]] = type;
    regUses_["%" + mname[0]] = 0;
  }
}

unsigned int PtxPart::GetNumberRegisters(const RegisterState &rs) const {
  unsigned int count = 0;

  for (const auto &[key, value] : regUses_) {
    if (regState_.at(key) == rs) {
      count += value;
    }
  }

  return count;
}

Graph<std::string> &PtxPart::GetRegisterGraphRef() {
  return registerGraph_;
}

void PtxPart::ExportRegisterGraphs(std::string filename) {
  registerGraph_.ExportDotFile(filename);
}

void PtxPart::ExportInstructionGraphs(std::string filename) {
  instructionGraph_.ExportDotFile(filename);
}

unsigned int PtxPart::Execute(bool one_thread) {
  unsigned int sum_of_instructions = 0;

  if (one_thread) {
    sum_of_instructions += (ExecuteOneThread(0) * threads_);
  } else {
    for (unsigned int tid = 0; tid < threads_; tid++) {
      sum_of_instructions += ExecuteOneThread(tid);
    }
  }

  return sum_of_instructions;
}

unsigned int PtxPart::ExecuteOneThread(unsigned int tid) {
  unsigned int sum_of_instructions = 0;

#if DEBUG
  std::cout << "Starting Thread: " << tid << "\n";
#endif
  std::map<std::string, PtxRegister> regs;
  std::set<PtxInstruction> ins = instructionGraph_.GetAncestorsOfImportant();

  for (const auto &p : registerGraph_.GetAncestorsOfImportant()) {
    switch (regType_[p]) {
      case kU8: regs[p] = PtxRegister(regType_[p], static_cast<uint8_t>(0));
        break;
      case kU16: regs[p] = PtxRegister(regType_[p], static_cast<uint16_t>(0));
        break;
      case kU32: regs[p] = PtxRegister(regType_[p], static_cast<uint32_t>(0));
        break;
      case kU64: regs[p] = PtxRegister(regType_[p], static_cast<uint64_t>(0));
        break;
      case kS8: regs[p] = PtxRegister(regType_[p], static_cast<int8_t>(0));
        break;
      case kS16: regs[p] = PtxRegister(regType_[p], static_cast<int16_t>(0));
        break;
      case kS32: regs[p] = PtxRegister(regType_[p], static_cast<int32_t>(0));
        break;
      case kS64: regs[p] = PtxRegister(regType_[p], static_cast<int64_t>(0));
        break;
      case kB8: regs[p] = PtxRegister(regType_[p], static_cast<uint8_t>(0));
        break;
      case kB16: regs[p] = PtxRegister(regType_[p], static_cast<uint16_t>(0));
        break;
      case kB32: regs[p] = PtxRegister(regType_[p], static_cast<uint32_t>(0));
        break;
      case kB64: regs[p] = PtxRegister(regType_[p], static_cast<uint64_t>(0));
        break;
      case kPred: regs[p] = PtxRegister(regType_[p], false);
        break;
      default: std::cerr << "No default value for this datatype: " << regType_[p] << "\n";
    }
  }

  for (const auto &p : registerGraph_.GetImportant()) {
    switch (regType_[p]) {
      case kU8:regs[p] = PtxRegister(regType_[p], static_cast<uint8_t>(0));
        break;
      case kU16:regs[p] = PtxRegister(regType_[p], static_cast<uint16_t>(0));
        break;
      case kU32:regs[p] = PtxRegister(regType_[p], static_cast<uint32_t>(0));
        break;
      case kU64:regs[p] = PtxRegister(regType_[p], static_cast<uint64_t>(0));
        break;
      case kS8:regs[p] = PtxRegister(regType_[p], static_cast<int8_t>(0));
        break;
      case kS16:regs[p] = PtxRegister(regType_[p], static_cast<int16_t>(0));
        break;
      case kS32:regs[p] = PtxRegister(regType_[p], static_cast<int32_t>(0));
        break;
      case kS64:regs[p] = PtxRegister(regType_[p], static_cast<int64_t>(0));
        break;
      case kB8:regs[p] = PtxRegister(regType_[p], static_cast<uint8_t>(0));
        break;
      case kB16:regs[p] = PtxRegister(regType_[p], static_cast<uint16_t>(0));
        break;
      case kB32:regs[p] = PtxRegister(regType_[p], static_cast<uint32_t>(0));
        break;
      case kB64:regs[p] = PtxRegister(regType_[p], static_cast<uint64_t>(0));
        break;
      case kPred:regs[p] = PtxRegister(regType_[p], false);
        break;
      default:std::cerr << "No default value for this datatype: " << regType_[p] << "\n";
    }
  }

  regs["%ctaid.x"] = PtxRegister(kU32, ctaid_x);
  regs["%tid.x"] = PtxRegister(kU32, static_cast<uint32_t>(tid));

  unsigned int block_pointer = 0;
  bool pointer_changed = true;
  std::set<PtxInstruction> working_list;
  std::list<unsigned int> execution_tracker;

  while (pointer_changed && block_pointer < blocks_.size()) {
    pointer_changed = false;
    working_list.clear();

    // load current block into working_list
    for (const auto &i : ins) {
      if (i.GetBlockId() == block_pointer) {
        working_list.insert(i);
      } else if (i.GetBlockId() > block_pointer) {
        break;
      }
    }

    // execute working_list
    //std::cout << "Executing Block " << block_pointer << "\n";
    Iss::Execute(working_list, regs);
    execution_tracker.push_back(block_pointer);

    /*std::cout << "Important Register\n";
    for (const auto &r : registerGraph_.GetImportant()) {
      std::cout << "  " << r << ": " << regs[r] << "\n";
    }*/

    bool has_important = false;
    for (const auto &i : instructionGraph_.GetImportant()) {
      if (i.GetBlockId() == block_pointer) {
        has_important = true;
        break;
      } else if (i.GetBlockId() > block_pointer) {
        break;
      }
    }

    if (!has_important) {
      pointer_changed = true;
      ++block_pointer;
      continue;
    }

    for (const auto &i : instructionGraph_.GetImportant()) {
      if (pointer_changed || i.GetBlockId() > block_pointer) {
        break;
      } else if (i.GetBlockId() < block_pointer) {
        continue;
      }
      if (i.HasGuard()) {
        if (boost::any_cast<bool>(regs[i.GetGuardRegister()].GetValue())) {
          for (const auto &p : blocks_) {
            if (p.first.second == i.GetDstRegister()) {
#if DEBUG
              std::cout << "\033[32mSetting Jump to " << p.first.second << " (Block number: " << p.first.first
                          << ")\033[0m\n";
#endif
              block_pointer = p.first.first;
              pointer_changed = true;
              break;
            }
          }
        }
      } else {
        for (const auto &p : blocks_) {
          if (p.first.second == i.GetDstRegister()) {
#if DEBUG
            std::cout << "\033[32mSetting Jump to " << p.first.second << " (Block number: " << p.first.first
                        << ")\033[0m\n";
#endif
            block_pointer = p.first.first;
            pointer_changed = true;
            break;
          }
        }
      }
    }
  }

  for (const auto &b : execution_tracker) {
    for (const auto &p : blocks_) {
      if (p.first.first == b) {
        sum_of_instructions += p.second.size();
      }
    }
  }

  /*for (const auto &p : blocks_) {
    std::cout << "Block " << p.first.first << " aka. " << p.first.second << " Size: " << p.second.size() << "\n";
      for (const auto &i : p.second) {
        std::cout << "  " << i.GetRawLine() << " Block ID: " << i.GetBlockId() << "\n";
      }
  }*/

  return sum_of_instructions;
}

void PtxPart::AddInstructionEdge(const PtxInstruction &i) {
  std::vector<std::string> src = i.GetSrcRegister();

  for (const auto &s : src) {
    for (auto &block : std::ranges::reverse_view(blocks_)) {
      bool breakLoop = false;
      for (auto instrIt = block.second.rbegin(); instrIt != block.second.rend(); ++instrIt) {
        //TODO: Undependent instructions (e.g. bra.uni) are not included in the graph
        if (s == instrIt->GetDstRegister()) {
          instructionGraph_.AddEdge(*instrIt, i);
          if (i != *instrIt) {
            breakLoop = true;
            break;
          }
        }
      }
      if (breakLoop) {
        break;
      }
    }
  }
}

void PtxPart::AddImportantInstruction(const PtxInstruction &i) {
  instructionGraph_.AddImportant(i);
}

size_t PtxPart::GetNumberOfInstructionsToExecute() const {
  return instructionGraph_.GetAncestorsOfImportant().size();
}

