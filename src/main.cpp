#include "clargs/parse_error.h"
#include <clargs/clargs.h>
#include <iostream>

#define ANSI_COLOR_RED "\x1b[31m"
#define ANSI_COLOR_GREEN "\x1b[32m"
#define ANSI_COLOR_YELLOW "\x1b[33m"
#define ANSI_COLOR_BLUE "\x1b[34m"
#define ANSI_COLOR_MAGENTA "\x1b[35m"
#define ANSI_COLOR_CYAN "\x1b[36m"
#define ANSI_COLOR_RESET "\x1b[0m"

void PickError(const std::string &msg) {
  std::cerr << "pick: " << msg << std::endl;
}

int main(int argc, char *argv[]) {
  std::string query;
  std::string file;
  Clargs clargs;

  clargs.AddOption("query", "-q", "--query", true, OptionType::PARAM)
      .AddOption("path", "-p", "--path", true, OptionType::PARAM);

  if (!clargs.Parse(argc, argv)) {
    for (const auto &error : clargs.GetErrors()) {
      switch (error.type) {
      case ParseErrorType::UnknownArgument:
        PickError("unexpected option " + error.flag);
        break;
      case ParseErrorType::DuplicateArgument:
        PickError("duplicate option " + error.flag);
        break;
      case ParseErrorType::MissingRequired:
        PickError("expected option " + error.flag);
        break;
      case ParseErrorType::MissingValue:
        PickError("expected value for option " + error.flag);
        break;
      }
    }
    return 1;
  }

  query = clargs.GetOption("query")->param;
  file = clargs.GetOption("path")->param;

  std::cout << "Searching for " << "\"" << query << "\"" << " in file " << "\""
            << file << "\"" << std::endl;

  return 0;
}
