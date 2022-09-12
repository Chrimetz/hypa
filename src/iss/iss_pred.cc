//
// Created by torben on 08.09.22.
//

#include "iss.h"

std::map<std::string, PtxRegister> &Iss::PredIss(const PtxInstruction &i,
                                                 std::map<std::string, PtxRegister> &regs) {
  bool src0;
  bool src1;
  bool dst;

  switch (i.GetInstructionKeyword()) {
    // Logic and Shift Instructions
    case kAnd: src0 = CastWrapperPred(regs[i.GetSrcRegister()[0]]);
      src1 = CastWrapperPred(regs[i.GetSrcRegister()[1]]);

      dst = src0 & src1;
      regs[i.GetDstRegister()].SetValue(dst);
      regs[i.GetDstRegister()].SetType(kPred);
      break;
      // ...
    case kOr: src0 = CastWrapperPred(regs[i.GetSrcRegister()[0]]);
      src1 = CastWrapperPred(regs[i.GetSrcRegister()[1]]);

      dst = src0 | src1;
      regs[i.GetDstRegister()].SetValue(dst);
      regs[i.GetDstRegister()].SetType(kPred);
      break;
    default: std::cerr << "\033[31mInstruction not implemented: \"" << i.GetRawLine() << "\"\033[0m\n";
  }

  return regs;
}

