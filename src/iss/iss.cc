//
// Created by torben on 11.07.22.
//

#include "iss.h"

int8_t Iss::CastWrapperS8(const PtxRegister &reg) {
  switch (reg.GetType()) {
	case kS8: return boost::any_cast<int8_t>(reg.GetValue());
	  break;
	case kS16: return static_cast<int8_t>(boost::any_cast<int16_t>(reg.GetValue()));
	  break;
	case kS32: return static_cast<int8_t>(boost::any_cast<int32_t>(reg.GetValue()));
	  break;
	case kS64: return static_cast<int8_t>(boost::any_cast<int64_t>(reg.GetValue()));
	  break;
	case kU8:
	case kB8: return static_cast<int8_t>(boost::any_cast<uint8_t>(reg.GetValue()));
	  break;
	case kU16:
	case kB16: return static_cast<int8_t>(boost::any_cast<uint16_t>(reg.GetValue()));
	  break;
	case kU32:
	case kB32: return static_cast<int8_t>(boost::any_cast<uint32_t>(reg.GetValue()));
	  break;
	case kU64:
	case kB64: return static_cast<int8_t>(boost::any_cast<uint64_t>(reg.GetValue()));
	  break;
	case kPred: return static_cast<int8_t>(boost::any_cast<bool>(reg.GetValue()));
	  break;
	default: std::cerr << "Wrong conversion to int8_t\n";
  }
  exit(-1);
}

int16_t Iss::CastWrapperS16(const PtxRegister &reg) {
  switch (reg.GetType()) {
	case kS8: return static_cast<int16_t>(boost::any_cast<int8_t>(reg.GetValue()));
	  break;
	case kS16: return boost::any_cast<int16_t>(reg.GetValue());
	  break;
	case kS32: return static_cast<int16_t>(boost::any_cast<int32_t>(reg.GetValue()));
	  break;
	case kS64: return static_cast<int16_t>(boost::any_cast<int64_t>(reg.GetValue()));
	  break;
	case kU8:
	case kB8: return static_cast<int16_t>(boost::any_cast<uint8_t>(reg.GetValue()));
	  break;
	case kU16:
	case kB16: return static_cast<int16_t>(boost::any_cast<uint16_t>(reg.GetValue()));
	  break;
	case kU32:
	case kB32: return static_cast<int16_t>(boost::any_cast<uint32_t>(reg.GetValue()));
	  break;
	case kU64:
	case kB64: return static_cast<int16_t>(boost::any_cast<uint64_t>(reg.GetValue()));
	  break;
	case kPred: return static_cast<int16_t>(boost::any_cast<bool>(reg.GetValue()));
	  break;
	default: std::cerr << "Wrong conversion to int16_t\n";
  }
  exit(-1);
}

int32_t Iss::CastWrapperS32(const PtxRegister &reg) {
  switch (reg.GetType()) {
	case kS8: return static_cast<int32_t>(boost::any_cast<int8_t>(reg.GetValue()));
	  break;
	case kS16: return static_cast<int32_t>(boost::any_cast<int16_t>(reg.GetValue()));
	  break;
	case kS32: return boost::any_cast<int32_t>(reg.GetValue());
	  break;
	case kS64: return static_cast<int32_t>(boost::any_cast<int64_t>(reg.GetValue()));
	  break;
	case kU8:
	case kB8: return static_cast<int32_t>(boost::any_cast<uint8_t>(reg.GetValue()));
	  break;
	case kU16:
	case kB16: return static_cast<int32_t>(boost::any_cast<uint16_t>(reg.GetValue()));
	  break;
	case kU32:
	case kB32: return static_cast<int32_t>(boost::any_cast<uint32_t>(reg.GetValue()));
	  break;
	case kU64:
	case kB64: return static_cast<int32_t>(boost::any_cast<uint64_t>(reg.GetValue()));
	  break;
	case kPred: return static_cast<int32_t>(boost::any_cast<bool>(reg.GetValue()));
	  break;
	default: std::cerr << "Wrong conversion to int32_t\n";
  }
  exit(-1);
}

int64_t Iss::CastWrapperS64(const PtxRegister &reg) {
  switch (reg.GetType()) {
	case kS8: return static_cast<int64_t>(boost::any_cast<int8_t>(reg.GetValue()));
	  break;
	case kS16: return static_cast<int64_t>(boost::any_cast<int16_t>(reg.GetValue()));
	  break;
	case kS32: return static_cast<int64_t>(boost::any_cast<int32_t>(reg.GetValue()));
	  break;
	case kS64: return boost::any_cast<int64_t>(reg.GetValue());
	  break;
	case kU8:
	case kB8: return static_cast<int64_t>(boost::any_cast<uint8_t>(reg.GetValue()));
	  break;
	case kU16:
	case kB16: return static_cast<int64_t>(boost::any_cast<uint16_t>(reg.GetValue()));
	  break;
	case kU32:
	case kB32: return static_cast<int64_t>(boost::any_cast<uint32_t>(reg.GetValue()));
	  break;
	case kU64:
	case kB64: return static_cast<int64_t>(boost::any_cast<uint64_t>(reg.GetValue()));
	  break;
	case kPred: return static_cast<int64_t>(boost::any_cast<bool>(reg.GetValue()));
	  break;
	default: std::cerr << "Wrong conversion to int64_t\n";
  }
  exit(-1);
}

uint8_t Iss::CastWrapperU8(const PtxRegister &reg) {
  switch (reg.GetType()) {
	case kS8: return static_cast<uint8_t>(boost::any_cast<int8_t>(reg.GetValue()));
	  break;
	case kS16: return static_cast<uint8_t>(boost::any_cast<int16_t>(reg.GetValue()));
	  break;
	case kS32: return static_cast<uint8_t>(boost::any_cast<int32_t>(reg.GetValue()));
	  break;
	case kS64: return static_cast<uint8_t>(boost::any_cast<int64_t>(reg.GetValue()));
	  break;
	case kU8:
	case kB8: return boost::any_cast<uint8_t>(reg.GetValue());
	  break;
	case kU16:
	case kB16: return static_cast<uint8_t>(boost::any_cast<uint16_t>(reg.GetValue()));
	  break;
	case kU32:
	case kB32: return static_cast<uint8_t>(boost::any_cast<uint32_t>(reg.GetValue()));
	  break;
	case kU64:
	case kB64: return static_cast<uint8_t>(boost::any_cast<uint64_t>(reg.GetValue()));
	  break;
	case kPred: return static_cast<uint8_t>(boost::any_cast<bool>(reg.GetValue()));
	  break;
	default: std::cerr << "Wrong conversion to uint8_t\n";
  }
  exit(-1);
}

uint16_t Iss::CastWrapperUB16(const PtxRegister &reg) {
  switch (reg.GetType()) {
	case kS8: return static_cast<uint16_t>(boost::any_cast<int8_t>(reg.GetValue()));
	  break;
	case kS16: return static_cast<uint16_t>(boost::any_cast<int16_t>(reg.GetValue()));
	  break;
	case kS32: return static_cast<uint16_t>(boost::any_cast<int32_t>(reg.GetValue()));
	  break;
	case kS64: return static_cast<uint16_t>(boost::any_cast<int64_t>(reg.GetValue()));
	  break;
	case kU8:
	case kB8: return static_cast<uint16_t>(boost::any_cast<uint8_t>(reg.GetValue()));
	  break;
	case kU16:
	case kB16: return boost::any_cast<uint16_t>(reg.GetValue());
	  break;
	case kU32:
	case kB32: return static_cast<uint16_t>(boost::any_cast<uint32_t>(reg.GetValue()));
	  break;
	case kU64:
	case kB64: return static_cast<uint16_t>(boost::any_cast<uint64_t>(reg.GetValue()));
	  break;
	case kPred: return static_cast<uint16_t>(boost::any_cast<bool>(reg.GetValue()));
	  break;
	default: std::cerr << "Wrong conversion to uint16_t\n";
  }
  exit(-1);
}

uint32_t Iss::CastWrapperUB32(const PtxRegister &reg) {
  switch (reg.GetType()) {
	case kS8: return static_cast<uint32_t>(boost::any_cast<int8_t>(reg.GetValue()));
	  break;
	case kS16: return static_cast<uint32_t>(boost::any_cast<int16_t>(reg.GetValue()));
	  break;
	case kS32: return static_cast<uint32_t>(boost::any_cast<int32_t>(reg.GetValue()));
	  break;
	case kS64: return static_cast<uint32_t>(boost::any_cast<int64_t>(reg.GetValue()));
	  break;
	case kU8:
	case kB8: return static_cast<uint32_t>(boost::any_cast<uint8_t>(reg.GetValue()));
	  break;
	case kU16:
	case kB16: return static_cast<uint32_t>(boost::any_cast<uint16_t>(reg.GetValue()));
	  break;
	case kU32:
	case kB32: return boost::any_cast<uint32_t>(reg.GetValue());
	  break;
	case kU64:
	case kB64: return static_cast<uint32_t>(boost::any_cast<uint64_t>(reg.GetValue()));
	  break;
	case kPred: return static_cast<uint32_t>(boost::any_cast<bool>(reg.GetValue()));
	  break;
	default: std::cerr << "Wrong conversion to uint32_t\n";
  }
  exit(-1);
}

