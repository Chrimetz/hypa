//
// Created by torben on 11.07.22.
//

#include "iss.h"

std::map<std::string, PtxRegister> &Iss::Execute(const std::list<PtxInstruction> &instructions,
                                                 std::map<std::string, PtxRegister> &regs) {

  for (const PtxInstruction &i : instructions) {
    std::cout << "Starting to Execute: " << i.GetRawLine() << "\n";

    UnsignedIss(i, regs);

    switch (i.GetInstructionType()) {
      case kS8:break;
      case kS16:break;
      case kS32:break;
      case kS64:break;
      case kU8:break;
      case kU16:break;
      case kU32:break;
      case kU64:break;
      case kF16:break;
      case kF16X2:break;
      case kF32:break;
      case kF64:break;
      case kB8:break;
      case kB16:break;
      case kB32:break;
      case kB64:break;
      case kPred:break;
      case kNoType:break;
    }
  }

  return regs;
}

std::map<std::string, PtxRegister> &Iss::UnsignedIss(const PtxInstruction &i,
                                                     std::map<std::string, PtxRegister> &regs) {
  unsigned int src0;
  unsigned int src1;
  unsigned int dst;
  switch (i.GetInstructionKeyword()) {
    case kAbs:break;
    case kAdd:
      regs[i.GetDstRegister()].SetValue(boost::any_cast<unsigned int>(regs[i.GetSrcRegister()[0]].GetValue())
                                            + boost::any_cast<unsigned int>(regs[i.GetSrcRegister()[1]].GetValue()));
      break;
    case kAddc:break;
    case kAnd:break;
    case kAtom:break;
    case kBar:break;
    case kBfe:break;
    case kBfi:break;
    case kBfind:break;
    case kBra:break;
    case kBrev:break;
    case kBrkpt:break;
    case kCall:break;
    case kClz:break;
    case kCnot:break;
    case kCopysign:break;
    case kCos:break;
    case kCvt:break;
    case kCvta:break;
    case kDiv:break;
    case kEx2:break;
    case kExit:break;
    case kFma:break;
    case kIsspacep:break;
    case kLd:break;
    case kLdu:break;
    case kLg2:break;
    case kMad:break;
    case kMad24:break;
    case kMadc:break;
    case kMax:break;
    case kMembar:break;
    case kMin:break;
    case kMov:
      //TODO: tid.x ...
      regs[i.GetDstRegister()].SetValue(regs[i.GetSrcRegister()[0]].GetValue());
      break;
    case kMul:break;
    case kMul24:break;
    case kNeg:break;
    case kNot:break;
    case kOr:
      src0 = boost::any_cast<int>(regs[i.GetSrcRegister()[0]].GetValue());
      src1 = boost::any_cast<int>(regs[i.GetSrcRegister()[1]].GetValue());
      dst = src0 | src1;
      regs[i.GetDstRegister()].SetValue(dst);
      /*regs[i.GetDstRegister()].SetValue(boost::any_cast<unsigned int>(regs[i.GetSrcRegister()[0]].GetValue())
                                            | boost::any_cast<unsigned int>(regs[i.GetSrcRegister()[1]].GetValue()));*/
      break;
    case kPmevent:break;
    case kPopc:break;
    case kPrefetch:break;
    case kPrefetchu:break;
    case kPrmt:break;
    case kRcp:break;
    case kRed:break;
    case kRem:break;
    case kRet:break;
    case kRsqrt:break;
    case kSad:break;
    case kSelp:break;
    case kSet:break;
    case kSetp:
      //TODO: Check which setp (lt, gt, ...)
      regs[i.GetDstRegister()].SetValue(boost::any_cast<unsigned int>(regs[i.GetSrcRegister()[0]].GetValue())
                                            < static_cast<unsigned int>(std::stoi(i.GetSrcRegister()[1])));
      break;
    case kShf:break;
    case kShfl:break;
    case kShl:regs[i.GetDstRegister()].SetValue(boost::any_cast<int>(regs[i.GetSrcRegister()[0]].GetValue())
                                                    << std::stoi(i.GetSrcRegister()[1]));

      break;
    case kShr:break;
    case kSin:break;
    case kSlct:break;
    case kSqrt:break;
    case kSt:break;
    case kSub:break;
    case kSubc:break;
    case kSuld:break;
    case kSuq:break;
    case kSured:break;
    case kSust:break;
    case kTestp:break;
    case kTex:break;
    case kTld4:break;
    case kTrap:break;
    case kTxq:break;
    case kVabsdiff2:break;
    case kVabsdiff4:break;
    case kVadd:break;
    case kVadd2:break;
    case kVadd4:break;
    case kVavrg2:break;
    case kVavrg4:break;
    case kVmad:break;
    case kVmax:break;
    case kVmax2:break;
    case kVmax4:break;
    case kVmin:break;
    case kVmin2:break;
    case kVmin4:break;
    case kVote:break;
    case kVset:break;
    case kVset2:break;
    case kVset4:break;
    case kVshl:break;
    case kVshr:break;
    case kVsub:break;
    case kVsub2:break;
    case kVsub4:break;
    case kXor:break;
  }

  return regs;
}

