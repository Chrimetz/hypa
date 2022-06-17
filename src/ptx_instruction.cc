//
// Created by torben on 12.05.22.
//

#include "ptx_instruction.h"

#include "instruction_type.h"
#include "parser_tools.h"

#include <utility>

#if BOOST
#include <boost/regex.hpp>
#else
#include <regex>
#endif

#include <iostream>

std::vector<std::string> PtxInstruction::GetArgs(const std::string &line) {
  std::vector<std::string> v;
  std::string mut_line;

  size_t search_start = 0;

  // Remove Labels infront of the instruction
  size_t pos = line.find(':');
  if (pos != std::string::npos) {
	search_start = pos + 1;
	mut_line = line.substr(search_start);
	Trim(mut_line);
  }

  // Remove opcode
  for (pos = NextArgWhitespaceSeperated(mut_line); pos != static_cast<size_t>(-1); mut_line = mut_line.substr(pos), pos = NextArgWhitespaceSeperated(mut_line)) {
	size_t comma = mut_line.find(',');
	if (comma != std::string::npos) {
	  v.push_back(mut_line.substr(pos, comma-pos));
	} else {
	  v.push_back(mut_line.substr(pos, mut_line.find_first_of(" \t;")-pos-1));
	}



	/*if (mut_line.back() == ';') {
	  v.push_back(mut_line.substr(pos, mut_line.size()-pos-1));
	} else {
	  v.push_back(mut_line.substr(pos, mut_line.find(',')-pos));
	}*/
  }

  std::cout << "v: \n";
  for (const auto &s : v) {
	std::cout << "\"" << s << "\"\n";
  }

  return v;
}

PtxInstruction::PtxInstruction(std::string line, std::string name) {
  // type
#if BOOST
  boost::smatch type;
  if (boost::regex_search(line, type, boost::regex(".[a-z][0-9][0-9] "))) {
#else
	std::smatch type;
	if (std::regex_search(line, type, std::regex(".[a-z][0-9][0-9] "))) {
#endif
	if (type[0].str().substr(1, 3) == "f32") {
	  bit_width_ = 32;
	  if (name == "add" || name == "sub" || name == "mul" || name == "mad" || name == "fma" || name == "div"
		  || name == "rcp" || name == "sqrt" || name == "abs" || name == "neg" || name == "min" || name == "max"
		  || name == "rsqrt" || name == "sin" || name == "cos" || name == "lg2" || name == "ex2" || name == "tanh") {
		type_ = kFloatingPoint;
	  }
	} else if (type[0].str().substr(1, 3) == "f64") {
	  bit_width_ = 64;
	  if (name == "add" || name == "sub" || name == "mul" || name == "mad" || name == "fma" || name == "div"
		  || name == "rcp" || name == "sqrt" || name == "abs" || name == "neg" || name == "min" || name == "max"
		  || name == "rsqrt") {
		type_ = kFloatingPoint;
	  }
	}
  } else {
	// std::cout << "type not found: " << line << std::endl;
  }

  std::vector<std::string> args = GetArgs(line);

  raw_line_ = std::move(line);
  name_ = std::move(name);
}

const std::string &PtxInstruction::GetRawLine() {
  return raw_line_;
}

