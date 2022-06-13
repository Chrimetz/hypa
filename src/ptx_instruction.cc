//
// Created by torben on 12.05.22.
//

#include "ptx_instruction.h"
#include "instruction_type.h"

#include <utility>

#if BOOST
	#include <boost/regex.hpp>
#else
	#include <regex>
#endif

#include <iostream>

PtxInstruction::PtxInstruction(std::string line, std::string name) {
  // type
#if BOOST
  boost::smatch type;
  if (boost::regex_search(line, type, boost::regex(".[a-z][0-9][0-9] "))) {
#else
  std::smatch type;
  if (std::regex_search(line, type, std::regex(".[a-z][0-9][0-9] "))) {
#endif
    if (type[0].str().substr(1,3) == "f32") {
      bit_width_ = 32;
      if (name == "add" || name == "sub" || name == "mul" || name == "mad" || name == "fma" || name == "div"
        || name =="rcp" || name == "sqrt" || name == "abs" || name == "neg" || name == "min" || name == "max"
        || name == "rsqrt" || name == "sin" || name == "cos" || name == "lg2" || name == "ex2" || name == "tanh") {
        type_ = kFloatingPoint;
      }
    } else if (type[0].str().substr(1,3) == "f64") {
      bit_width_ = 64;
      if (name == "add" || name == "sub" || name == "mul" || name == "mad" || name == "fma" || name == "div"
          || name =="rcp" || name == "sqrt" || name == "abs" || name == "neg" || name == "min" || name == "max"
          || name == "rsqrt") {
        type_ = kFloatingPoint;
      }
    }
  } else {
    // std::cout << "type not found: " << line << std::endl;
  }

  // register

  raw_line_ = std::move(line);
  name_ = std::move(name);
}

const std::string &PtxInstruction::GetRawLine() {
  return raw_line_;
}

