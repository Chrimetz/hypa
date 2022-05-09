#include "../src/parser_tools.h"

#include <string>
#include <cassert>
#include <cstring>

void TestIsComment() {
  std::string s1 = "// jasdlkfnoe";
  std::string s2 = "mv dsaf,fas";
  std::string s3 = "//asfnoenfae";
  std::string s4 = "add.mul //bla,blub";

  assert(IsComment(s1));
  assert(!IsComment(s2));
  assert(IsComment(s3));
  assert(!IsComment(s4));
}

void TestTrim() {
  std::string s1 = "aneofiewaff";
  std::string s2 = " aseoafedfa";
  std::string s3 = "\taeofnwRdf";
  std::string s4 = "\t aekfjwan";
  std::string s5 = " \tewnwoenf";

  Trim(s1);
  Trim(s2);
  Trim(s3);
  Trim(s4);
  Trim(s5);

  assert(s1 == "aneofiewaff");
  assert(s2 == "aseoafedfa");
  assert(s3 == "aeofnwRdf");
  assert(s4 == "aekfjwan");
  assert(s5 == "ewnwoenf");
}

int main(int argc, char *argv[]) {
  if (argc < 2) {
    TestIsComment();
    TestTrim();

	return 0;
  }

  if (strcmp(argv[1], "0") == 0) {
    TestIsComment();
  } else if (strcmp(argv[1], "1") == 0) {
    TestTrim();
  }

  return 0;
}

