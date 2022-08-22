//
// Created by torben on 20.07.22.
//

#include <bitset>
#include "ptx_register.h"

std::ostream &operator<<(std::ostream &out, const PtxRegister &p) {
  out << "<PTX Register[type: " << p.GetType() << ",value: ";
  switch (p.GetType()) {
	case kU32:
	  out << boost::any_cast<uint32_t>(p.GetValue());
	  break;
	case kB32:
	  out << boost::any_cast<std::bitset<32>>(p.GetValue());
	  break;
	case kPred:
	  out << (boost::any_cast<bool>(p.GetValue()) ? "true" : "false");
	  break;
	default:
	  out << boost::any_cast<int>(p.GetValue());
  }
  out << "]>";
  return out;
}

PtxRegister::PtxRegister() {
  type_ = kNoType;
}

PtxRegister::PtxRegister(Type type) {
  type_ = type;
}

PtxRegister::PtxRegister(Type type, boost::any value) {
  type_ = type;
  value_ = value;
}

Type PtxRegister::GetType() const {
  return type_;
}

void PtxRegister::SetValue(boost::any value) {
  value_ = value;
}

boost::any PtxRegister::GetValue() const {
  return value_;
}

