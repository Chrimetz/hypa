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
  static std::map<std::string, PtxRegister> &U8Iss(const PtxInstruction &i, std::map<std::string, PtxRegister> &regs);
  static std::map<std::string, PtxRegister> &U16Iss(const PtxInstruction &i, std::map<std::string, PtxRegister> &regs);
  static std::map<std::string, PtxRegister> &U32Iss(const PtxInstruction &i, std::map<std::string, PtxRegister> &regs);
  static std::map<std::string, PtxRegister> &U64Iss(const PtxInstruction &i, std::map<std::string, PtxRegister> &regs);
  static std::map<std::string, PtxRegister> &S8Iss(const PtxInstruction &i, std::map<std::string, PtxRegister> &regs);
  static std::map<std::string, PtxRegister> &S16Iss(const PtxInstruction &i, std::map<std::string, PtxRegister> &regs);
  static std::map<std::string, PtxRegister> &S32Iss(const PtxInstruction &i, std::map<std::string, PtxRegister> &regs);
  static std::map<std::string, PtxRegister> &S64Iss(const PtxInstruction &i, std::map<std::string, PtxRegister> &regs);
  static std::map<std::string, PtxRegister> &B16Iss(const PtxInstruction &i, std::map<std::string, PtxRegister> &regs);
  static std::map<std::string, PtxRegister> &B32Iss(const PtxInstruction &i, std::map<std::string, PtxRegister> &regs);
  static std::map<std::string, PtxRegister> &B64Iss(const PtxInstruction &i, std::map<std::string, PtxRegister> &regs);
  static std::map<std::string, PtxRegister> &PredIss(const PtxInstruction &i, std::map<std::string, PtxRegister> &regs);
  static std::map<std::string, PtxRegister> &F16Iss(const PtxInstruction &i, std::map<std::string, PtxRegister> &regs);
  static std::map<std::string, PtxRegister> &F32Iss(const PtxInstruction &i, std::map<std::string, PtxRegister> &regs);
  static std::map<std::string, PtxRegister> &F64Iss(const PtxInstruction &i, std::map<std::string, PtxRegister> &regs);
 public:
  static std::map<std::string, PtxRegister> &Execute(const std::list<PtxInstruction>& instructions, std::map<std::string, PtxRegister> &regs);
};

#endif //PTX_ANALYSER_SRC_ISS_ISS_H_

