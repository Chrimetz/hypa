//
// Created by torben on 11.07.22.
//

#include "iss.h"

#if LOG
void logger(std::string s, std::string lev) {
  time_t now = time(0);
  tm *ltm = localtime(&now);
  std::ofstream out("log.txt", std::ios_base::app);

  out << ltm->tm_hour;
  out << ":";
  out << ltm->tm_min;
  out << ":";
  out << ltm->tm_sec;
  out << " ";
  out << lev;
  out << " | ";
  out << s;

  out.close();
}

void register_dump(const std::map<std::string, PtxRegister> &regs) {
  std::ofstream out("log.txt", std::ios_base::app);

  for (const auto &r : regs) {
	out << "    ";
	out << r.first;
	out << ": ";
	out << r.second;
	out << "\n";
  }

  out.close();
}
#endif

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
#if DEBUG
    std::cout << "\tStarting to Execute: " << i.GetRawLine() << "\n";
#endif

#if LOG
	logger("Iss::Execute | Starting to Execute: \"" + i.GetRawLine() + "\" ID: " + std::to_string(i.GetId()) + "\n", "TRACE");
	register_dump(regs);
#endif

    for (const auto &r : i.GetSrcRegister()) {
      if (r[0] != '%') {
        if (r[0] == '[') {
          size_t pos_plus = r.find('+');
          size_t pos_minus = r.find('-');
          if (pos_plus != std::string::npos) {
            std::cerr << "Reg: " << r.substr(1, pos_plus - 1) << " Offset (+): "
                      << r.substr(pos_plus + 1, r.size() - pos_plus - 2) << "\n";
          } else if (pos_minus != std::string::npos) {
            std::cerr << "Reg: " << r.substr(1, pos_minus - 1) << " Offset (-): "
                      << r.substr(pos_minus + 1, r.size() - pos_minus - 2) << "\n";
          } else {
            std::cerr << "Reg: " << r.substr(1, r.size() - 2) << "\n";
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
      case kNoType: std::cerr << "Instruction has no type: " << i.GetRawLine() << "\n";
        break;
      default: std::cerr << "No Iss for type: " << i.GetInstructionType() << "\n";
    }
  }

  return regs;
}

