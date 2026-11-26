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

int main() {
  string line;
  vector<string> lines;

  while (std::getline(std::cin, line)) {
    lines.push_back(line);
  }

  std::cout << "part1: " << part1(lines) << "\n";
  std::cout << "part2: " << part2(lines) << "\n";
}
