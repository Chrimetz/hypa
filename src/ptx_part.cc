//
// Created by torben on 13.05.22.
//

#include "ptx_part.h"

#include <boost/regex.hpp>
#include <iostream>

PtxPart::PtxPart(unsigned int x, unsigned int y, unsigned int z) {
  threads_ = x * y * z;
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
      regState_[mname[0] + std::to_string(i)] = state;
      regType_[mname[0] + std::to_string(i)] = type;
      regUses_[mname[0] + std::to_string(i)] = 0;
    }
  } else {
    regState_[mname[0]] = state;
    regType_[mname[0]] = type;
    regUses_[mname[0]] = 0;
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

void PtxPart::ExportGraph(std::string filename) {
  registerGraph_.ExportDotFile(filename);
}

void PtxPart::Execute() {
  /*std::list<PtxInstruction> executionList;
  std::set<std::string> registerList = registerGraph_.GetAncestorsOfImportantRegisters();

  for (const auto &[key, value] : blocks_) {
	for (const PtxInstruction &i : value) {
	  if (registerList.contains(i.GetDstReg())) {
		std::cout << i.GetRawLine() << std::endl;
	  }
	}
  }*/
}

