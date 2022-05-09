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

bool HandleDirective(const std::string &line, const std::string &directive, std::string &storage) {
  std::smatch match;
  if (std::regex_search(line, match, std::regex("\\." + directive + " "))) {
	storage = match.suffix();
	return true;
  } else {
	return false;
  }
}

void HandleLine(const std::string &line, PtxProgram &ptx) {
  if (IsDirective(line)) {
	if (HandleDirective(line, "version", ptx.version_) || HandleDirective(line, "target", ptx.target_)
		|| HandleDirective(line, "address_size", ptx.address_size_)) {
	  return;
	}
  } else {
	std::smatch m;
	std::regex_search(line, m, std::regex("[a-zA-Z]+"));

	if (m.size() == 1) {
	  std::cout << "Match: " << m[0] << "\n";
	  std::string instruction = m[0];
	  ptx.AddInstruction(1);
	}
  }
}

