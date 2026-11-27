#include <iostream>
#include <string>
#include <vector>

using std::string;
using std::vector;

int part1(vector<string> lines) {
  for (string line : lines) {
  }
  return 0;
}

int part2(vector<string> lines) {
  for (string line : lines) {
  }
  return 0;
}

// `./dayN` runs both parts; `./dayN 1` or `./dayN 2` runs one (see ./run)
int main(int argc, char **argv) {
  string part = argc > 1 ? argv[1] : "";
  string line;
  vector<string> lines;

  while (std::getline(std::cin, line)) {
    lines.push_back(line);
  }

  if (part != "2")
    std::cout << "part1: " << part1(lines) << "\n";
  if (part != "1")
    std::cout << "part2: " << part2(lines) << "\n";
}
