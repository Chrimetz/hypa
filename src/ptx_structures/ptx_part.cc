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

void PtxPart::AddInstruction(PtxInstruction instruction) {
  blocks_[currentBlock_].push_back(instruction);

  boost::sregex_token_iterator
      i(instruction.GetRawLine().begin(), instruction.GetRawLine().end(), boost::regex("%[a-zA-Z0-9]*"), 0);
  boost::sregex_token_iterator end;

#if VERBOSE
  std::cout << "Register Search - ";
#endif
  for (; i != end; ++i) {
#if VERBOSE
    std::cout << ":" << *i << ":";
#endif
    std::map<std::string, unsigned int>::iterator mit;
    std::string name(*i);

    mit = regUses_.find(name.substr(1));
    if (mit != regUses_.end()) {
      ++regUses_[name.substr(1)];
    }
  }
#if VERBOSE
  std::cout << " - Line: " << instruction.GetRawLine() << std::endl;
#endif
}

void PtxPart::InitializeNewBlock() {
  ++currentBlock_;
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

void PtxPart::Execute() {
  /*std::list<PtxInstruction> executionRegisterList;
  std::set<std::string> registerList = registerGraph_.GetAncestorsOfImportantRegisters();
  for (const auto &s : registerGraph_.GetImportantRegisters()) {
	registerList.insert(s);
  }

  for (const auto &[key, value] : blocks_) {
	for (const PtxInstruction &i : value) {
	  if (registerList.contains(i.GetDstRegister())) {
		executionRegisterList.push_back(i);
	  }
	}
  }

  std::cout << "  RegisterList: " << executionRegisterList.size() << "\n";
  for (const auto &i : executionRegisterList) {
	std::cout << "    " << i << "\n";
  }*/

  //std::cout << "  InstructionList: " << instructionGraph_.GetAncestorsOfImportantRegisters().size() << "\n";

  std::map<std::string, PtxRegister> regs;
  std::set<PtxInstruction> ins = instructionGraph_.GetAncestorsOfImportantRegisters();

  for (const auto &p : registerGraph_.GetAncestorsOfImportantRegisters()) {
	switch (regType_[p]) {
	  case kU8:
		regs[p] = PtxRegister(regType_[p], static_cast<uint8_t>(0));
		break;
	  case kU16:
		regs[p] = PtxRegister(regType_[p], static_cast<uint16_t>(0));
		break;
	  case kU32:
		regs[p] = PtxRegister(regType_[p], static_cast<uint32_t>(0));
		break;
	  case kU64:
		regs[p] = PtxRegister(regType_[p], static_cast<uint64_t>(0));
		break;
	  case kS8:
		regs[p] = PtxRegister(regType_[p], static_cast<int8_t>(0));
		break;
	  case kS16:
		regs[p] = PtxRegister(regType_[p], static_cast<int16_t>(0));
		break;
	  case kS32:
		regs[p] = PtxRegister(regType_[p], static_cast<int32_t>(0));
		break;
	  case kS64:
		regs[p] = PtxRegister(regType_[p], static_cast<int64_t>(0));
		break;
	  case kB8:
		regs[p] = PtxRegister(regType_[p], static_cast<uint8_t>(0));
		break;
	  case kB16:
		regs[p] = PtxRegister(regType_[p], static_cast<uint16_t>(0));
		break;
	  case kB32:
		regs[p] = PtxRegister(regType_[p], static_cast<uint32_t>(0));
		break;
	  case kB64:
		regs[p] = PtxRegister(regType_[p], static_cast<uint64_t>(0));
		break;
	  case kPred:
		regs[p] = PtxRegister(regType_[p], false);
		break;
	  default:
		std::cerr << "No default value for this datatype: " << regType_[p] << "\n";
	}
  }

  regs["%ctaid.x"] = PtxRegister(kU32, ctaid_x);
  regs["%tid.x"] = PtxRegister(kU32, static_cast<uint32_t>(0));

  Iss::Execute(ins, regs);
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
		  breakLoop = true;
		  break;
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
  return instructionGraph_.GetAncestorsOfImportantRegisters().size();
}