uint64_t Iss::CastWrapperUB64(const PtxRegister &reg) {
  switch (reg.GetType()) {
	case kS8: return static_cast<uint64_t>(boost::any_cast<int8_t>(reg.GetValue()));
	  break;
	case kS16: return static_cast<uint64_t>(boost::any_cast<int16_t>(reg.GetValue()));
	  break;
	case kS32: return static_cast<uint64_t>(boost::any_cast<int32_t>(reg.GetValue()));
	  break;
	case kS64: return static_cast<uint64_t>(boost::any_cast<int64_t>(reg.GetValue()));
	  break;
	case kU8:
	case kB8: return static_cast<uint64_t>(boost::any_cast<uint8_t>(reg.GetValue()));
	  break;
	case kU16:
	case kB16: return static_cast<uint64_t>(boost::any_cast<uint16_t>(reg.GetValue()));
	  break;
	case kU32:
	case kB32: return static_cast<uint64_t>(boost::any_cast<uint32_t>(reg.GetValue()));
	  break;
	case kU64:
	case kB64: return boost::any_cast<uint64_t>(reg.GetValue());
	  break;
	case kPred: return static_cast<uint64_t>(boost::any_cast<bool>(reg.GetValue()));
	  break;
	default: std::cerr << "Wrong conversion to uint64_t\n";
  }
  exit(-1);
}

bool Iss::CastWrapperPred(const PtxRegister &reg) {
  switch (reg.GetType()) {
	case kS8: return static_cast<bool>(boost::any_cast<int8_t>(reg.GetValue()));
	  break;
	case kS16: return static_cast<bool>(boost::any_cast<int16_t>(reg.GetValue()));
	  break;
	case kS32: return static_cast<bool>(boost::any_cast<int32_t>(reg.GetValue()));
	  break;
	case kS64: return static_cast<bool>(boost::any_cast<int64_t>(reg.GetValue()));
	  break;
	case kU8:
	case kB8: return static_cast<bool>(boost::any_cast<uint8_t>(reg.GetValue()));
	  break;
	case kU16:
	case kB16: return static_cast<bool>(boost::any_cast<uint16_t>(reg.GetValue()));
	  break;
	case kU32:
	case kB32: return static_cast<bool>(boost::any_cast<uint32_t>(reg.GetValue()));
	  break;
	case kU64:
	case kB64: return static_cast<bool>(boost::any_cast<uint64_t>(reg.GetValue()));
	  break;
	case kPred: return boost::any_cast<bool>(reg.GetValue());
	  break;
	default: std::cerr << "Wrong conversion to uint64_t\n";
  }
  exit(-1);
}

std::map<std::string, PtxRegister> &Iss::Execute(const std::set<PtxInstruction> &instructions,
												 std::map<std::string, PtxRegister> &regs) {

  for (const PtxInstruction &i : instructions) {
	std::cout << "\tStarting to Execute: " << i.GetRawLine() << "\n";

	for (const auto &r : i.GetSrcRegister()) {
	  if (r[0] != '%') {
		  if (r[0] == '[') {
			size_t pos_plus = r.find('+');
			size_t pos_minus = r.find('-');
			if (pos_plus != std::string::npos) {
			  std::cout << "Reg: " << r.substr(1, pos_plus-1) << " Offset (+): " << r.substr(pos_plus+1, r.size()-pos_plus-2) << "\n";
			} else if (pos_minus != std::string::npos) {
			  std::cout << "Reg: " << r.substr(1, pos_minus-1) << " Offset (-): " << r.substr(pos_minus+1, r.size()-pos_minus-2) << "\n";
			} else {
			  std::cout << "Reg: " << r.substr(1,r.size()-2) << "\n";
			}
		  } else {
			regs[r] = PtxRegister(kU64, static_cast<uint64_t>(std::stoi(r)));
		  }
	  }
	}

	switch (i.GetInstructionType()) {
	  case kU8: U8Iss(i, regs);
		break;
	  case kU16:
	  case kB16: UB16Iss(i, regs);
		break;
	  case kU32:
	  case kB32: UB32Iss(i, regs);
		break;
	  case kU64:
	  case kB64: UB64Iss(i, regs);
		break;
	  case kS8: S8Iss(i, regs);
		break;
	  case kS16: S16Iss(i, regs);
		break;
	  case kS32: S32Iss(i, regs);
		break;
	  case kS64: S64Iss(i, regs);
		break;
	  case kPred: PredIss(i, regs);
		break;
	  case kNoType: std::cout << "Instruction has no type: " << i.GetRawLine() << "\n";
		break;
	  default: std::cout << "No Iss for type: " << i.GetInstructionType() << "\n";
	}
  }

  return regs;
}

std::map<std::string, PtxRegister> &Iss::UB16Iss(const PtxInstruction &i,
												 std::map<std::string, PtxRegister> &regs) {
  uint16_t src0;
  uint16_t src1;
  uint16_t src2;
  uint16_t dst;
  uint32_t double_size_dst;

  switch (i.GetInstructionKeyword()) {
	// Integer Arithmetic Instructions
	case kAdd: src0 = CastWrapperUB16(regs[i.GetSrcRegister()[0]]);
	  src1 = CastWrapperUB16(regs[i.GetSrcRegister()[1]]);

	  dst = src0 + src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  regs[i.GetDstRegister()].SetType(kU16);
	  break;
	case kSub: src0 = CastWrapperUB16(regs[i.GetSrcRegister()[0]]);
	  src1 = CastWrapperUB16(regs[i.GetSrcRegister()[1]]);

	  dst = src0 - src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  regs[i.GetDstRegister()].SetType(kU16);
	  break;
	case kMul: src0 = CastWrapperUB16(regs[i.GetSrcRegister()[0]]);
	  /*switch (regs[i.GetSrcRegister()[1]].GetType()) {
		case kS32:
		  src1 = boost::any_cast<int32_t>(regs[i.GetSrcRegister()[1]].GetValue());
		  break;
		case kU32: case kB32:
		  src1 = static_cast<uint16_t>(boost::any_cast<uint32_t>(regs[i.GetSrcRegister()[1]].GetValue()));
		  break;
		default:
		  std::cerr << "Wrong Type S32Iss, kMul, second Arg - Type: " << regs[i.GetSrcRegister()[1]].GetType() << "\n";
	  }*/
	  src1 = CastWrapperUB16(regs[i.GetSrcRegister()[1]]);

	  double_size_dst = static_cast<uint32_t>(src0) * static_cast<uint32_t>(src1);
	  if (i.GetModifier()[0] == "hi") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint16_t>(double_size_dst >> 16));
		regs[i.GetDstRegister()].SetType(kU16);
	  } else if (i.GetModifier()[0] == "lo") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint16_t>(double_size_dst & 65535));
		regs[i.GetDstRegister()].SetType(kU16);
	  } else if (i.GetModifier()[0] == "wide") {
		regs[i.GetDstRegister()].SetValue(double_size_dst);
		regs[i.GetDstRegister()].SetType(kU32);
	  } else {
		std::cerr << "Instruction has no valid modifier \"" << i.GetRawLine() << "\"\n";
	  }
	  break;
	case kMad: src0 = CastWrapperUB16(regs[i.GetSrcRegister()[0]]);
	  src1 = CastWrapperUB16(regs[i.GetSrcRegister()[1]]);
	  src2 = CastWrapperUB16(regs[i.GetSrcRegister()[2]]);

	  double_size_dst = static_cast<uint32_t>(src0) * static_cast<uint32_t>(src1);
	  if (i.GetModifier()[0] == "hi") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint16_t>(double_size_dst >> 16) + src2);
		regs[i.GetDstRegister()].SetType(kU16);
	  } else if (i.GetModifier()[0] == "lo") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint16_t>(double_size_dst & 65535) + src2);
		regs[i.GetDstRegister()].SetType(kU16);
	  } else if (i.GetModifier()[0] == "wide") {
		regs[i.GetDstRegister()].SetValue(double_size_dst + src2);
		regs[i.GetDstRegister()].SetType(kU32);
	  } else {
		std::cerr << "Instruction has no valid modifier \"" << i.GetRawLine() << "\"\n";
	  }
	  break;
	case kSad: src0 = CastWrapperUB16(regs[i.GetSrcRegister()[0]]);
	  src1 = CastWrapperUB16(regs[i.GetSrcRegister()[1]]);
	  src2 = CastWrapperUB16(regs[i.GetSrcRegister()[2]]);

	  dst = (src0 < src1 ? src1 - src0 : src0 - src1) + src2;
	  regs[i.GetDstRegister()].SetValue(dst);
	  regs[i.GetDstRegister()].SetType(kU16);
	  break;
	case kDiv: src0 = CastWrapperUB16(regs[i.GetSrcRegister()[0]]);
	  src1 = CastWrapperUB16(regs[i.GetSrcRegister()[1]]);

	  dst = src0 / src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  regs[i.GetDstRegister()].SetType(kU16);
	  break;
	case kRem: src0 = CastWrapperUB16(regs[i.GetSrcRegister()[0]]);
	  src1 = CastWrapperUB16(regs[i.GetSrcRegister()[1]]);

	  dst = src0 % src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  regs[i.GetDstRegister()].SetType(kU16);
	  break;
	case kMin: src0 = CastWrapperUB16(regs[i.GetSrcRegister()[0]]);
	  src1 = CastWrapperUB16(regs[i.GetSrcRegister()[1]]);

	  dst = src0 < src1 ? src0 : src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  regs[i.GetDstRegister()].SetType(kU16);
	  break;
	case kMax: src0 = CastWrapperUB16(regs[i.GetSrcRegister()[0]]);
	  src1 = CastWrapperUB16(regs[i.GetSrcRegister()[1]]);

	  dst = src0 > src1 ? src0 : src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  regs[i.GetDstRegister()].SetType(kU16);
	  break;
	  // Data Movement and Conversion Instructions
	  // ...
	case kCvt: src0 = CastWrapperUB16(regs[i.GetSrcRegister()[0]]);

	  if (i.GetModifier()[i.GetModifier().size() - 2] == "u8") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint8_t>(src0));
		regs[i.GetDstRegister()].SetType(kU8);
	  } else if (i.GetModifier()[i.GetModifier().size() - 2] == "u16") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint16_t>(src0));
		regs[i.GetDstRegister()].SetType(kU16);
	  } else if (i.GetModifier()[i.GetModifier().size() - 2] == "u32") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint32_t>(src0));
		regs[i.GetDstRegister()].SetType(kU32);
	  } else if (i.GetModifier()[i.GetModifier().size() - 2] == "u64") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint64_t>(src0));
		regs[i.GetDstRegister()].SetType(kU64);
	  } else if (i.GetModifier()[i.GetModifier().size() - 2] == "s8") {
		regs[i.GetDstRegister()].SetValue(static_cast<int8_t>(src0));
		regs[i.GetDstRegister()].SetType(kS8);
	  } else if (i.GetModifier()[i.GetModifier().size() - 2] == "s16") {
		regs[i.GetDstRegister()].SetValue(static_cast<int16_t>(src0));
		regs[i.GetDstRegister()].SetType(kS16);
	  } else if (i.GetModifier()[i.GetModifier().size() - 2] == "s32") {
		regs[i.GetDstRegister()].SetValue(static_cast<int32_t>(src0));
		regs[i.GetDstRegister()].SetType(kS32);
	  } else if (i.GetModifier()[i.GetModifier().size() - 2] == "s64") {
		regs[i.GetDstRegister()].SetValue(static_cast<int64_t>(src0));
		regs[i.GetDstRegister()].SetType(kS64);
	  } else {
		std::cerr << "Conversion from u16 to " << i.GetModifier()[i.GetModifier().size() - 2] << " not supported yet\n";
	  }
	  /*} else if (i.GetModifier()[i.GetModifier().size()-2] == "f16") {
		regs[i.GetDstRegister()].SetValue(static_cast<float>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "f32") {
		regs[i.GetDstRegister()].SetValue(static_cast<float>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "f64") {
		regs[i.GetDstRegister()].SetValue(static_cast<float>(src0));
	  }*/
	  break;
	  // Logic and Shift Instructions
	case kAnd: src0 = CastWrapperUB16(regs[i.GetSrcRegister()[0]]);
	  src1 = CastWrapperUB16(regs[i.GetSrcRegister()[1]]);

	  dst = src0 & src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  regs[i.GetDstRegister()].SetType(kU16);
	  break;
	  // ...
	case kOr: src0 = CastWrapperUB16(regs[i.GetSrcRegister()[0]]);
	  src1 = CastWrapperUB16(regs[i.GetSrcRegister()[1]]);

	  dst = src0 | src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  regs[i.GetDstRegister()].SetType(kU16);
	  break;
	case kShl: src0 = CastWrapperUB16(regs[i.GetSrcRegister()[0]]);
	  double_size_dst = CastWrapperUB16(regs[i.GetSrcRegister()[1]]);

	  dst = src0 << double_size_dst;
	  regs[i.GetDstRegister()].SetValue(dst);
	  regs[i.GetDstRegister()].SetType(kU16);
	  break;
	case kShr: src0 = CastWrapperUB16(regs[i.GetSrcRegister()[0]]);
	  double_size_dst = CastWrapperUB32(regs[i.GetSrcRegister()[1]]);

	  dst = src0 >> double_size_dst;
	  regs[i.GetDstRegister()].SetValue(dst);
	  regs[i.GetDstRegister()].SetType(kU16);
	  break;
	default: std::cerr << "\033[31mInstruction not implemented: \"" << i.GetRawLine() << "\"\033[0m\n";
  }

  return regs;
}

