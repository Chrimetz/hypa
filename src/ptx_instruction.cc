//
// Created by torben on 12.05.22.
//

#include "ptx_instruction.h"

#include "instruction_type.h"
#include "parser_tools.h"
#include "graph.h"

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

  // Remove Labels in front of the instruction
  size_t pos = line.find(':');
  if (pos != std::string::npos) {
    mut_line = line.substr(pos + 1);
    Trim(mut_line);
  } else {
    mut_line = line;
  }

  // Remove whitespaces and other seperators
  boost::sregex_token_iterator i(mut_line.begin(), mut_line.end(), boost::regex("[^\t ,;]+"), 0);
  boost::sregex_token_iterator end;

  for (; i != end; ++i) {
    v.push_back(*i);
  }

  return v;
}

std::string PtxInstruction::ExtractReg(const std::string &r) {
  if (r.front() == '[') {
    size_t pos = r.find('+');
    if (pos == std::string::npos) {
      return r.substr(1, r.length() - 2);
    } else {
      return r.substr(1, pos - 1);
    }
  } else {
    return r;
  }
}

PtxInstruction::PtxInstruction(unsigned int id, std::string line, std::string name, Graph<std::string> &g) {
  id_ = id;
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

  // TODO: Mark Registers?
  if (line[0] == '@') {
    g.AddEdge(ExtractReg(args[0].substr(1)), ExtractReg(args[2]));
    g.AddImportant(ExtractReg(args[2]));
  } else {
    switch (args.size()) {
      case 3:g.AddEdge(ExtractReg(args[2]), ExtractReg(args[1]));
        break;
      case 4:g.AddEdge(ExtractReg(args[2]), ExtractReg(args[1]));
        g.AddEdge(ExtractReg(args[3]), ExtractReg(args[1]));
        break;
      case 5:g.AddEdge(ExtractReg(args[2]), ExtractReg(args[1]));
        g.AddEdge(ExtractReg(args[3]), ExtractReg(args[1]));
        g.AddEdge(ExtractReg(args[4]), ExtractReg(args[1]));
        break;
    }
  }

  raw_line_ = std::move(line);
  name_ = std::move(name);
}

const std::string &PtxInstruction::GetRawLine() const {
  return raw_line_;
}

std::string PtxInstruction::GetDstReg() const {
  if (GetArgs(raw_line_).size() > 1) {
	return GetArgs(raw_line_)[1];
  } else {
	return "";
  }
}

