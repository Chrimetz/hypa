//
// Created by torben on 11.07.22.
//

#ifndef PTX_ANALYSER_SRC_ISS_ISS_H_
#define PTX_ANALYSER_SRC_ISS_ISS_H_

#include <set>
#include <list>

#include "../ptx_structures/ptx_program.h"
#include "../data_structures/ptx_register.h"

class Iss {
  static std::map<std::string, PtxRegister> &UnsignedIss(const PtxInstruction &i, std::map<std::string, PtxRegister> &regs);
 public:
  static std::map<std::string, PtxRegister> &Execute(const std::list<PtxInstruction>& instructions, std::map<std::string, PtxRegister> &regs);
};

#endif //PTX_ANALYSER_SRC_ISS_ISS_H_