std::map<std::string, PtxRegister> &Iss::UB32Iss(const PtxInstruction &i,
												 std::map<std::string, PtxRegister> &regs) {
  uint32_t src0;
  uint32_t src1;
  uint32_t src2;
  uint32_t dst;

  uint64_t double_size_dst;
  bool pred;

  switch (i.GetInstructionKeyword()) {
	// Integer Arithmetic Instructions
	case kAdd: src0 = CastWrapperUB32(regs[i.GetSrcRegister()[0]]);
	  src1 = CastWrapperUB32(regs[i.GetSrcRegister()[1]]);

	  dst = src0 + src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  regs[i.GetDstRegister()].SetType(kU32);
	  break;
	case kSub: src0 = CastWrapperUB32(regs[i.GetSrcRegister()[0]]);
	  src1 = CastWrapperUB32(regs[i.GetSrcRegister()[1]]);

	  dst = src0 - src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  regs[i.GetDstRegister()].SetType(kU32);
	  break;
	case kMul: src0 = CastWrapperUB32(regs[i.GetSrcRegister()[0]]);
	  src1 = CastWrapperUB32(regs[i.GetSrcRegister()[1]]);

	  double_size_dst = static_cast<uint64_t>(src0) * static_cast<uint64_t>(src1);
	  if (i.GetModifier()[0] == "hi") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint32_t>(double_size_dst >> 32));
		regs[i.GetDstRegister()].SetType(kU32);
	  } else if (i.GetModifier()[0] == "lo") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint32_t>(double_size_dst & 4294967295));
		regs[i.GetDstRegister()].SetType(kU32);
	  } else if (i.GetModifier()[0] == "wide") {
		regs[i.GetDstRegister()].SetValue(double_size_dst);
		regs[i.GetDstRegister()].SetType(kU64);
	  } else {
		std::cerr << "Instruction has no valid modifier \"" << i.GetRawLine() << "\"\n";
	  }
	  break;
	case kMad: src0 = CastWrapperUB32(regs[i.GetSrcRegister()[0]]);
	  src1 = CastWrapperUB32(regs[i.GetSrcRegister()[1]]);
	  src2 = CastWrapperUB32(regs[i.GetSrcRegister()[2]]);

	  double_size_dst = static_cast<uint64_t>(src0) * static_cast<uint64_t>(src1);
	  if (i.GetModifier()[0] == "hi") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint32_t>(double_size_dst >> 32) + src2);
		regs[i.GetDstRegister()].SetType(kU32);
	  } else if (i.GetModifier()[0] == "lo") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint32_t>(double_size_dst & 4294967295) + src2);
		regs[i.GetDstRegister()].SetType(kU32);
	  } else if (i.GetModifier()[0] == "wide") {
		regs[i.GetDstRegister()].SetValue(double_size_dst + src2);
		regs[i.GetDstRegister()].SetType(kU64);
	  } else {
		std::cerr << "Instruction has no valid modifier \"" << i.GetRawLine() << "\"\n";
	  }
	  break;
	case kMul24: src0 = CastWrapperUB32(regs[i.GetSrcRegister()[0]]);
	  src1 = CastWrapperUB32(regs[i.GetSrcRegister()[1]]);

	  double_size_dst = static_cast<uint64_t>(src0) * static_cast<uint64_t>(src1);
	  if (i.GetModifier()[0] == "hi") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint32_t>((double_size_dst >> 16) & 4294967295));
		regs[i.GetDstRegister()].SetType(kU32);
	  } else if (i.GetModifier()[0] == "lo") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint32_t>(double_size_dst & 4294967295));
		regs[i.GetDstRegister()].SetType(kU32);
	  } else {
		std::cerr << "Instruction has no valid modifier \"" << i.GetRawLine() << "\"\n";
	  }
	  break;
	case kMad24: src0 = CastWrapperUB32(regs[i.GetSrcRegister()[0]]);
	  src1 = CastWrapperUB32(regs[i.GetSrcRegister()[1]]);
	  src2 = CastWrapperUB32(regs[i.GetSrcRegister()[2]]);

	  double_size_dst = static_cast<uint64_t>(src0) * static_cast<uint64_t>(src1);
	  if (i.GetModifier()[0] == "hi") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint32_t>((double_size_dst >> 16) & 4294967295) + src2);
		regs[i.GetDstRegister()].SetType(kU32);
	  } else if (i.GetModifier()[0] == "lo") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint32_t>(double_size_dst & 4294967295) + src2);
		regs[i.GetDstRegister()].SetType(kU32);
	  } else {
		std::cerr << "Instruction has no valid modifier \"" << i.GetRawLine() << "\"\n";
	  }
	  break;
	case kSad: src0 = CastWrapperUB32(regs[i.GetSrcRegister()[0]]);
	  src1 = CastWrapperUB32(regs[i.GetSrcRegister()[1]]);
	  src2 = CastWrapperUB32(regs[i.GetSrcRegister()[2]]);

	  dst = (src0 < src1 ? src1 - src0 : src0 - src1) + src2;
	  regs[i.GetDstRegister()].SetValue(dst);
	  regs[i.GetDstRegister()].SetType(kU32);
	  break;
	case kDiv: src0 = CastWrapperUB32(regs[i.GetSrcRegister()[0]]);
	  src1 = CastWrapperUB32(regs[i.GetSrcRegister()[1]]);

	  dst = src0 / src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  regs[i.GetDstRegister()].SetType(kU32);
	  break;
	case kRem: src0 = CastWrapperUB32(regs[i.GetSrcRegister()[0]]);
	  src1 = CastWrapperUB32(regs[i.GetSrcRegister()[1]]);

	  dst = src0 % src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  regs[i.GetDstRegister()].SetType(kU32);
	  break;
	case kMin: src0 = CastWrapperUB32(regs[i.GetSrcRegister()[0]]);
	  src1 = CastWrapperUB32(regs[i.GetSrcRegister()[1]]);

	  dst = src0 < src1 ? src0 : src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  regs[i.GetDstRegister()].SetType(kU32);
	  break;
	case kMax: src0 = CastWrapperUB32(regs[i.GetSrcRegister()[0]]);
	  src1 = CastWrapperUB32(regs[i.GetSrcRegister()[1]]);

	  dst = src0 > src1 ? src0 : src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  regs[i.GetDstRegister()].SetType(kU32);
	  break;
	case kBfind:
	  //TODO: shiftamt
	  src0 = CastWrapperUB32(regs[i.GetSrcRegister()[0]]);

	  dst = 4294967295;
	  for (int j = 31; j > -1; j--) {
		if ((src0 >> j) & 1) {
		  dst = j;
		  break;
		}
	  }
	  regs[i.GetDstRegister()].SetValue(dst);
	  regs[i.GetDstRegister()].SetType(kU32);
	  break;
	  // Comparison and Selection Instructions
	  // ..
	case kSetp: src0 = CastWrapperUB32(regs[i.GetSrcRegister()[0]]);
	  src1 = CastWrapperUB32(regs[i.GetSrcRegister()[1]]);

	  // TODO: Missing
	  if (i.GetModifier()[0] == "lt") {
		pred = src0 < src1;
	  } else if (i.GetModifier()[0] == "eq") {
		pred = src0 == src1;
      } else if (i.GetModifier()[0] == "gt") {
        pred = src0 > src1;
      }
	  regs[i.GetDstRegister()].SetValue(pred);
	  regs[i.GetDstRegister()].SetType(kPred);
	  break;
	  // Data Movement and Conversion Instructions
	  // ...
	case kMov: src0 = CastWrapperUB32(regs[i.GetSrcRegister()[0]]);

	  dst = src0;
	  regs[i.GetDstRegister()].SetValue(dst);
	  regs[i.GetDstRegister()].SetType(kU32);
	  break;
	case kCvt: src0 = CastWrapperUB32(regs[i.GetSrcRegister()[0]]);

	  if (i.GetModifier()[i.GetModifier().size() - 2] == "u8") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint8_t>(src0));
		regs[i.GetDstRegister()].SetType(kU8);
	  } else if (i.GetModifier()[i.GetModifier().size() - 2] == "u16") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint16_t>(src0));
		regs[i.GetDstRegister()].SetType(kU16);
	  } else if (i.GetModifier()[i.GetModifier().size() - 2] == "u32") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint32_t>(src0));
		regs[i.GetDstRegister()].SetType(kU32);
	  } else if (i.GetModifier()[i.GetModifier().size() - 2] == "u64") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint64_t>(src0));
		regs[i.GetDstRegister()].SetType(kU64);
	  } else if (i.GetModifier()[i.GetModifier().size() - 2] == "s8") {
		regs[i.GetDstRegister()].SetValue(static_cast<int8_t>(src0));
		regs[i.GetDstRegister()].SetType(kS8);
	  } else if (i.GetModifier()[i.GetModifier().size() - 2] == "s16") {
		regs[i.GetDstRegister()].SetValue(static_cast<int16_t>(src0));
		regs[i.GetDstRegister()].SetType(kS16);
	  } else if (i.GetModifier()[i.GetModifier().size() - 2] == "s32") {
		regs[i.GetDstRegister()].SetValue(static_cast<int32_t>(src0));
		regs[i.GetDstRegister()].SetType(kS32);
	  } else if (i.GetModifier()[i.GetModifier().size() - 2] == "s64") {
		regs[i.GetDstRegister()].SetValue(static_cast<int64_t>(src0));
		regs[i.GetDstRegister()].SetType(kS64);
	  } else {
		std::cerr << "Conversion from u32 to " << i.GetModifier()[i.GetModifier().size() - 2] << " not supported yet\n";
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
	  // Integer Arithmetic Instructions
	case kPopc: src0 = CastWrapperUB32(regs[i.GetSrcRegister()[0]]);

	  dst = 0;
	  for (int pos = 31; pos > -1; pos--) {
		if ((src0 >> pos) & 1) {
		  ++dst;
		}
	  }
	  regs[i.GetDstRegister()].SetValue(dst);
	  regs[i.GetDstRegister()].SetType(kU32);
	  break;
	case kClz: src0 = CastWrapperUB32(regs[i.GetSrcRegister()[0]]);

	  dst = 0;
	  for (int pos = 31; pos > -1 && !(src0 >> pos); pos--) {
		++dst;
	  }
	  regs[i.GetDstRegister()].SetValue(dst);
	  regs[i.GetDstRegister()].SetType(kU32);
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
	case kAnd: src0 = CastWrapperUB32(regs[i.GetSrcRegister()[0]]);
	  src1 = CastWrapperUB32(regs[i.GetSrcRegister()[1]]);

	  dst = src0 & src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  regs[i.GetDstRegister()].SetType(kU32);
	  break;
	  // ...
	case kOr: src0 = CastWrapperUB32(regs[i.GetSrcRegister()[0]]);
	  src1 = CastWrapperUB32(regs[i.GetSrcRegister()[1]]);

	  dst = src0 | src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  regs[i.GetDstRegister()].SetType(kU32);
	  break;
	case kShl: src0 = CastWrapperUB32(regs[i.GetSrcRegister()[0]]);
	  src1 = CastWrapperUB32(regs[i.GetSrcRegister()[1]]);

	  dst = src0 << src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  regs[i.GetDstRegister()].SetType(kU32);
	  break;
	case kShr: src0 = CastWrapperUB32(regs[i.GetSrcRegister()[0]]);
	  src1 = CastWrapperUB32(regs[i.GetSrcRegister()[1]]);

	  dst = src0 >> src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  regs[i.GetDstRegister()].SetType(kU32);
	  break;
	default: std::cerr << "\033[31mInstruction not implemented: \"" << i.GetRawLine() << "\"\033[0m\n";
  }

  return regs;
}

