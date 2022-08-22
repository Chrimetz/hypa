//
// Created by torben on 11.07.22.
//

#include <bitset>
#include "iss.h"

std::map<std::string, PtxRegister> &Iss::Execute(const std::list<PtxInstruction> &instructions,
                                                 std::map<std::string, PtxRegister> &regs) {

  for (const PtxInstruction &i : instructions) {
    std::cout << "Starting to Execute: " << i.GetRawLine() << "\n";

    switch (i.GetInstructionType()) {
	  case kU8: U8Iss(i, regs); break;
	  case kU16: U16Iss(i, regs); break;
      case kU32: U32Iss(i, regs); break;
	  case kU64: U64Iss(i, regs); break;
	  case kS8: S8Iss(i, regs); break;
	  case kS16: S16Iss(i, regs); break;
	  case kS32: S32Iss(i, regs); break;
	  case kS64: S64Iss(i, regs); break;
	  case kB16: B16Iss(i, regs); break;
	  case kB32: B32Iss(i, regs); break;
	  case kB64: B64Iss(i, regs); break;
	  case kPred: PredIss(i, regs); break;
	  case kNoType: std::cout << "Instruction has no type: " << i.GetRawLine() << "\n"; break;
	  default:
		std::cout << "No Iss for type: " << i.GetInstructionType() << "\n";
    }
  }

  return regs;
}

