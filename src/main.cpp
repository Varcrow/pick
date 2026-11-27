#include <iostream>
#include <vector>

enum Mode { LINES, WHOLE };

int main(int argc, char *argv[]) {
  std::string query{""};
  std::string file_path{""};
  std::vector<std::string> lines{};
  Mode mode = LINES;

  try {
    if (argc < 3) {
      throw "Not enough args.";
    }

  } catch (const char *msg) {
    std::cout << "Error: " << msg << std::endl;
    return -1;
  }

  return 0;
}