std::map<std::string, PtxRegister> &Iss::UB64Iss(const PtxInstruction &i,
												 std::map<std::string, PtxRegister> &regs) {
  uint64_t src0;
  uint64_t src1;
  uint64_t src2;
  uint64_t dst;
  uint32_t dst_32;
  __uint128_t double_size_dst;

  switch (i.GetInstructionKeyword()) {
	// Integer Arithmetic Instructions
	case kAdd: src0 = CastWrapperUB64(regs[i.GetSrcRegister()[0]]);
	  src1 = CastWrapperUB64(regs[i.GetSrcRegister()[1]]);

	  dst = src0 + src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  regs[i.GetDstRegister()].SetType(kU64);
	  break;
	case kSub: src0 = CastWrapperUB64(regs[i.GetSrcRegister()[0]]);
	  src1 = CastWrapperUB64(regs[i.GetSrcRegister()[1]]);

	  dst = src0 - src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  regs[i.GetDstRegister()].SetType(kU64);
	  break;
	case kMul: src0 = CastWrapperUB64(regs[i.GetSrcRegister()[0]]);
	  src1 = CastWrapperUB64(regs[i.GetSrcRegister()[1]]);

	  double_size_dst = static_cast<__uint128_t>(src0) * static_cast<__uint128_t>(src1);
	  if (i.GetModifier()[0] == "hi") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint64_t>(double_size_dst >> 64));
		regs[i.GetDstRegister()].SetType(kU64);
	  } else if (i.GetModifier()[0] == "lo") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint64_t>(double_size_dst & 18446744073709551615ULL));
		regs[i.GetDstRegister()].SetType(kU64);
	  } else {
		std::cerr << "Instruction has no valid modifier \"" << i.GetRawLine() << "\"\n";
	  }
	  break;
	case kMad: src0 = CastWrapperUB64(regs[i.GetSrcRegister()[0]]);
	  src1 = CastWrapperUB64(regs[i.GetSrcRegister()[1]]);
	  src2 = CastWrapperUB64(regs[i.GetSrcRegister()[2]]);

	  double_size_dst = static_cast<__uint128_t>(src0) * static_cast<__uint128_t>(src1);
	  if (i.GetModifier()[0] == "hi") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint64_t>(double_size_dst >> 64) + src2);
		regs[i.GetDstRegister()].SetType(kU64);
	  } else if (i.GetModifier()[0] == "lo") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint64_t>(double_size_dst & 18446744073709551615ULL) + src2);
		regs[i.GetDstRegister()].SetType(kU64);
	  } else {
		std::cerr << "Instruction has no valid modifier \"" << i.GetRawLine() << "\"\n";
	  }
	  break;
	case kSad: src0 = CastWrapperUB64(regs[i.GetSrcRegister()[0]]);
	  src1 = CastWrapperUB64(regs[i.GetSrcRegister()[1]]);
	  src2 = CastWrapperUB64(regs[i.GetSrcRegister()[2]]);

	  dst = (src0 < src1 ? src1 - src0 : src0 - src1) + src2;
	  regs[i.GetDstRegister()].SetValue(dst);
	  regs[i.GetDstRegister()].SetType(kU64);
	  break;
	case kDiv: src0 = CastWrapperUB64(regs[i.GetSrcRegister()[0]]);
	  src1 = CastWrapperUB64(regs[i.GetSrcRegister()[1]]);

	  dst = src0 / src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  regs[i.GetDstRegister()].SetType(kU64);
	  break;
	case kRem: src0 = CastWrapperUB64(regs[i.GetSrcRegister()[0]]);
	  src1 = CastWrapperUB64(regs[i.GetSrcRegister()[1]]);

	  dst = src0 % src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  regs[i.GetDstRegister()].SetType(kU64);
	  break;
	case kMin: src0 = CastWrapperUB64(regs[i.GetSrcRegister()[0]]);
	  src1 = CastWrapperUB64(regs[i.GetSrcRegister()[1]]);

	  dst = src0 < src1 ? src0 : src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  regs[i.GetDstRegister()].SetType(kU64);
	  break;
	case kMax: src0 = CastWrapperUB64(regs[i.GetSrcRegister()[0]]);
	  src1 = CastWrapperUB64(regs[i.GetSrcRegister()[1]]);

	  dst = src0 > src1 ? src0 : src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  regs[i.GetDstRegister()].SetType(kU64);
	  break;
	case kBfind:
	  //TODO: shiftamt
	  src0 = CastWrapperUB64(regs[i.GetSrcRegister()[0]]);

	  dst_32 = 4294967295;
	  for (int j = 63; j > -1; j--) {
		if ((src0 >> j) & 1) {
		  dst_32 = j;
		  break;
		}
	  }
	  regs[i.GetDstRegister()].SetValue(dst_32);
	  regs[i.GetDstRegister()].SetType(kU64);
	  break;
	  // Data Movement and Conversion Instructions
	  // ...
	case kCvt: src0 = CastWrapperUB64(regs[i.GetSrcRegister()[0]]);

	  if (i.GetModifier()[i.GetModifier().size() - 2] == "u8") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint8_t>(src0));
		regs[i.GetDstRegister()].SetType(kU8);
	  } else if (i.GetModifier()[i.GetModifier().size() - 2] == "u16") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint16_t>(src0));
		regs[i.GetDstRegister()].SetType(kU16);
	  } else if (i.GetModifier()[i.GetModifier().size() - 2] == "u32") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint32_t>(src0));
		regs[i.GetDstRegister()].SetType(kU32);
	  } else if (i.GetModifier()[i.GetModifier().size() - 2] == "u64") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint64_t>(src0));
		regs[i.GetDstRegister()].SetType(kU64);
	  } else if (i.GetModifier()[i.GetModifier().size() - 2] == "s8") {
		regs[i.GetDstRegister()].SetValue(static_cast<int8_t>(src0));
		regs[i.GetDstRegister()].SetType(kS8);
	  } else if (i.GetModifier()[i.GetModifier().size() - 2] == "s16") {
		regs[i.GetDstRegister()].SetValue(static_cast<int16_t>(src0));
		regs[i.GetDstRegister()].SetType(kS16);
	  } else if (i.GetModifier()[i.GetModifier().size() - 2] == "s32") {
		regs[i.GetDstRegister()].SetValue(static_cast<int32_t>(src0));
		regs[i.GetDstRegister()].SetType(kS32);
	  } else if (i.GetModifier()[i.GetModifier().size() - 2] == "s64") {
		regs[i.GetDstRegister()].SetValue(static_cast<int64_t>(src0));
		regs[i.GetDstRegister()].SetType(kS64);
	  } else {
		std::cerr << "Conversion from u64 to " << i.GetModifier()[i.GetModifier().size() - 2] << " not supported yet\n";
	  }
	  /*} else if (i.GetModifier()[i.GetModifier().size()-2] == "f16") {
		regs[i.GetDstRegister()].SetValue(static_cast<float>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "f32") {
		regs[i.GetDstRegister()].SetValue(static_cast<float>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "f64") {
		regs[i.GetDstRegister()].SetValue(static_cast<float>(src0));
	  }*/
	  break;
	  // Integer Arithmetic Instructions
	case kPopc: src0 = CastWrapperUB64(regs[i.GetSrcRegister()[0]]);

	  dst_32 = 0;
	  for (int pos = 63; pos > -1; pos--) {
		if ((src0 >> pos) & 1) {
		  ++dst_32;
		}
	  }
	  regs[i.GetDstRegister()].SetValue(dst_32);
	  regs[i.GetDstRegister()].SetType(kU32);
	  break;
	case kClz: src0 = CastWrapperUB64(regs[i.GetSrcRegister()[0]]);

	  dst_32 = 0;
	  for (int pos = 63; pos > -1 && !(src0 >> pos); pos--) {
		++dst_32;
	  }
	  regs[i.GetDstRegister()].SetValue(dst_32);
	  regs[i.GetDstRegister()].SetType(kU32);
	  break;
	  // Logic and Shift Instructions
	case kAnd: src0 = CastWrapperUB64(regs[i.GetSrcRegister()[0]]);
	  src1 = CastWrapperUB64(regs[i.GetSrcRegister()[1]]);

	  dst = src0 & src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  regs[i.GetDstRegister()].SetType(kU64);
	  break;
	  // ...
	case kOr: src0 = CastWrapperUB64(regs[i.GetSrcRegister()[0]]);
	  src1 = CastWrapperUB64(regs[i.GetSrcRegister()[1]]);

	  dst = src0 | src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  regs[i.GetDstRegister()].SetType(kU64);
	  break;
	case kShl: src0 = CastWrapperUB64(regs[i.GetSrcRegister()[0]]);
	  dst_32 = CastWrapperUB32(regs[i.GetSrcRegister()[1]]);

	  dst = src0 << dst_32;
	  regs[i.GetDstRegister()].SetValue(dst);
	  regs[i.GetDstRegister()].SetType(kU64);
	  break;
	case kShr: src0 = CastWrapperUB64(regs[i.GetSrcRegister()[0]]);
	  dst_32 = CastWrapperUB32(regs[i.GetSrcRegister()[1]]);

	  dst = src0 >> dst_32;
	  regs[i.GetDstRegister()].SetValue(dst);
	  regs[i.GetDstRegister()].SetType(kU64);
	  break;
	default: std::cerr << "\033[31mInstruction not implemented: \"" << i.GetRawLine() << "\"\033[0m\n";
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
	case kCvt: src0 = CastWrapperU8(regs[i.GetSrcRegister()[0]]);

	  if (i.GetModifier()[i.GetModifier().size() - 2] == "u8") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint8_t>(src0));
		regs[i.GetDstRegister()].SetType(kU8);
	  } else if (i.GetModifier()[i.GetModifier().size() - 2] == "u16") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint16_t>(src0));
		regs[i.GetDstRegister()].SetType(kU16);
	  } else if (i.GetModifier()[i.GetModifier().size() - 2] == "u32") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint32_t>(src0));
		regs[i.GetDstRegister()].SetType(kU32);
	  } else if (i.GetModifier()[i.GetModifier().size() - 2] == "u64") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint64_t>(src0));
		regs[i.GetDstRegister()].SetType(kU64);
	  } else if (i.GetModifier()[i.GetModifier().size() - 2] == "s8") {
		regs[i.GetDstRegister()].SetValue(static_cast<int8_t>(src0));
		regs[i.GetDstRegister()].SetType(kS8);
	  } else if (i.GetModifier()[i.GetModifier().size() - 2] == "s16") {
		regs[i.GetDstRegister()].SetValue(static_cast<int16_t>(src0));
		regs[i.GetDstRegister()].SetType(kS16);
	  } else if (i.GetModifier()[i.GetModifier().size() - 2] == "s32") {
		regs[i.GetDstRegister()].SetValue(static_cast<int32_t>(src0));
		regs[i.GetDstRegister()].SetType(kS32);
	  } else if (i.GetModifier()[i.GetModifier().size() - 2] == "s64") {
		regs[i.GetDstRegister()].SetValue(static_cast<int64_t>(src0));
		regs[i.GetDstRegister()].SetType(kS64);
	  } else {
		std::cerr << "Conversion from u8 to " << i.GetModifier()[i.GetModifier().size() - 2] << " not supported yet\n";
	  }
	  /*} else if (i.GetModifier()[i.GetModifier().size()-2] == "f16") {
		regs[i.GetDstRegister()].SetValue(static_cast<float>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "f32") {
		regs[i.GetDstRegister()].SetValue(static_cast<float>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "f64") {
		regs[i.GetDstRegister()].SetValue(static_cast<float>(src0));
	  }*/
	  break;
	default: std::cerr << "\033[31mInstruction not implemented: \"" << i.GetRawLine() << "\"\033[0m\n";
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
	case kCvt: src0 = CastWrapperS8(regs[i.GetSrcRegister()[0]]);

	  if (i.GetModifier()[i.GetModifier().size() - 2] == "u8") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint8_t>(src0));
		regs[i.GetDstRegister()].SetType(kU8);
	  } else if (i.GetModifier()[i.GetModifier().size() - 2] == "u16") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint16_t>(src0));
		regs[i.GetDstRegister()].SetType(kU16);
	  } else if (i.GetModifier()[i.GetModifier().size() - 2] == "u32") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint32_t>(src0));
		regs[i.GetDstRegister()].SetType(kU32);
	  } else if (i.GetModifier()[i.GetModifier().size() - 2] == "u64") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint64_t>(src0));
		regs[i.GetDstRegister()].SetType(kU64);
	  } else if (i.GetModifier()[i.GetModifier().size() - 2] == "s8") {
		regs[i.GetDstRegister()].SetValue(static_cast<int8_t>(src0));
		regs[i.GetDstRegister()].SetType(kS8);
	  } else if (i.GetModifier()[i.GetModifier().size() - 2] == "s16") {
		regs[i.GetDstRegister()].SetValue(static_cast<int16_t>(src0));
		regs[i.GetDstRegister()].SetType(kS16);
	  } else if (i.GetModifier()[i.GetModifier().size() - 2] == "s32") {
		regs[i.GetDstRegister()].SetValue(static_cast<int32_t>(src0));
		regs[i.GetDstRegister()].SetType(kS32);
	  } else if (i.GetModifier()[i.GetModifier().size() - 2] == "s64") {
		regs[i.GetDstRegister()].SetValue(static_cast<int64_t>(src0));
		regs[i.GetDstRegister()].SetType(kS64);
	  } else {
		std::cerr << "Conversion from s8 to " << i.GetModifier()[i.GetModifier().size() - 2] << " not supported yet\n";
	  }
	  /*} else if (i.GetModifier()[i.GetModifier().size()-2] == "f16") {
		regs[i.GetDstRegister()].SetValue(static_cast<float>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "f32") {
		regs[i.GetDstRegister()].SetValue(static_cast<float>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "f64") {
		regs[i.GetDstRegister()].SetValue(static_cast<float>(src0));
	  }*/
	  break;
	default: std::cerr << "\033[31mInstruction not implemented: \"" << i.GetRawLine() << "\"\033[0m\n";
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
	case kAdd: src0 = CastWrapperS16(regs[i.GetSrcRegister()[0]]);
	  src1 = CastWrapperS16(regs[i.GetSrcRegister()[1]]);

	  dst = src0 + src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  regs[i.GetDstRegister()].SetType(kS16);
	  break;
	case kSub: src0 = CastWrapperS16(regs[i.GetSrcRegister()[0]]);
	  src1 = CastWrapperS16(regs[i.GetSrcRegister()[1]]);

	  dst = src0 - src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  regs[i.GetDstRegister()].SetType(kS16);
	  break;
	case kMul:
	  //src0 = boost::any_cast<int16_t>(regs[i.GetSrcRegister()[0]].GetValue());
	  //src1 = boost::any_cast<int16_t>(regs[i.GetSrcRegister()[1]].GetValue());
	  src0 = CastWrapperS16(regs[i.GetSrcRegister()[0]]);
	  src1 = CastWrapperS16(regs[i.GetSrcRegister()[1]]);

	  double_size_dst = static_cast<int32_t>(src0) * static_cast<int32_t>(src1);
	  if (i.GetModifier()[0] == "hi") {
		regs[i.GetDstRegister()].SetValue(static_cast<int16_t>(double_size_dst >> 16));
		regs[i.GetDstRegister()].SetType(kS16);
	  } else if (i.GetModifier()[0] == "lo") {
		regs[i.GetDstRegister()].SetValue(static_cast<int16_t>(double_size_dst & 32767));
		regs[i.GetDstRegister()].SetType(kS16);
	  } else if (i.GetModifier()[0] == "wide") {
		regs[i.GetDstRegister()].SetValue(double_size_dst);
		regs[i.GetDstRegister()].SetType(kS32);
	  } else {
		std::cerr << "Instruction has no valid modifier \"" << i.GetRawLine() << "\"\n";
	  }
	  break;
	case kMad: src0 = CastWrapperS16(regs[i.GetSrcRegister()[0]]);
	  src1 = CastWrapperS16(regs[i.GetSrcRegister()[1]]);
	  src2 = CastWrapperS16(regs[i.GetSrcRegister()[2]]);

	  double_size_dst = static_cast<int32_t>(src0) * static_cast<int32_t>(src1);
	  if (i.GetModifier()[0] == "hi") {
		regs[i.GetDstRegister()].SetValue(static_cast<int16_t>(double_size_dst >> 16) + src2);
		regs[i.GetDstRegister()].SetType(kS16);
	  } else if (i.GetModifier()[0] == "lo") {
		regs[i.GetDstRegister()].SetValue(static_cast<int16_t>(double_size_dst & 32767) + src2);
		regs[i.GetDstRegister()].SetType(kS16);
	  } else if (i.GetModifier()[0] == "wide") {
		regs[i.GetDstRegister()].SetValue(double_size_dst + src2);
		regs[i.GetDstRegister()].SetType(kS32);
	  } else {
		std::cerr << "Instruction has no valid modifier \"" << i.GetRawLine() << "\"\n";
	  }
	  break;
	case kSad: src0 = CastWrapperS16(regs[i.GetSrcRegister()[0]]);
	  src1 = CastWrapperS16(regs[i.GetSrcRegister()[1]]);
	  src2 = CastWrapperS16(regs[i.GetSrcRegister()[2]]);

	  dst = (src0 < src1 ? src1 - src0 : src0 - src1) + src2;
	  regs[i.GetDstRegister()].SetValue(dst);
	  regs[i.GetDstRegister()].SetType(kS16);
	  break;
	case kDiv: src0 = CastWrapperS16(regs[i.GetSrcRegister()[0]]);
	  src1 = CastWrapperS16(regs[i.GetSrcRegister()[1]]);

	  dst = src0 / src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  regs[i.GetDstRegister()].SetType(kS16);
	  break;
	case kRem: src0 = CastWrapperS16(regs[i.GetSrcRegister()[0]]);
	  src1 = CastWrapperS16(regs[i.GetSrcRegister()[1]]);

	  dst = src0 % src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  regs[i.GetDstRegister()].SetType(kS16);
	  break;
	case kAbs: src0 = CastWrapperS16(regs[i.GetSrcRegister()[0]]);

	  dst = std::abs(src0);
	  regs[i.GetDstRegister()].SetValue(dst);
	  regs[i.GetDstRegister()].SetType(kS16);
	  break;
	case kNeg: src0 = CastWrapperS16(regs[i.GetSrcRegister()[0]]);

	  dst = -src0;
	  regs[i.GetDstRegister()].SetValue(dst);
	  regs[i.GetDstRegister()].SetType(kS16);
	  break;
	case kMin: src0 = CastWrapperS16(regs[i.GetSrcRegister()[0]]);
	  src1 = CastWrapperS16(regs[i.GetSrcRegister()[1]]);

	  dst = src0 < src1 ? src0 : src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  regs[i.GetDstRegister()].SetType(kS16);
	  break;
	case kMax: src0 = CastWrapperS16(regs[i.GetSrcRegister()[0]]);
	  src1 = CastWrapperS16(regs[i.GetSrcRegister()[1]]);

	  dst = src0 > src1 ? src0 : src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  regs[i.GetDstRegister()].SetType(kS16);
	  break;
	  // Data Movement and Conversion Instructions
	  // ...
	case kCvt: src0 = CastWrapperS16(regs[i.GetSrcRegister()[0]]);

	  if (i.GetModifier()[i.GetModifier().size() - 2] == "u8") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint8_t>(src0));
		regs[i.GetDstRegister()].SetType(kU8);
	  } else if (i.GetModifier()[i.GetModifier().size() - 2] == "u16") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint16_t>(src0));
		regs[i.GetDstRegister()].SetType(kU16);
	  } else if (i.GetModifier()[i.GetModifier().size() - 2] == "u32") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint32_t>(src0));
		regs[i.GetDstRegister()].SetType(kU32);
	  } else if (i.GetModifier()[i.GetModifier().size() - 2] == "u64") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint64_t>(src0));
		regs[i.GetDstRegister()].SetType(kU64);
	  } else if (i.GetModifier()[i.GetModifier().size() - 2] == "s8") {
		regs[i.GetDstRegister()].SetValue(static_cast<int8_t>(src0));
		regs[i.GetDstRegister()].SetType(kS8);
	  } else if (i.GetModifier()[i.GetModifier().size() - 2] == "s16") {
		regs[i.GetDstRegister()].SetValue(static_cast<int16_t>(src0));
		regs[i.GetDstRegister()].SetType(kS16);
	  } else if (i.GetModifier()[i.GetModifier().size() - 2] == "s32") {
		regs[i.GetDstRegister()].SetValue(static_cast<int32_t>(src0));
		regs[i.GetDstRegister()].SetType(kS32);
	  } else if (i.GetModifier()[i.GetModifier().size() - 2] == "s64") {
		regs[i.GetDstRegister()].SetValue(static_cast<int64_t>(src0));
		regs[i.GetDstRegister()].SetType(kS64);
	  } else {
		std::cerr << "Conversion from s16 to " << i.GetModifier()[i.GetModifier().size() - 2] << " not supported yet\n";
	  }
	  /*} else if (i.GetModifier()[i.GetModifier().size()-2] == "f16") {
		regs[i.GetDstRegister()].SetValue(static_cast<float>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "f32") {
		regs[i.GetDstRegister()].SetValue(static_cast<float>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "f64") {
		regs[i.GetDstRegister()].SetValue(static_cast<float>(src0));
	  }*/
	  break;
	default: std::cerr << "\033[31mInstruction not implemented: \"" << i.GetRawLine() << "\"\033[0m\n";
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
  bool pred;

  switch (i.GetInstructionKeyword()) {
	// Integer Arithmetic Instructions
	case kAdd:
	  //TODO: sat for preventing overflow
	  src0 = CastWrapperS32(regs[i.GetSrcRegister()[0]]);
	  src1 = CastWrapperS32(regs[i.GetSrcRegister()[1]]);

	  dst = src0 + src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  regs[i.GetDstRegister()].SetType(kS32);
	  break;
	case kSub:
	  //TODO: sat for preventing overflow
	  src0 = CastWrapperS32(regs[i.GetSrcRegister()[0]]);
	  src1 = CastWrapperS32(regs[i.GetSrcRegister()[1]]);

	  dst = src0 - src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  regs[i.GetDstRegister()].SetType(kS32);
	  break;
	case kMul:
	  src0 = CastWrapperS32(regs[i.GetSrcRegister()[0]]);
	  src1 = CastWrapperS32(regs[i.GetSrcRegister()[1]]);

	  double_size_dst = static_cast<int64_t>(src0) * static_cast<int64_t>(src1);
	  if (i.GetModifier()[0] == "hi") {
		regs[i.GetDstRegister()].SetValue(static_cast<int32_t>(double_size_dst >> 32));
		regs[i.GetDstRegister()].SetType(kS32);
	  } else if (i.GetModifier()[0] == "lo") {
		regs[i.GetDstRegister()].SetValue(static_cast<int32_t>(double_size_dst & 2147483647));
		regs[i.GetDstRegister()].SetType(kS32);
	  } else if (i.GetModifier()[0] == "wide") {
		regs[i.GetDstRegister()].SetValue(double_size_dst);
		regs[i.GetDstRegister()].SetType(kS64);
	  } else {
		std::cerr << "Instruction has no valid modifier \"" << i.GetRawLine() << "\"\n";
	  }
	  break;
	case kMad: src0 = CastWrapperS32(regs[i.GetSrcRegister()[0]]);
	  src1 = CastWrapperS32(regs[i.GetSrcRegister()[1]]);
	  src2 = CastWrapperS32(regs[i.GetSrcRegister()[2]]);

	  double_size_dst = static_cast<int64_t>(src0) * static_cast<int64_t>(src1);
	  if (i.GetModifier()[0] == "hi") {
		// TODO: sat for overflow prevention
		regs[i.GetDstRegister()].SetValue(static_cast<int32_t>(double_size_dst >> 32) + src2);
		regs[i.GetDstRegister()].SetType(kS32);
	  } else if (i.GetModifier()[0] == "lo") {
		regs[i.GetDstRegister()].SetValue(static_cast<int32_t>(double_size_dst & 2147483647) + src2);
		regs[i.GetDstRegister()].SetType(kS32);
	  } else if (i.GetModifier()[0] == "wide") {
		regs[i.GetDstRegister()].SetValue(double_size_dst + src2);
		regs[i.GetDstRegister()].SetType(kS64);
	  } else {
		std::cerr << "Instruction has no valid modifier \"" << i.GetRawLine() << "\"\n";
	  }
	  break;
	case kMul24: src0 = CastWrapperS32(regs[i.GetSrcRegister()[0]]);
	  src1 = CastWrapperS32(regs[i.GetSrcRegister()[1]]);

	  double_size_dst = static_cast<int64_t>(src0) * static_cast<int64_t>(src1);
	  if (i.GetModifier()[0] == "hi") {
		regs[i.GetDstRegister()].SetValue(static_cast<int32_t>((double_size_dst >> 16) & 2147483647));
		regs[i.GetDstRegister()].SetType(kS32);
	  } else if (i.GetModifier()[0] == "lo") {
		regs[i.GetDstRegister()].SetValue(static_cast<int32_t>(double_size_dst & 2147483647));
		regs[i.GetDstRegister()].SetType(kS32);
	  } else {
		std::cerr << "Instruction has no valid modifier \"" << i.GetRawLine() << "\"\n";
	  }
	  break;
	case kMad24: src0 = CastWrapperS32(regs[i.GetSrcRegister()[0]]);
	  src1 = CastWrapperS32(regs[i.GetSrcRegister()[1]]);
	  src2 = CastWrapperS32(regs[i.GetSrcRegister()[2]]);

	  double_size_dst = static_cast<int64_t>(src0) * static_cast<int64_t>(src1);
	  if (i.GetModifier()[0] == "hi") {
		// TODO: sat for overflow prevention
		regs[i.GetDstRegister()].SetValue(static_cast<int32_t>((double_size_dst >> 16) & 2147483647) + src2);
		regs[i.GetDstRegister()].SetType(kS32);
	  } else if (i.GetModifier()[0] == "lo") {
		regs[i.GetDstRegister()].SetValue(static_cast<int32_t>(double_size_dst & 2147483647) + src2);
		regs[i.GetDstRegister()].SetType(kS32);
	  } else {
		std::cerr << "Instruction has no valid modifier \"" << i.GetRawLine() << "\"\n";
	  }
	  break;
	case kSad: src0 = CastWrapperS32(regs[i.GetSrcRegister()[0]]);
	  src1 = CastWrapperS32(regs[i.GetSrcRegister()[1]]);
	  src2 = CastWrapperS32(regs[i.GetSrcRegister()[2]]);

	  dst = (src0 < src1 ? src1 - src0 : src0 - src1) + src2;
	  regs[i.GetDstRegister()].SetValue(dst);
	  regs[i.GetDstRegister()].SetType(kS32);
	  break;
	case kDiv: src0 = CastWrapperS32(regs[i.GetSrcRegister()[0]]);
	  src1 = CastWrapperS32(regs[i.GetSrcRegister()[1]]);

	  dst = src0 / src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  regs[i.GetDstRegister()].SetType(kS32);
	  break;
	case kRem: src0 = CastWrapperS32(regs[i.GetSrcRegister()[0]]);
	  src1 = CastWrapperS32(regs[i.GetSrcRegister()[1]]);

	  dst = src0 % src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  regs[i.GetDstRegister()].SetType(kS32);
	  break;
	case kAbs: src0 = CastWrapperS32(regs[i.GetSrcRegister()[0]]);

	  dst = std::abs(src0);
	  regs[i.GetDstRegister()].SetValue(dst);
	  regs[i.GetDstRegister()].SetType(kS32);
	  break;
	case kNeg: src0 = CastWrapperS32(regs[i.GetSrcRegister()[0]]);

	  dst = -src0;
	  regs[i.GetDstRegister()].SetValue(dst);
	  regs[i.GetDstRegister()].SetType(kS32);
	  break;
	case kMin: src0 = CastWrapperS32(regs[i.GetSrcRegister()[0]]);
	  src1 = CastWrapperS32(regs[i.GetSrcRegister()[1]]);

	  dst = src0 < src1 ? src0 : src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  regs[i.GetDstRegister()].SetType(kS32);
	  break;
	case kMax: src0 = CastWrapperS32(regs[i.GetSrcRegister()[0]]);
	  src1 = CastWrapperS32(regs[i.GetSrcRegister()[1]]);

	  dst = src0 > src1 ? src0 : src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  regs[i.GetDstRegister()].SetType(kS32);
	  break;
	case kBfind:
	  //TODO: shiftamt
	  src0 = CastWrapperS32(regs[i.GetSrcRegister()[0]]);

	  dst_u32 = 4294967295;
	  for (int j = 31; j > -1; j--) {
		if ((src0 >> j) & 1) {
		  dst_u32 = j;
		  break;
		}
	  }
	  regs[i.GetDstRegister()].SetValue(dst_u32);
	  regs[i.GetDstRegister()].SetType(kS32);
	  break;
	  // Comparison and Selection Instructions
	  // ..
	case kSetp: src0 = CastWrapperS32(regs[i.GetSrcRegister()[0]]);
	  src1 = CastWrapperS32(regs[i.GetSrcRegister()[1]]);

	  // TODO: Missing
	  if (i.GetModifier()[0] == "lt") {
		pred = src0 < src1;
	  } else if (i.GetModifier()[0] == "eq") {
		pred = src0 == src1;
      } else if (i.GetModifier()[0] == "gt") {
        pred = src0 > src1;
	  }
	  regs[i.GetDstRegister()].SetValue(pred);
	  regs[i.GetDstRegister()].SetType(kPred);
	  break;
	  // Data Movement and Conversion Instructions
	  // ...
	case kCvt: src0 = CastWrapperS32(regs[i.GetSrcRegister()[0]]);

	  if (i.GetModifier()[i.GetModifier().size() - 2] == "u8") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint8_t>(src0));
		regs[i.GetDstRegister()].SetType(kU8);
	  } else if (i.GetModifier()[i.GetModifier().size() - 2] == "u16") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint16_t>(src0));
		regs[i.GetDstRegister()].SetType(kU16);
	  } else if (i.GetModifier()[i.GetModifier().size() - 2] == "u32") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint32_t>(src0));
		regs[i.GetDstRegister()].SetType(kU32);
	  } else if (i.GetModifier()[i.GetModifier().size() - 2] == "u64") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint64_t>(src0));
		regs[i.GetDstRegister()].SetType(kU64);
	  } else if (i.GetModifier()[i.GetModifier().size() - 2] == "s8") {
		regs[i.GetDstRegister()].SetValue(static_cast<int8_t>(src0));
		regs[i.GetDstRegister()].SetType(kS8);
	  } else if (i.GetModifier()[i.GetModifier().size() - 2] == "s16") {
		regs[i.GetDstRegister()].SetValue(static_cast<int16_t>(src0));
		regs[i.GetDstRegister()].SetType(kS16);
	  } else if (i.GetModifier()[i.GetModifier().size() - 2] == "s32") {
		regs[i.GetDstRegister()].SetValue(static_cast<int32_t>(src0));
		regs[i.GetDstRegister()].SetType(kS32);
	  } else if (i.GetModifier()[i.GetModifier().size() - 2] == "s64") {
		regs[i.GetDstRegister()].SetValue(static_cast<int64_t>(src0));
		regs[i.GetDstRegister()].SetType(kS64);
	  } else {
		std::cerr << "Conversion from s32 to " << i.GetModifier()[i.GetModifier().size() - 2] << " not supported yet\n";
	  }
	  /*} else if (i.GetModifier()[i.GetModifier().size()-2] == "f16") {
		regs[i.GetDstRegister()].SetValue(static_cast<float>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "f32") {
		regs[i.GetDstRegister()].SetValue(static_cast<float>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "f64") {
		regs[i.GetDstRegister()].SetValue(static_cast<float>(src0));
	  }*/
	  break;
	default: std::cerr << "\033[31mInstruction not implemented: \"" << i.GetRawLine() << "\"\033[0m\n";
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

  switch (i.GetInstructionKeyword()) {
	// Integer Arithmetic Instructions
	case kAdd: src0 = CastWrapperS64(regs[i.GetSrcRegister()[0]]);
	  src1 = CastWrapperS64(regs[i.GetSrcRegister()[1]]);

	  dst = src0 + src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  regs[i.GetDstRegister()].SetType(kS64);
	  break;
	case kSub: src0 = CastWrapperS64(regs[i.GetSrcRegister()[0]]);
	  src1 = CastWrapperS64(regs[i.GetSrcRegister()[1]]);

	  dst = src0 - src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  regs[i.GetDstRegister()].SetType(kS64);
	  break;
	case kMul: src0 = CastWrapperS64(regs[i.GetSrcRegister()[0]]);
	  src1 = CastWrapperS64(regs[i.GetSrcRegister()[1]]);

	  double_size_dst = static_cast<__int128_t>(src0) * static_cast<__int128_t>(src1);
	  if (i.GetModifier()[0] == "hi") {
		regs[i.GetDstRegister()].SetValue(static_cast<int32_t>(double_size_dst >> 64));
		regs[i.GetDstRegister()].SetType(kS64);
	  } else if (i.GetModifier()[0] == "lo") {
		regs[i.GetDstRegister()].SetValue(static_cast<int32_t>(double_size_dst & 9223372036854775807));
		regs[i.GetDstRegister()].SetType(kS64);
	  } else {
		std::cerr << "Instruction has no valid modifier \"" << i.GetRawLine() << "\"\n";
	  }
	  break;
	case kMad: src0 = CastWrapperS64(regs[i.GetSrcRegister()[0]]);
	  src1 = CastWrapperS64(regs[i.GetSrcRegister()[1]]);
	  src2 = CastWrapperS64(regs[i.GetSrcRegister()[1]]);

	  double_size_dst = static_cast<__int128_t>(src0) * static_cast<__int128_t>(src1);
	  if (i.GetModifier()[0] == "hi") {
		regs[i.GetDstRegister()].SetValue(static_cast<int32_t>(double_size_dst >> 64) + src2);
		regs[i.GetDstRegister()].SetType(kS64);
	  } else if (i.GetModifier()[0] == "lo") {
		regs[i.GetDstRegister()].SetValue(static_cast<int32_t>(double_size_dst & 9223372036854775807) + src2);
		regs[i.GetDstRegister()].SetType(kS64);
	  } else {
		std::cerr << "Instruction has no valid modifier \"" << i.GetRawLine() << "\"\n";
	  }
	  break;
	case kSad: src0 = CastWrapperS64(regs[i.GetSrcRegister()[0]]);
	  src1 = CastWrapperS64(regs[i.GetSrcRegister()[1]]);
	  src2 = CastWrapperS64(regs[i.GetSrcRegister()[2]]);

	  dst = (src0 < src1 ? src1 - src0 : src0 - src1) + src2;
	  regs[i.GetDstRegister()].SetValue(dst);
	  regs[i.GetDstRegister()].SetType(kS64);
	  break;
	case kDiv: src0 = CastWrapperS64(regs[i.GetSrcRegister()[0]]);
	  src1 = CastWrapperS64(regs[i.GetSrcRegister()[1]]);

	  dst = src0 / src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  regs[i.GetDstRegister()].SetType(kS64);
	  break;
	case kRem: src0 = CastWrapperS64(regs[i.GetSrcRegister()[0]]);
	  src1 = CastWrapperS64(regs[i.GetSrcRegister()[1]]);

	  dst = src0 % src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  regs[i.GetDstRegister()].SetType(kS64);
	  break;
	case kAbs: src0 = CastWrapperS64(regs[i.GetSrcRegister()[0]]);

	  dst = std::abs(src0);
	  regs[i.GetDstRegister()].SetValue(dst);
	  regs[i.GetDstRegister()].SetType(kS64);
	  break;
	case kNeg: src0 = CastWrapperS64(regs[i.GetSrcRegister()[0]]);

	  dst = -src0;
	  regs[i.GetDstRegister()].SetValue(dst);
	  regs[i.GetDstRegister()].SetType(kS64);
	  break;
	case kMin: src0 = CastWrapperS64(regs[i.GetSrcRegister()[0]]);
	  src1 = CastWrapperS64(regs[i.GetSrcRegister()[1]]);

	  dst = src0 < src1 ? src0 : src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  regs[i.GetDstRegister()].SetType(kS64);
	  break;
	case kMax: src0 = CastWrapperS64(regs[i.GetSrcRegister()[0]]);
	  src1 = CastWrapperS64(regs[i.GetSrcRegister()[1]]);

	  dst = src0 > src1 ? src0 : src1;
	  regs[i.GetDstRegister()].SetValue(dst);
	  regs[i.GetDstRegister()].SetType(kS64);
	  break;
	case kBfind:
	  //TODO: shiftamt
	  src0 = CastWrapperS64(regs[i.GetSrcRegister()[0]]);

	  dst_u32 = 4294967295;
	  for (int j = 63; j > -1; j--) {
		if ((src0 >> j) & 1) {
		  dst_u32 = j;
		  break;
		}
	  }
	  regs[i.GetDstRegister()].SetValue(dst_u32);
	  regs[i.GetDstRegister()].SetType(kU32);
	  break;
	  // Data Movement and Conversion Instructions
	  // ...
	case kCvt: src0 = CastWrapperS64(regs[i.GetSrcRegister()[0]]);

	  if (i.GetModifier()[i.GetModifier().size() - 2] == "u8") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint8_t>(src0));
		regs[i.GetDstRegister()].SetType(kU8);
	  } else if (i.GetModifier()[i.GetModifier().size() - 2] == "u16") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint16_t>(src0));
		regs[i.GetDstRegister()].SetType(kU16);
	  } else if (i.GetModifier()[i.GetModifier().size() - 2] == "u32") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint32_t>(src0));
		regs[i.GetDstRegister()].SetType(kU32);
	  } else if (i.GetModifier()[i.GetModifier().size() - 2] == "u64") {
		regs[i.GetDstRegister()].SetValue(static_cast<uint64_t>(src0));
		regs[i.GetDstRegister()].SetType(kU64);
	  } else if (i.GetModifier()[i.GetModifier().size() - 2] == "s8") {
		regs[i.GetDstRegister()].SetValue(static_cast<int8_t>(src0));
		regs[i.GetDstRegister()].SetType(kS8);
	  } else if (i.GetModifier()[i.GetModifier().size() - 2] == "s16") {
		regs[i.GetDstRegister()].SetValue(static_cast<int16_t>(src0));
		regs[i.GetDstRegister()].SetType(kS16);
	  } else if (i.GetModifier()[i.GetModifier().size() - 2] == "s32") {
		regs[i.GetDstRegister()].SetValue(static_cast<int32_t>(src0));
		regs[i.GetDstRegister()].SetType(kS32);
	  } else if (i.GetModifier()[i.GetModifier().size() - 2] == "s64") {
		regs[i.GetDstRegister()].SetValue(static_cast<int64_t>(src0));
		regs[i.GetDstRegister()].SetType(kS64);
	  } else {
		std::cerr << "Conversion from s64 to " << i.GetModifier()[i.GetModifier().size() - 2] << " not supported yet\n";
	  }
	  /*} else if (i.GetModifier()[i.GetModifier().size()-2] == "f16") {
		regs[i.GetDstRegister()].SetValue(static_cast<float>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "f32") {
		regs[i.GetDstRegister()].SetValue(static_cast<float>(src0));
	  } else if (i.GetModifier()[i.GetModifier().size()-2] == "f64") {
		regs[i.GetDstRegister()].SetValue(static_cast<float>(src0));
	  }*/
	  break;
	default: std::cerr << "\033[31mInstruction not implemented: \"" << i.GetRawLine() << "\"\033[0m\n";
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

