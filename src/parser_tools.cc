//
// Created by torben on 06.05.22.
//

#include "parser_tools.h"

#include <regex>
#include <iostream>

/**
 * \brief Removes spaces and tabs in front of other characters
 * \param s The string which should be trimmed
 * \return the reference to the trimmed string
 */
std::string &Trim(std::string &s) {
  s.erase(0, s.find_first_not_of("\t "));
  return s;
}

std::string &RemoveCommas(std::string &s) {
  for (size_t i=0; i<s.length(); i++) {
    if (s[i] == ',') {
      s.erase(i, 1);
      i--;
    }
  }

  return s;
}

/**
 * \brief Checks if a string starts with "//"
 * \param line The string to be checked
 * \return true if the string starts with "//"
 * TODO: support multiline comments
 */
bool IsComment(const std::string &line) {
  return std::regex_match(line, std::regex("//.*"));
}

/**
 * \brief Checks if the string starts with a "."
 * \param line The string to be checked
 * \return true if the string starts with "."
 */
bool IsDirective(const std::string &line) {
  return std::regex_match(line, std::regex("\\..*"));
}

// TODO: what if an instruction follows an label
bool IsLabel(const std::string &line) {
  return std::regex_match(line, std::regex(".*:.*"));
}

bool HandleDirective(const std::string &line, const std::string &directive, std::string &storage) {
  std::smatch match;
  if (storage.empty() && std::regex_search(line, match, std::regex("\\." + directive + " "))) {
    storage = match.suffix();
    return true;
  } else {
    return false;
  }
}

void HandleLine(const std::string &line, PtxProgram &ptx) {
  if (IsDirective(line)) {
    std::smatch match;
    if (HandleDirective(line, "version", ptx.version_) || HandleDirective(line, "target", ptx.target_)
        || HandleDirective(line, "address_size", ptx.address_size_)) {
      return;
    } else if (std::regex_search(line, match, std::regex("\\.reqntid "))) {
      std::smatch vector_x;
      std::smatch vector_y;
      std::smatch vector_z;

      std::string params(match.suffix());

      std::regex_search(params, vector_x, std::regex("[0-9]+"));
      std::regex_search(params, vector_y, std::regex(", *[0-9] *, *"));
      std::regex_search(params, vector_z, std::regex(" *, *[0-9]+"));

      /*std::cout << "--- CTA ---" << std::endl;
      std::cout << match.suffix() << std::endl;
      std::cout << "===" << std::endl;
      std::cout << "l: " << vector_x.size() << " x: " << vector_x[0] << std::endl;
      std::cout << "l: " << vector_y.size() << " y: " << std::stoi(RemoveCommas(static_cast<std::string>(vector_y[0]))) << std::endl;
      std::cout << "l: " << vector_z.size() << " z: " << std::stoi(RemoveCommas(static_cast<std::string>(vector_z[0]))) << std::endl;
      std::cout << "-----------" << std::endl;*/

	  std::string y(vector_y[0]);
	  std::string z(vector_z[0]);

      ptx.InitializeNewPart(std::stoi(vector_x[0]), std::stoi(RemoveCommas(y)), std::stoi(RemoveCommas(z)));
    }
  } else if (IsLabel(line)) {
    ptx.InitializeNewBlock();
  } else {
    std::smatch m;
    std::regex_search(line, m, std::regex("[a-zA-Z]+"));

    if (m.size() == 1) {
      // std::cout << "Match: " << m[0] << "\n";
      PtxInstruction i(line, m[0]);
      ptx.AddInstruction(i);
    } else {
      // std::cout << "Instruction not found: " << line << std::endl;
    }
  }
}