std::map<std::string, PtxRegister> &Iss::U8Iss(const PtxInstruction &i,
												std::map<std::string, PtxRegister> &regs) {
  uint8_t src0;
  /*uint8_t src1;
  uint8_t dst;*/

  switch (i.GetInstructionKeyword()) {
	// Data Movement and Conversion Instructions
	// ...
	case kCvt:
	  src0 = boost::any_cast<uint8_t>(regs[i.GetSrcRegister()[0]].GetValue());

	  if (i.GetModifier()[i.GetModifier().size()-2] == "u8") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint8_t>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "u16") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint16_t>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "u32") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint32_t>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "u64") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint64_t>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "s8") {
		regs[i.GetDstRegister()].SetValue(static_cast<int8_t>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "s16") {
		regs[i.GetDstRegister()].SetValue(static_cast<int16_t>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "s32") {
		regs[i.GetDstRegister()].SetValue(static_cast<int32_t>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "s64") {
		regs[i.GetDstRegister()].SetValue(static_cast<int64_t>(src0));
	  } else {
		std::cerr << "Conversion from u8 to " << i.GetModifier()[i.GetModifier().size()-2] << " not supported yet\n";
	  }
	  /*} else if (i.GetModifier()[i.GetModifier().size()-2] == "f16") {
		regs[i.GetDstRegister()].SetValue(static_cast<float>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "f32") {
		regs[i.GetDstRegister()].SetValue(static_cast<float>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "f64") {
		regs[i.GetDstRegister()].SetValue(static_cast<float>(src0));
	  }*/
	  break;
	default:
	  std::cerr << "Instruction not implemented: \"" << i.GetRawLine() << "\"\n";
  }

  return regs;
}

std::map<std::string, PtxRegister> &Iss::U16Iss(const PtxInstruction &i,
													 std::map<std::string, PtxRegister> &regs) {
  uint16_t src0;
  uint16_t src1;
  uint16_t src2;
  uint16_t dst;
  uint32_t double_size_dst;

  switch (i.GetInstructionKeyword()) {
	// Integer Arithmetic Instructions
	case kAdd:
	  src0 = boost::any_cast<uint16_t>(regs[i.GetSrcRegister()[0]].GetValue());
	  src1 = boost::any_cast<uint16_t>(regs[i.GetSrcRegister()[1]].GetValue());

	  dst = src0 + src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  break;
	case kSub:
	  src0 = boost::any_cast<uint16_t>(regs[i.GetSrcRegister()[0]].GetValue());
	  src1 = boost::any_cast<uint16_t>(regs[i.GetSrcRegister()[1]].GetValue());

	  dst = src0 - src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  break;
	case kMul:
	  src0 = boost::any_cast<uint16_t>(regs[i.GetSrcRegister()[0]].GetValue());
	  src1 = boost::any_cast<uint16_t>(regs[i.GetSrcRegister()[1]].GetValue());

	  double_size_dst = static_cast<uint32_t>(src0) * static_cast<uint32_t>(src1);
	  if (i.GetModifier()[0] == "hi") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint16_t>(double_size_dst >> 16));
	  } else if (i.GetModifier()[0] == "lo") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint16_t>(double_size_dst & 65535));
	  } else if (i.GetModifier()[0] == "wide") {
		regs[i.GetDstRegister()].SetValue(double_size_dst);
	  } else {
		std::cerr << "Instruction has no valid modifier \"" << i.GetRawLine() << "\"\n";
	  }
	  break;
	case kMad:
	  src0 = boost::any_cast<uint16_t>(regs[i.GetSrcRegister()[0]].GetValue());
	  src1 = boost::any_cast<uint16_t>(regs[i.GetSrcRegister()[1]].GetValue());
	  src2 = boost::any_cast<uint16_t>(regs[i.GetSrcRegister()[2]].GetValue());

	  double_size_dst = static_cast<uint32_t>(src0) * static_cast<uint32_t>(src1);
	  if (i.GetModifier()[0] == "hi") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint16_t>(double_size_dst >> 16) + src2);
	  } else if (i.GetModifier()[0] == "lo") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint16_t>(double_size_dst & 65535) + src2);
	  } else if (i.GetModifier()[0] == "wide") {
		regs[i.GetDstRegister()].SetValue(double_size_dst + src2);
	  } else {
		std::cerr << "Instruction has no valid modifier \"" << i.GetRawLine() << "\"\n";
	  }
	  break;
	case kSad:
	  src0 = boost::any_cast<uint16_t>(regs[i.GetSrcRegister()[0]].GetValue());
	  src1 = boost::any_cast<uint16_t>(regs[i.GetSrcRegister()[1]].GetValue());
	  src2 = boost::any_cast<uint16_t>(regs[i.GetSrcRegister()[2]].GetValue());

	  dst = (src0<src1 ? src1 - src0 : src0 - src1) + src2;
	  regs[i.GetDstRegister()].SetValue(dst);
	  break;
	case kDiv:
	  src0 = boost::any_cast<uint16_t>(regs[i.GetSrcRegister()[0]].GetValue());
	  src1 = boost::any_cast<uint16_t>(regs[i.GetSrcRegister()[1]].GetValue());

	  dst = src0 / src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  break;
	case kRem:
	  src0 = boost::any_cast<uint16_t>(regs[i.GetSrcRegister()[0]].GetValue());
	  src1 = boost::any_cast<uint16_t>(regs[i.GetSrcRegister()[1]].GetValue());

	  dst = src0 % src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  break;
	case kMin:
	  src0 = boost::any_cast<uint16_t>(regs[i.GetSrcRegister()[0]].GetValue());
	  src1 = boost::any_cast<uint16_t>(regs[i.GetSrcRegister()[1]].GetValue());

	  dst = src0<src1 ? src0 : src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  break;
	case kMax:
	  src0 = boost::any_cast<uint16_t>(regs[i.GetSrcRegister()[0]].GetValue());
	  src1 = boost::any_cast<uint16_t>(regs[i.GetSrcRegister()[1]].GetValue());

	  dst = src0>src1 ? src0 : src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  break;
	  // Data Movement and Conversion Instructions
	  // ...
	case kCvt:
	  src0 = boost::any_cast<uint16_t>(regs[i.GetSrcRegister()[0]].GetValue());

	  if (i.GetModifier()[i.GetModifier().size()-2] == "u8") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint8_t>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "u16") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint16_t>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "u32") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint32_t>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "u64") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint64_t>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "s8") {
		regs[i.GetDstRegister()].SetValue(static_cast<int8_t>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "s16") {
		regs[i.GetDstRegister()].SetValue(static_cast<int16_t>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "s32") {
		regs[i.GetDstRegister()].SetValue(static_cast<int32_t>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "s64") {
		regs[i.GetDstRegister()].SetValue(static_cast<int64_t>(src0));
	  } else {
		std::cerr << "Conversion from u16 to " << i.GetModifier()[i.GetModifier().size()-2] << " not supported yet\n";
	  }
	  /*} else if (i.GetModifier()[i.GetModifier().size()-2] == "f16") {
		regs[i.GetDstRegister()].SetValue(static_cast<float>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "f32") {
		regs[i.GetDstRegister()].SetValue(static_cast<float>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "f64") {
		regs[i.GetDstRegister()].SetValue(static_cast<float>(src0));
	  }*/
	  break;
	default:
	  std::cerr << "Instruction not implemented: \"" << i.GetRawLine() << "\"\n";
  }

  return regs;
}

std::map<std::string, PtxRegister> &Iss::U32Iss(const PtxInstruction &i,
												std::map<std::string, PtxRegister> &regs) {
  uint32_t src0;
  uint32_t src1;
  uint32_t src2;
  uint32_t dst;

  uint64_t double_size_dst;
  std::bitset<32> bs0;
  bool pred;

  switch (i.GetInstructionKeyword()) {
	// Integer Arithmetic Instructions
    case kAdd:
	  src0 = boost::any_cast<uint32_t>(regs[i.GetSrcRegister()[0]].GetValue());
	  src1 = boost::any_cast<uint32_t>(regs[i.GetSrcRegister()[1]].GetValue());

	  dst = src0 + src1;
      regs[i.GetDstRegister()].SetValue(dst);
      break;
	case kSub:
	  src0 = boost::any_cast<uint32_t>(regs[i.GetSrcRegister()[0]].GetValue());
	  src1 = boost::any_cast<uint32_t>(regs[i.GetSrcRegister()[1]].GetValue());

	  dst = src0 - src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  break;
	case kMul:
	  src0 = boost::any_cast<uint32_t>(regs[i.GetSrcRegister()[0]].GetValue());
	  src1 = boost::any_cast<uint32_t>(regs[i.GetSrcRegister()[1]].GetValue());

	  double_size_dst = static_cast<uint64_t>(src0) * static_cast<uint64_t>(src1);
	  if (i.GetModifier()[0] == "hi") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint32_t>(double_size_dst >> 32));
	  } else if (i.GetModifier()[0] == "lo") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint32_t>(double_size_dst & 4294967295));
	  } else if (i.GetModifier()[0] == "wide") {
		regs[i.GetDstRegister()].SetValue(double_size_dst);
	  } else {
		std::cerr << "Instruction has no valid modifier \"" << i.GetRawLine() << "\"\n";
	  }
	  break;
	case kMad:
	  src0 = boost::any_cast<uint32_t>(regs[i.GetSrcRegister()[0]].GetValue());
	  src1 = boost::any_cast<uint32_t>(regs[i.GetSrcRegister()[1]].GetValue());
	  src2 = boost::any_cast<uint32_t>(regs[i.GetSrcRegister()[2]].GetValue());

	  double_size_dst = static_cast<uint64_t>(src0) * static_cast<uint64_t>(src1);
	  if (i.GetModifier()[0] == "hi") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint32_t>(double_size_dst >> 32) + src2);
	  } else if (i.GetModifier()[0] == "lo") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint32_t>(double_size_dst & 4294967295) + src2);
	  } else if (i.GetModifier()[0] == "wide") {
		regs[i.GetDstRegister()].SetValue(double_size_dst + src2);
	  } else {
		std::cerr << "Instruction has no valid modifier \"" << i.GetRawLine() << "\"\n";
	  }
	  break;
	case kMul24:
	  src0 = boost::any_cast<uint32_t>(regs[i.GetSrcRegister()[0]].GetValue());
	  src1 = boost::any_cast<uint32_t>(regs[i.GetSrcRegister()[1]].GetValue());

	  double_size_dst = static_cast<uint64_t>(src0) * static_cast<uint64_t>(src1);
	  if (i.GetModifier()[0] == "hi") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint32_t>((double_size_dst >> 16) & 4294967295));
	  } else if (i.GetModifier()[0] == "lo") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint32_t>(double_size_dst & 4294967295));
	  } else {
		std::cerr << "Instruction has no valid modifier \"" << i.GetRawLine() << "\"\n";
	  }
	  break;
	case kMad24:
	  src0 = boost::any_cast<uint32_t>(regs[i.GetSrcRegister()[0]].GetValue());
	  src1 = boost::any_cast<uint32_t>(regs[i.GetSrcRegister()[1]].GetValue());
	  src2 = boost::any_cast<uint32_t>(regs[i.GetSrcRegister()[2]].GetValue());

	  double_size_dst = static_cast<uint64_t>(src0) * static_cast<uint64_t>(src1);
	  if (i.GetModifier()[0] == "hi") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint32_t>((double_size_dst >> 16) & 4294967295) + src2);
	  } else if (i.GetModifier()[0] == "lo") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint32_t>(double_size_dst & 4294967295) + src2);
	  } else {
		std::cerr << "Instruction has no valid modifier \"" << i.GetRawLine() << "\"\n";
	  }
	  break;
	case kSad:
	  src0 = boost::any_cast<uint32_t>(regs[i.GetSrcRegister()[0]].GetValue());
	  src1 = boost::any_cast<uint32_t>(regs[i.GetSrcRegister()[1]].GetValue());
	  src2 = boost::any_cast<uint32_t>(regs[i.GetSrcRegister()[2]].GetValue());

	  dst = (src0<src1 ? src1 - src0 : src0 - src1) + src2;
	  regs[i.GetDstRegister()].SetValue(dst);
	  break;
	case kDiv:
	  src0 = boost::any_cast<uint32_t>(regs[i.GetSrcRegister()[0]].GetValue());
	  src1 = boost::any_cast<uint32_t>(regs[i.GetSrcRegister()[1]].GetValue());

	  dst = src0 / src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  break;
	case kRem:
	  src0 = boost::any_cast<uint32_t>(regs[i.GetSrcRegister()[0]].GetValue());
	  src1 = boost::any_cast<uint32_t>(regs[i.GetSrcRegister()[1]].GetValue());

	  dst = src0 % src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  break;
	case kMin:
	  src0 = boost::any_cast<uint32_t>(regs[i.GetSrcRegister()[0]].GetValue());
	  src1 = boost::any_cast<uint32_t>(regs[i.GetSrcRegister()[1]].GetValue());

	  dst = src0<src1 ? src0 : src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  break;
	case kMax:
	  src0 = boost::any_cast<uint32_t>(regs[i.GetSrcRegister()[0]].GetValue());
	  src1 = boost::any_cast<uint32_t>(regs[i.GetSrcRegister()[1]].GetValue());

	  dst = src0>src1 ? src0 : src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  break;
	case kBfind:
	  //TODO: shiftamt
	  src0 = boost::any_cast<uint32_t>(regs[i.GetSrcRegister()[0]].GetValue());
	  bs0 = src0;

	  dst = 4294967295;
	  for (int j=31; j>-1; j--) {
		if (bs0.test(j)) {
		  dst = j;
		  break;
		}
	  }
	  regs[i.GetDstRegister()].SetValue(dst);
	  break;
	// Comparison and Selection Instructions
	// ..
	case kSetp:
	  switch (regs[i.GetSrcRegister()[0]].GetType()) {
		case kB32:
		  src0 = static_cast<uint32_t>(boost::any_cast<std::bitset<32>>(regs[i.GetSrcRegister()[0]].GetValue()).to_ulong());
		  break;
		case kU32:
		  src0 = boost::any_cast<uint32_t>(regs[i.GetSrcRegister()[0]].GetValue());
		  break;
		default:
		  std::cerr << "Register " << i.GetSrcRegister()[0] << " has wrong datatype\n";
	  }
	  src1 = boost::any_cast<uint32_t>(regs[i.GetSrcRegister()[1]].GetValue());

	  if (i.GetModifier()[0] == "lt") {
		pred = src0 < src1;
	  }
	  regs[i.GetDstRegister()].SetValue(pred);
	  break;
	// Data Movement and Conversion Instructions
	// ...
	case kMov:
	  src0 = boost::any_cast<uint32_t>(regs[i.GetSrcRegister()[0]].GetValue());

	  dst = src0;
	  regs[i.GetDstRegister()].SetValue(dst);
	  break;
	case kCvt:
	  src0 = boost::any_cast<uint32_t>(regs[i.GetSrcRegister()[0]].GetValue());

	  if (i.GetModifier()[i.GetModifier().size()-2] == "u8") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint8_t>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "u16") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint16_t>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "u32") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint32_t>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "u64") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint64_t>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "s8") {
		regs[i.GetDstRegister()].SetValue(static_cast<int8_t>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "s16") {
		regs[i.GetDstRegister()].SetValue(static_cast<int16_t>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "s32") {
		regs[i.GetDstRegister()].SetValue(static_cast<int32_t>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "s64") {
		regs[i.GetDstRegister()].SetValue(static_cast<int64_t>(src0));
	  } else {
		std::cerr << "Conversion from u32 to " << i.GetModifier()[i.GetModifier().size()-2] << " not supported yet\n";
	  }
	  /*} else if (i.GetModifier()[i.GetModifier().size()-2] == "f16") {
		regs[i.GetDstRegister()].SetValue(static_cast<float>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "f32") {
		regs[i.GetDstRegister()].SetValue(static_cast<float>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "f64") {
		regs[i.GetDstRegister()].SetValue(static_cast<float>(src0));
	  }*/
	  break;
    /* --- */
    /*case kMov:
      //TODO: tid.x ...
      regs[i.GetDstRegister()].SetValue(regs[i.GetSrcRegister()[0]].GetValue());
      break;
    case kSetp:
      //TODO: Check which setp (lt, gt, ...)
      regs[i.GetDstRegister()].SetValue(boost::any_cast<uint32_t>(regs[i.GetSrcRegister()[0]].GetValue())
                                            < static_cast<uint32_t>(std::stoi(i.GetSrcRegister()[1])));
      break;
    case kShl:regs[i.GetDstRegister()].SetValue(boost::any_cast<uint32_t>(regs[i.GetSrcRegister()[0]].GetValue())
                                                    << std::stoi(i.GetSrcRegister()[1]));

      break;*/
	default:
	  std::cerr << "Instruction not implemented: \"" << i.GetRawLine() << "\"\n";
  }

  return regs;
}

std::map<std::string, PtxRegister> &Iss::U64Iss(const PtxInstruction &i,
												std::map<std::string, PtxRegister> &regs) {
  uint64_t src0;
  uint64_t src1;
  uint64_t src2;
  uint64_t dst;
  uint32_t dst_32;
  __uint128_t double_size_dst;
  std::bitset<64> bs0;

  switch (i.GetInstructionKeyword()) {
	// Integer Arithmetic Instructions
	case kAdd:
	  src0 = boost::any_cast<uint64_t>(regs[i.GetSrcRegister()[0]].GetValue());
	  src1 = boost::any_cast<uint64_t>(regs[i.GetSrcRegister()[1]].GetValue());

	  dst = src0 + src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  break;
	case kSub:
	  src0 = boost::any_cast<uint64_t>(regs[i.GetSrcRegister()[0]].GetValue());
	  src1 = boost::any_cast<uint64_t>(regs[i.GetSrcRegister()[1]].GetValue());

	  dst = src0 - src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  break;
	case kMul:
	  src0 = boost::any_cast<uint64_t>(regs[i.GetSrcRegister()[0]].GetValue());
	  src1 = boost::any_cast<uint64_t>(regs[i.GetSrcRegister()[1]].GetValue());

	  double_size_dst = static_cast<__uint128_t>(src0) * static_cast<__uint128_t>(src1);
	  if (i.GetModifier()[0] == "hi") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint64_t>(double_size_dst >> 64));
	  } else if (i.GetModifier()[0] == "lo") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint64_t>(double_size_dst & 18446744073709551615ULL));
	  } else {
		std::cerr << "Instruction has no valid modifier \"" << i.GetRawLine() << "\"\n";
	  }
	  break;
	case kMad:
	  src0 = boost::any_cast<uint64_t>(regs[i.GetSrcRegister()[0]].GetValue());
	  src1 = boost::any_cast<uint64_t>(regs[i.GetSrcRegister()[1]].GetValue());
	  src2 = boost::any_cast<uint64_t>(regs[i.GetSrcRegister()[2]].GetValue());

	  double_size_dst = static_cast<__uint128_t>(src0) * static_cast<__uint128_t>(src1);
	  if (i.GetModifier()[0] == "hi") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint64_t>(double_size_dst >> 64) + src2);
	  } else if (i.GetModifier()[0] == "lo") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint64_t>(double_size_dst & 18446744073709551615ULL) + src2);
	  } else {
		std::cerr << "Instruction has no valid modifier \"" << i.GetRawLine() << "\"\n";
	  }
	  break;
	case kSad:
	  src0 = boost::any_cast<uint64_t>(regs[i.GetSrcRegister()[0]].GetValue());
	  src1 = boost::any_cast<uint64_t>(regs[i.GetSrcRegister()[1]].GetValue());
	  src2 = boost::any_cast<uint64_t>(regs[i.GetSrcRegister()[2]].GetValue());

	  dst = (src0<src1 ? src1 - src0 : src0 - src1) + src2;
	  regs[i.GetDstRegister()].SetValue(dst);
	  break;
	case kDiv:
	  src0 = boost::any_cast<uint64_t>(regs[i.GetSrcRegister()[0]].GetValue());
	  src1 = boost::any_cast<uint64_t>(regs[i.GetSrcRegister()[1]].GetValue());

	  dst = src0 / src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  break;
	case kRem:
	  src0 = boost::any_cast<uint64_t>(regs[i.GetSrcRegister()[0]].GetValue());
	  src1 = boost::any_cast<uint64_t>(regs[i.GetSrcRegister()[1]].GetValue());

	  dst = src0 % src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  break;
	case kMin:
	  src0 = boost::any_cast<uint64_t>(regs[i.GetSrcRegister()[0]].GetValue());
	  src1 = boost::any_cast<uint64_t>(regs[i.GetSrcRegister()[1]].GetValue());

	  dst = src0<src1 ? src0 : src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  break;
	case kMax:
	  src0 = boost::any_cast<uint64_t>(regs[i.GetSrcRegister()[0]].GetValue());
	  src1 = boost::any_cast<uint64_t>(regs[i.GetSrcRegister()[1]].GetValue());

	  dst = src0>src1 ? src0 : src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  break;
	case kBfind:
	  //TODO: shiftamt
	  src0 = boost::any_cast<uint64_t>(regs[i.GetSrcRegister()[0]].GetValue());
	  bs0 = src0;

	  dst_32 = 4294967295;
	  for (int j=63; j>-1; j--) {
		if (bs0.test(j)) {
		  dst_32 = j;
		  break;
		}
	  }
	  regs[i.GetDstRegister()].SetValue(dst_32);
	  break;
	  // Data Movement and Conversion Instructions
	  // ...
	case kCvt:
	  src0 = boost::any_cast<uint64_t>(regs[i.GetSrcRegister()[0]].GetValue());

	  if (i.GetModifier()[i.GetModifier().size()-2] == "u8") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint8_t>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "u16") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint16_t>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "u32") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint32_t>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "u64") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint64_t>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "s8") {
		regs[i.GetDstRegister()].SetValue(static_cast<int8_t>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "s16") {
		regs[i.GetDstRegister()].SetValue(static_cast<int16_t>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "s32") {
		regs[i.GetDstRegister()].SetValue(static_cast<int32_t>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "s64") {
		regs[i.GetDstRegister()].SetValue(static_cast<int64_t>(src0));
	  } else {
		std::cerr << "Conversion from u64 to " << i.GetModifier()[i.GetModifier().size()-2] << " not supported yet\n";
	  }
	  /*} else if (i.GetModifier()[i.GetModifier().size()-2] == "f16") {
		regs[i.GetDstRegister()].SetValue(static_cast<float>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "f32") {
		regs[i.GetDstRegister()].SetValue(static_cast<float>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "f64") {
		regs[i.GetDstRegister()].SetValue(static_cast<float>(src0));
	  }*/
	  break;
	default:
	  std::cerr << "Instruction not implemented: \"" << i.GetRawLine() << "\"\n";
  }

  return regs;
}

std::map<std::string, PtxRegister> &Iss::S8Iss(const PtxInstruction &i,
											   std::map<std::string, PtxRegister> &regs) {
  int8_t src0;
  /*int8_t src1;
  int8_t dst;*/

  switch (i.GetInstructionKeyword()) {
	// Data Movement and Conversion Instructions
	// ...
	case kCvt:
	  src0 = boost::any_cast<int8_t>(regs[i.GetSrcRegister()[0]].GetValue());

	  if (i.GetModifier()[i.GetModifier().size()-2] == "u8") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint8_t>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "u16") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint16_t>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "u32") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint32_t>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "u64") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint64_t>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "s8") {
		regs[i.GetDstRegister()].SetValue(static_cast<int8_t>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "s16") {
		regs[i.GetDstRegister()].SetValue(static_cast<int16_t>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "s32") {
		regs[i.GetDstRegister()].SetValue(static_cast<int32_t>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "s64") {
		regs[i.GetDstRegister()].SetValue(static_cast<int64_t>(src0));
	  } else {
		std::cerr << "Conversion from s8 to " << i.GetModifier()[i.GetModifier().size()-2] << " not supported yet\n";
	  }
	  /*} else if (i.GetModifier()[i.GetModifier().size()-2] == "f16") {
		regs[i.GetDstRegister()].SetValue(static_cast<float>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "f32") {
		regs[i.GetDstRegister()].SetValue(static_cast<float>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "f64") {
		regs[i.GetDstRegister()].SetValue(static_cast<float>(src0));
	  }*/
	  break;
	default:
	  std::cerr << "Instruction not implemented: \"" << i.GetRawLine() << "\"\n";
  }

  return regs;
}

std::map<std::string, PtxRegister> &Iss::S16Iss(const PtxInstruction &i,
												std::map<std::string, PtxRegister> &regs) {
  int16_t src0;
  int16_t src1;
  int16_t src2;
  int16_t dst;
  int32_t double_size_dst;

  switch (i.GetInstructionKeyword()) {
	// Integer Arithmetic Instructions
	case kAdd:
	  src0 = boost::any_cast<int16_t>(regs[i.GetSrcRegister()[0]].GetValue());
	  src1 = boost::any_cast<int16_t>(regs[i.GetSrcRegister()[1]].GetValue());

	  dst = src0 + src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  break;
	case kSub:
	  src0 = boost::any_cast<int16_t>(regs[i.GetSrcRegister()[0]].GetValue());
	  src1 = boost::any_cast<int16_t>(regs[i.GetSrcRegister()[1]].GetValue());

	  dst = src0 - src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  break;
	case kMul:
	  src0 = boost::any_cast<int16_t>(regs[i.GetSrcRegister()[0]].GetValue());
	  src1 = boost::any_cast<int16_t>(regs[i.GetSrcRegister()[1]].GetValue());

	  double_size_dst = static_cast<int32_t>(src0) * static_cast<int32_t>(src1);
	  if (i.GetModifier()[0] == "hi") {
		regs[i.GetDstRegister()].SetValue(static_cast<int16_t>(double_size_dst >> 16));
	  } else if (i.GetModifier()[0] == "lo") {
		regs[i.GetDstRegister()].SetValue(static_cast<int16_t>(double_size_dst & 32767));
	  } else if (i.GetModifier()[0] == "wide") {
		regs[i.GetDstRegister()].SetValue(double_size_dst);
	  } else {
		std::cerr << "Instruction has no valid modifier \"" << i.GetRawLine() << "\"\n";
	  }
	  break;
	case kMad:
	  src0 = boost::any_cast<int16_t>(regs[i.GetSrcRegister()[0]].GetValue());
	  src1 = boost::any_cast<int16_t>(regs[i.GetSrcRegister()[1]].GetValue());
	  src2 = boost::any_cast<int16_t>(regs[i.GetSrcRegister()[2]].GetValue());

	  double_size_dst = static_cast<int32_t>(src0) * static_cast<int32_t>(src1);
	  if (i.GetModifier()[0] == "hi") {
		regs[i.GetDstRegister()].SetValue(static_cast<int16_t>(double_size_dst >> 16) + src2);
	  } else if (i.GetModifier()[0] == "lo") {
		regs[i.GetDstRegister()].SetValue(static_cast<int16_t>(double_size_dst & 32767) + src2);
	  } else if (i.GetModifier()[0] == "wide") {
		regs[i.GetDstRegister()].SetValue(double_size_dst + src2);
	  } else {
		std::cerr << "Instruction has no valid modifier \"" << i.GetRawLine() << "\"\n";
	  }
	  break;
	case kSad:
	  src0 = boost::any_cast<int16_t>(regs[i.GetSrcRegister()[0]].GetValue());
	  src1 = boost::any_cast<int16_t>(regs[i.GetSrcRegister()[1]].GetValue());
	  src2 = boost::any_cast<int16_t>(regs[i.GetSrcRegister()[2]].GetValue());

	  dst = (src0<src1 ? src1 - src0 : src0 - src1) + src2;
	  regs[i.GetDstRegister()].SetValue(dst);
	  break;
	case kDiv:
	  src0 = boost::any_cast<int16_t>(regs[i.GetSrcRegister()[0]].GetValue());
	  src1 = boost::any_cast<int16_t>(regs[i.GetSrcRegister()[1]].GetValue());

	  dst = src0 / src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  break;
	case kRem:
	  src0 = boost::any_cast<int16_t>(regs[i.GetSrcRegister()[0]].GetValue());
	  src1 = boost::any_cast<int16_t>(regs[i.GetSrcRegister()[1]].GetValue());

	  dst = src0 % src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  break;
	case kAbs:
	  src0 = boost::any_cast<int16_t>(regs[i.GetSrcRegister()[0]].GetValue());

	  dst = std::abs(src0);
	  regs[i.GetDstRegister()].SetValue(dst);
	  break;
	case kNeg:
	  src0 = boost::any_cast<int16_t>(regs[i.GetSrcRegister()[0]].GetValue());

	  dst = -src0;
	  regs[i.GetDstRegister()].SetValue(dst);
	  break;
	case kMin:
	  src0 = boost::any_cast<int16_t>(regs[i.GetSrcRegister()[0]].GetValue());
	  src1 = boost::any_cast<int16_t>(regs[i.GetSrcRegister()[1]].GetValue());

	  dst = src0<src1 ? src0 : src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  break;
	case kMax:
	  src0 = boost::any_cast<int16_t>(regs[i.GetSrcRegister()[0]].GetValue());
	  src1 = boost::any_cast<int16_t>(regs[i.GetSrcRegister()[1]].GetValue());

	  dst = src0>src1 ? src0 : src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  break;
	  // Data Movement and Conversion Instructions
	  // ...
	case kCvt:
	  src0 = boost::any_cast<int16_t>(regs[i.GetSrcRegister()[0]].GetValue());

	  if (i.GetModifier()[i.GetModifier().size()-2] == "u8") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint8_t>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "u16") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint16_t>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "u32") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint32_t>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "u64") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint64_t>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "s8") {
		regs[i.GetDstRegister()].SetValue(static_cast<int8_t>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "s16") {
		regs[i.GetDstRegister()].SetValue(static_cast<int16_t>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "s32") {
		regs[i.GetDstRegister()].SetValue(static_cast<int32_t>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "s64") {
		regs[i.GetDstRegister()].SetValue(static_cast<int64_t>(src0));
	  } else {
		std::cerr << "Conversion from s16 to " << i.GetModifier()[i.GetModifier().size()-2] << " not supported yet\n";
	  }
	  /*} else if (i.GetModifier()[i.GetModifier().size()-2] == "f16") {
		regs[i.GetDstRegister()].SetValue(static_cast<float>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "f32") {
		regs[i.GetDstRegister()].SetValue(static_cast<float>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "f64") {
		regs[i.GetDstRegister()].SetValue(static_cast<float>(src0));
	  }*/
	  break;
	default:
	  std::cerr << "Instruction not implemented: \"" << i.GetRawLine() << "\"\n";
  }

  return regs;
}

std::map<std::string, PtxRegister> &Iss::S32Iss(const PtxInstruction &i,
												std::map<std::string, PtxRegister> &regs) {
  int32_t src0;
  int32_t src1;
  int32_t src2;
  int32_t dst;
  uint32_t dst_u32;
  int64_t double_size_dst;
  std::bitset<32> bs0;

  switch (i.GetInstructionKeyword()) {
	// Integer Arithmetic Instructions
	case kAdd:
	  //TODO: sat for preventing overflow
	  src0 = boost::any_cast<int32_t>(regs[i.GetSrcRegister()[0]].GetValue());
	  src1 = boost::any_cast<int32_t>(regs[i.GetSrcRegister()[1]].GetValue());

	  dst = src0 + src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  break;
	case kSub:
	  //TODO: sat for preventing overflow
	  src0 = boost::any_cast<int32_t>(regs[i.GetSrcRegister()[0]].GetValue());
	  src1 = boost::any_cast<int32_t>(regs[i.GetSrcRegister()[1]].GetValue());

	  dst = src0 - src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  break;
	case kMul:
	  src0 = boost::any_cast<int32_t>(regs[i.GetSrcRegister()[0]].GetValue());
	  src1 = boost::any_cast<int32_t>(regs[i.GetSrcRegister()[1]].GetValue());

	  double_size_dst = static_cast<int64_t>(src0) * static_cast<int64_t>(src1);
	  if (i.GetModifier()[0] == "hi") {
		regs[i.GetDstRegister()].SetValue(static_cast<int32_t>(double_size_dst >> 32));
	  } else if (i.GetModifier()[0] == "lo") {
		regs[i.GetDstRegister()].SetValue(static_cast<int32_t>(double_size_dst & 2147483647));
	  } else if (i.GetModifier()[0] == "wide") {
		regs[i.GetDstRegister()].SetValue(double_size_dst);
	  } else {
		std::cerr << "Instruction has no valid modifier \"" << i.GetRawLine() << "\"\n";
	  }
	  break;
	case kMad:
	  src0 = boost::any_cast<int32_t>(regs[i.GetSrcRegister()[0]].GetValue());
	  src1 = boost::any_cast<int32_t>(regs[i.GetSrcRegister()[1]].GetValue());
	  src2 = boost::any_cast<int32_t>(regs[i.GetSrcRegister()[2]].GetValue());

	  double_size_dst = static_cast<int64_t>(src0) * static_cast<int64_t>(src1);
	  if (i.GetModifier()[0] == "hi") {
		// TODO: sat for overflow prevention
		regs[i.GetDstRegister()].SetValue(static_cast<int32_t>(double_size_dst >> 32) + src2);
	  } else if (i.GetModifier()[0] == "lo") {
		regs[i.GetDstRegister()].SetValue(static_cast<int32_t>(double_size_dst & 2147483647) + src2);
	  } else if (i.GetModifier()[0] == "wide") {
		regs[i.GetDstRegister()].SetValue(double_size_dst + src2);
	  } else {
		std::cerr << "Instruction has no valid modifier \"" << i.GetRawLine() << "\"\n";
	  }
	  break;
	case kMul24:
	  src0 = boost::any_cast<int32_t>(regs[i.GetSrcRegister()[0]].GetValue());
	  src1 = boost::any_cast<int32_t>(regs[i.GetSrcRegister()[1]].GetValue());

	  double_size_dst = static_cast<int64_t>(src0) * static_cast<int64_t>(src1);
	  if (i.GetModifier()[0] == "hi") {
		regs[i.GetDstRegister()].SetValue(static_cast<int32_t>((double_size_dst >> 16) & 2147483647));
	  } else if (i.GetModifier()[0] == "lo") {
		regs[i.GetDstRegister()].SetValue(static_cast<int32_t>(double_size_dst & 2147483647));
	  } else {
		std::cerr << "Instruction has no valid modifier \"" << i.GetRawLine() << "\"\n";
	  }
	  break;
	case kMad24:
	  src0 = boost::any_cast<int32_t>(regs[i.GetSrcRegister()[0]].GetValue());
	  src1 = boost::any_cast<int32_t>(regs[i.GetSrcRegister()[1]].GetValue());
	  src2 = boost::any_cast<int32_t>(regs[i.GetSrcRegister()[2]].GetValue());

	  double_size_dst = static_cast<int64_t>(src0) * static_cast<int64_t>(src1);
	  if (i.GetModifier()[0] == "hi") {
		// TODO: sat for overflow prevention
		regs[i.GetDstRegister()].SetValue(static_cast<int32_t>((double_size_dst >> 16) & 2147483647) + src2);
	  } else if (i.GetModifier()[0] == "lo") {
		regs[i.GetDstRegister()].SetValue(static_cast<int32_t>(double_size_dst & 2147483647) + src2);
	  } else {
		std::cerr << "Instruction has no valid modifier \"" << i.GetRawLine() << "\"\n";
	  }
	  break;
	case kSad:
	  src0 = boost::any_cast<int32_t>(regs[i.GetSrcRegister()[0]].GetValue());
	  src1 = boost::any_cast<int32_t>(regs[i.GetSrcRegister()[1]].GetValue());
	  src2 = boost::any_cast<int32_t>(regs[i.GetSrcRegister()[2]].GetValue());

	  dst = (src0<src1 ? src1 - src0 : src0 - src1) + src2;
	  regs[i.GetDstRegister()].SetValue(dst);
	  break;
	case kDiv:
	  src0 = boost::any_cast<int32_t>(regs[i.GetSrcRegister()[0]].GetValue());
	  src1 = boost::any_cast<int32_t>(regs[i.GetSrcRegister()[1]].GetValue());

	  dst = src0 / src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  break;
	case kRem:
	  src0 = boost::any_cast<int32_t>(regs[i.GetSrcRegister()[0]].GetValue());
	  src1 = boost::any_cast<int32_t>(regs[i.GetSrcRegister()[1]].GetValue());

	  dst = src0 % src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  break;
	case kAbs:
	  src0 = boost::any_cast<int32_t>(regs[i.GetSrcRegister()[0]].GetValue());

	  dst = std::abs(src0);
	  regs[i.GetDstRegister()].SetValue(dst);
	  break;
	case kNeg:
	  src0 = boost::any_cast<int32_t>(regs[i.GetSrcRegister()[0]].GetValue());

	  dst = -src0;
	  regs[i.GetDstRegister()].SetValue(dst);
	  break;
	case kMin:
	  src0 = boost::any_cast<int32_t>(regs[i.GetSrcRegister()[0]].GetValue());
	  src1 = boost::any_cast<int32_t>(regs[i.GetSrcRegister()[1]].GetValue());

	  dst = src0<src1 ? src0 : src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  break;
	case kMax:
	  src0 = boost::any_cast<int32_t>(regs[i.GetSrcRegister()[0]].GetValue());
	  src1 = boost::any_cast<int32_t>(regs[i.GetSrcRegister()[1]].GetValue());

	  dst = src0>src1 ? src0 : src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  break;
	case kBfind:
	  //TODO: shiftamt
	  src0 = boost::any_cast<int32_t>(regs[i.GetSrcRegister()[0]].GetValue());
	  bs0 = src0;

	  dst_u32 = 4294967295;
	  for (int j=31; j>-1; j--) {
		if (bs0.test(j)) {
		  dst_u32 = j;
		  break;
		}
	  }
	  regs[i.GetDstRegister()].SetValue(dst_u32);
	  break;
	  // Data Movement and Conversion Instructions
	  // ...
	case kCvt:
	  src0 = boost::any_cast<int32_t>(regs[i.GetSrcRegister()[0]].GetValue());

	  if (i.GetModifier()[i.GetModifier().size()-2] == "u8") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint8_t>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "u16") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint16_t>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "u32") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint32_t>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "u64") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint64_t>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "s8") {
		regs[i.GetDstRegister()].SetValue(static_cast<int8_t>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "s16") {
		regs[i.GetDstRegister()].SetValue(static_cast<int16_t>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "s32") {
		regs[i.GetDstRegister()].SetValue(static_cast<int32_t>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "s64") {
		regs[i.GetDstRegister()].SetValue(static_cast<int64_t>(src0));
	  } else {
		std::cerr << "Conversion from s32 to " << i.GetModifier()[i.GetModifier().size()-2] << " not supported yet\n";
	  }
	  /*} else if (i.GetModifier()[i.GetModifier().size()-2] == "f16") {
		regs[i.GetDstRegister()].SetValue(static_cast<float>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "f32") {
		regs[i.GetDstRegister()].SetValue(static_cast<float>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "f64") {
		regs[i.GetDstRegister()].SetValue(static_cast<float>(src0));
	  }*/
	  break;
	default:
	  std::cerr << "Instruction not implemented: \"" << i.GetRawLine() << "\"\n";
  }

  return regs;
}

std::map<std::string, PtxRegister> &Iss::S64Iss(const PtxInstruction &i,
												std::map<std::string, PtxRegister> &regs) {
  int64_t src0;
  int64_t src1;
  int64_t src2;
  int64_t dst;
  __int128_t double_size_dst;
  uint32_t dst_u32;
  std::bitset<32> bs0;

  switch (i.GetInstructionKeyword()) {
	// Integer Arithmetic Instructions
	case kAdd:
	  src0 = boost::any_cast<int64_t>(regs[i.GetSrcRegister()[0]].GetValue());
	  src1 = boost::any_cast<int64_t>(regs[i.GetSrcRegister()[1]].GetValue());

	  dst = src0 + src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  break;
	case kSub:
	  src0 = boost::any_cast<int64_t>(regs[i.GetSrcRegister()[0]].GetValue());
	  src1 = boost::any_cast<int64_t>(regs[i.GetSrcRegister()[1]].GetValue());

	  dst = src0 - src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  break;
	case kMul:
	  src0 = boost::any_cast<int64_t>(regs[i.GetSrcRegister()[0]].GetValue());
	  src1 = boost::any_cast<int64_t>(regs[i.GetSrcRegister()[1]].GetValue());

	  double_size_dst = static_cast<__int128_t>(src0) * static_cast<__int128_t>(src1);
	  if (i.GetModifier()[0] == "hi") {
		regs[i.GetDstRegister()].SetValue(static_cast<int32_t>(double_size_dst >> 64));
	  } else if (i.GetModifier()[0] == "lo") {
		regs[i.GetDstRegister()].SetValue(static_cast<int32_t>(double_size_dst & 9223372036854775807));
	  } else {
		std::cerr << "Instruction has no valid modifier \"" << i.GetRawLine() << "\"\n";
	  }
	  break;
	case kMad:
	  src0 = boost::any_cast<int64_t>(regs[i.GetSrcRegister()[0]].GetValue());
	  src1 = boost::any_cast<int64_t>(regs[i.GetSrcRegister()[1]].GetValue());
	  src2 = boost::any_cast<int64_t>(regs[i.GetSrcRegister()[1]].GetValue());

	  double_size_dst = static_cast<__int128_t>(src0) * static_cast<__int128_t>(src1);
	  if (i.GetModifier()[0] == "hi") {
		regs[i.GetDstRegister()].SetValue(static_cast<int32_t>(double_size_dst >> 64) + src2);
	  } else if (i.GetModifier()[0] == "lo") {
		regs[i.GetDstRegister()].SetValue(static_cast<int32_t>(double_size_dst & 9223372036854775807) + src2);
	  } else {
		std::cerr << "Instruction has no valid modifier \"" << i.GetRawLine() << "\"\n";
	  }
	  break;
	case kSad:
	  src0 = boost::any_cast<int64_t>(regs[i.GetSrcRegister()[0]].GetValue());
	  src1 = boost::any_cast<int64_t>(regs[i.GetSrcRegister()[1]].GetValue());
	  src2 = boost::any_cast<int64_t>(regs[i.GetSrcRegister()[2]].GetValue());

	  dst = (src0<src1 ? src1 - src0 : src0 - src1) + src2;
	  regs[i.GetDstRegister()].SetValue(dst);
	  break;
	case kDiv:
	  src0 = boost::any_cast<int64_t>(regs[i.GetSrcRegister()[0]].GetValue());
	  src1 = boost::any_cast<int64_t>(regs[i.GetSrcRegister()[1]].GetValue());

	  dst = src0 / src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  break;
	case kRem:
	  src0 = boost::any_cast<int64_t>(regs[i.GetSrcRegister()[0]].GetValue());
	  src1 = boost::any_cast<int64_t>(regs[i.GetSrcRegister()[1]].GetValue());

	  dst = src0 % src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  break;
	case kAbs:
	  src0 = boost::any_cast<int64_t>(regs[i.GetSrcRegister()[0]].GetValue());

	  dst = std::abs(src0);
	  regs[i.GetDstRegister()].SetValue(dst);
	  break;
	case kNeg:
	  src0 = boost::any_cast<int64_t>(regs[i.GetSrcRegister()[0]].GetValue());

	  dst = -src0;
	  regs[i.GetDstRegister()].SetValue(dst);
	  break;
	case kMin:
	  src0 = boost::any_cast<int64_t>(regs[i.GetSrcRegister()[0]].GetValue());
	  src1 = boost::any_cast<int64_t>(regs[i.GetSrcRegister()[1]].GetValue());

	  dst = src0<src1 ? src0 : src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  break;
	case kMax:
	  src0 = boost::any_cast<int64_t>(regs[i.GetSrcRegister()[0]].GetValue());
	  src1 = boost::any_cast<int64_t>(regs[i.GetSrcRegister()[1]].GetValue());

	  dst = src0>src1 ? src0 : src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  break;
	case kBfind:
	  //TODO: shiftamt
	  src0 = boost::any_cast<int64_t>(regs[i.GetSrcRegister()[0]].GetValue());
	  bs0 = src0;

	  dst_u32 = 4294967295;
	  for (int j=63; j>-1; j--) {
		if (bs0.test(j)) {
		  dst_u32 = j;
		  break;
		}
	  }
	  regs[i.GetDstRegister()].SetValue(dst_u32);
	  break;
	  // Data Movement and Conversion Instructions
	  // ...
	case kCvt:
	  src0 = boost::any_cast<int64_t>(regs[i.GetSrcRegister()[0]].GetValue());

	  if (i.GetModifier()[i.GetModifier().size()-2] == "u8") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint8_t>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "u16") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint16_t>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "u32") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint32_t>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "u64") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint64_t>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "s8") {
		regs[i.GetDstRegister()].SetValue(static_cast<int8_t>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "s16") {
		regs[i.GetDstRegister()].SetValue(static_cast<int16_t>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "s32") {
		regs[i.GetDstRegister()].SetValue(static_cast<int32_t>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "s64") {
		regs[i.GetDstRegister()].SetValue(static_cast<int64_t>(src0));
	  } else {
		std::cerr << "Conversion from s64 to " << i.GetModifier()[i.GetModifier().size()-2] << " not supported yet\n";
	  }
	  /*} else if (i.GetModifier()[i.GetModifier().size()-2] == "f16") {
		regs[i.GetDstRegister()].SetValue(static_cast<float>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "f32") {
		regs[i.GetDstRegister()].SetValue(static_cast<float>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "f64") {
		regs[i.GetDstRegister()].SetValue(static_cast<float>(src0));
	  }*/
	  break;
	default:
	  std::cerr << "Instruction not implemented: \"" << i.GetRawLine() << "\"\n";
  }

  return regs;
}

std::map<std::string, PtxRegister> &Iss::B16Iss(const PtxInstruction &i,
												std::map<std::string, PtxRegister> &regs) {
  std::bitset<16> src0;
  std::bitset<16> src1;
  std::bitset<16> dst;

  uint32_t u32;

  switch (i.GetInstructionKeyword()) {
	// Logic and Shift Instructions
	// ...
	case kOr:
	  src0 = boost::any_cast<std::bitset<16>>(regs[i.GetSrcRegister()[0]].GetValue());
	  src1 = boost::any_cast<std::bitset<16>>(regs[i.GetSrcRegister()[1]].GetValue());

	  dst = src0 | src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  break;
	case kShl:
	  switch (regs[i.GetSrcRegister()[0]].GetType()) {
		case kB16:
		  src0 = boost::any_cast<std::bitset<16>>(regs[i.GetSrcRegister()[0]].GetValue());
		  break;
		case kU16:
		  src0 = boost::any_cast<uint16_t>(regs[i.GetSrcRegister()[0]].GetValue());
		  break;
		default:
		  std::cerr << "Register " << i.GetSrcRegister()[0] << " has wrong datatype\n";
	  }
	  u32 = boost::any_cast<uint32_t>(regs[i.GetSrcRegister()[1]].GetValue());

	  dst = src0 << u32;
	  regs[i.GetDstRegister()].SetValue(dst);
	  break;
	case kShr:
	  src0 = boost::any_cast<std::bitset<16>>(regs[i.GetSrcRegister()[0]].GetValue());
	  u32 = boost::any_cast<uint32_t>(regs[i.GetSrcRegister()[1]].GetValue());

	  dst = src0 >> u32;
	  regs[i.GetDstRegister()].SetValue(dst);
	  break;
	default:
	  std::cerr << "Instruction not implemented: \"" << i.GetRawLine() << "\"\n";
  }

  return regs;
}

std::map<std::string, PtxRegister> &Iss::B32Iss(const PtxInstruction &i,
												std::map<std::string, PtxRegister> &regs) {
  std::bitset<32> src0;
  std::bitset<32> src1;
  std::bitset<32> dst;

  uint32_t u32;
  /*int32_t i32;
  int32_t i32_2;*/

  switch (i.GetInstructionKeyword()) {
	// Integer Arithmetic Instructions
	case kPopc:
	  src0 = boost::any_cast<std::bitset<32>>(regs[i.GetSrcRegister()[0]].GetValue());

	  u32 = src0.count();
	  regs[i.GetDstRegister()].SetValue(u32);
	  break;
	case kClz:
	  src0 = boost::any_cast<std::bitset<32>>(regs[i.GetSrcRegister()[0]].GetValue());

	  u32 = 0;
	  for (int pos=31; pos>-1 && !src0.test(pos); pos--) {
		++u32;
	  }
	  regs[i.GetDstRegister()].SetValue(u32);
	  break;
	/*case kFns:
	  src0 = boost::any_cast<std::bitset<32>>(regs[i.GetSrcRegister()[0]]);
	  i32 = boost::any_cast<int32_t>(regs[i.GetSrcRegister()[2]]);
	  switch (regs[i.GetSrcRegister()[1]].GetType()) {
		case kB32:
		  src1 = boost::any_cast<std::bitset<32>>(regs[i.GetSrcRegister()[1]].GetValue());
		  break;
		case kU32:
		  u32 = boost::any_cast<uint32_t>(regs[i.GetSrcRegister()[1]].GetValue());
		  break;
		case kS32:
		  i32_2 = boost::any_cast<int32_t>(regs[i.GetSrcRegister()[1]].GetValue());
		  break;
		default:
		  std::cerr << "Wrong register type in register: " << i.GetSrcRegister()[1] << "\n";
		  return regs;
	  }

	  regs[i.GetDstRegister()].SetValue(dst);
	  break;*/
	  // Logic and Shift Instructions
	  // ...
	case kOr:
	  src0 = boost::any_cast<std::bitset<32>>(regs[i.GetSrcRegister()[0]].GetValue());
	  src1 = boost::any_cast<std::bitset<32>>(regs[i.GetSrcRegister()[1]].GetValue());

	  dst = src0 | src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  break;
	case kShl:
	  switch (regs[i.GetSrcRegister()[0]].GetType()) {
		case kB32:
		  src0 = boost::any_cast<std::bitset<32>>(regs[i.GetSrcRegister()[0]].GetValue());
		  break;
		case kU32:
		  src0 = boost::any_cast<uint32_t>(regs[i.GetSrcRegister()[0]].GetValue());
		  break;
		default:
		  std::cerr << "Register " << i.GetSrcRegister()[0] << " has wrong datatype\n";
	  }
	  u32 = boost::any_cast<uint32_t>(regs[i.GetSrcRegister()[1]].GetValue());

	  dst = src0 << u32;
	  regs[i.GetDstRegister()].SetValue(dst);
	  break;
	case kShr:
	  src0 = boost::any_cast<std::bitset<32>>(regs[i.GetSrcRegister()[0]].GetValue());
	  u32 = boost::any_cast<uint32_t>(regs[i.GetSrcRegister()[1]].GetValue());

	  dst = src0 >> u32;
	  regs[i.GetDstRegister()].SetValue(dst);
	  break;
	default:
	  std::cerr << "Instruction not implemented: \"" << i.GetRawLine() << "\"\n";
  }

  return regs;
}

std::map<std::string, PtxRegister> &Iss::B64Iss(const PtxInstruction &i,
												std::map<std::string, PtxRegister> &regs) {
  std::bitset<64> src0;
  std::bitset<64> src1;
  std::bitset<64> dst;
  uint32_t dst_32;

  uint32_t u32;

  switch (i.GetInstructionKeyword()) {
	// Integer Arithmetic Instructions
	case kPopc:
	  src0 = boost::any_cast<std::bitset<64>>(regs[i.GetSrcRegister()[0]].GetValue());

	  dst_32 = src0.count();
	  regs[i.GetDstRegister()].SetValue(dst_32);
	  break;
	case kClz:
	  src0 = boost::any_cast<std::bitset<64>>(regs[i.GetSrcRegister()[0]].GetValue());

	  dst_32 = 0;
	  for (int pos=63; pos>-1 && !src0.test(pos); pos--) {
		++dst_32;
	  }
	  regs[i.GetDstRegister()].SetValue(dst_32);
	  break;
	  // Logic and Shift Instructions
	  // ...
	case kOr:
	  src0 = boost::any_cast<std::bitset<64>>(regs[i.GetSrcRegister()[0]].GetValue());
	  src1 = boost::any_cast<std::bitset<64>>(regs[i.GetSrcRegister()[1]].GetValue());

	  dst = src0 | src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  break;
	case kShl:
	  switch (regs[i.GetSrcRegister()[0]].GetType()) {
		case kB64:
		  src0 = boost::any_cast<std::bitset<64>>(regs[i.GetSrcRegister()[0]].GetValue());
		  break;
		case kU64:
		  src0 = boost::any_cast<uint64_t>(regs[i.GetSrcRegister()[0]].GetValue());
		  break;
		default:
		  std::cerr << "Register " << i.GetSrcRegister()[0] << " has wrong datatype\n";
	  }
	  u32 = boost::any_cast<uint32_t>(regs[i.GetSrcRegister()[1]].GetValue());

	  dst = src0 << u32;
	  regs[i.GetDstRegister()].SetValue(dst);
	  break;
	case kShr:
	  src0 = boost::any_cast<std::bitset<64>>(regs[i.GetSrcRegister()[0]].GetValue());
	  u32 = boost::any_cast<uint32_t>(regs[i.GetSrcRegister()[1]].GetValue());

	  dst = src0 >> u32;
	  regs[i.GetDstRegister()].SetValue(dst);
	  break;
	default:
	  std::cerr << "Instruction not implemented: \"" << i.GetRawLine() << "\"\n";
  }

  return regs;
}

std::map<std::string, PtxRegister> &Iss::PredIss(const PtxInstruction &i,
												std::map<std::string, PtxRegister> &regs) {
  bool src0;
  bool src1;
  bool dst;

  switch (i.GetInstructionKeyword()) {
	// Logic and Shift Instructions
	// ...
	case kOr:
	  src0 = boost::any_cast<bool>(regs[i.GetSrcRegister()[0]].GetValue());
	  src1 = boost::any_cast<bool>(regs[i.GetSrcRegister()[1]].GetValue());

	  dst = src0 | src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  break;
	default:
	  std::cerr << "Instruction not implemented: \"" << i.GetRawLine() << "\"\n";
  }

  return regs;
}

/*std::map<std::string, PtxRegister> &Iss::BytesIss(const PtxInstruction &i,
													 std::map<std::string, PtxRegister> &regs) {
  unsigned int src0;
  unsigned int src1;
  unsigned int dst;
  switch (i.GetInstructionKeyword()) {
	case kMov:
	  //TODO: tid.x ...
	  regs[i.GetDstRegister()].SetValue(regs[i.GetSrcRegister()[0]].GetValue());
	  break;
	case kOr:
	  src0 = boost::any_cast<int>(regs[i.GetSrcRegister()[0]].GetValue());
	  src1 = boost::any_cast<int>(regs[i.GetSrcRegister()[1]].GetValue());
	  dst = src0 | src1;
	  regs[i.GetDstRegister()].SetValue(dst);*/
	  /*regs[i.GetDstRegister()].SetValue(boost::any_cast<unsigned int>(regs[i.GetSrcRegister()[0]].GetValue())
											| boost::any_cast<unsigned int>(regs[i.GetSrcRegister()[1]].GetValue()));*/
	  /*break;
	case kSetp:
	  //TODO: Check which setp (lt, gt, ...)
	  regs[i.GetDstRegister()].SetValue(boost::any_cast<unsigned int>(regs[i.GetSrcRegister()[0]].GetValue())
											< static_cast<unsigned int>(std::stoi(i.GetSrcRegister()[1])));
	  break;
	case kShl:regs[i.GetDstRegister()].SetValue(boost::any_cast<int>(regs[i.GetSrcRegister()[0]].GetValue())
													<< std::stoi(i.GetSrcRegister()[1]));

	  break;
	default:
	  std::cerr << "Instruction not implemented: \"" << i.GetRawLine() << "\"\n";
  }

  return regs;
}*/
