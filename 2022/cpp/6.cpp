#include <iostream>
#include <set>
#include <string>
#include <vector>

using std::string;
using std::vector;

int part1(vector<string> lines) {
  for (string line : lines) {
    for (uint i = 0; i < line.size(); i++) {
      std::set<int> codes;
      codes.insert(line.at(i));
      codes.insert(line.at(i + 1));
      codes.insert(line.at(i + 2));
      codes.insert(line.at(i + 3));
      if (codes.size() == 4) {
        return i + 4;
      }
    }
  }
  return 0;
}

int part2(vector<string> lines) {
  for (string line : lines) {
    for (uint i = 0; i < line.size(); i++) {
      std::set<int> codes;
      codes.insert(line.at(i));
      codes.insert(line.at(i + 1));
      codes.insert(line.at(i + 2));
      codes.insert(line.at(i + 3));
      codes.insert(line.at(i + 4));
      codes.insert(line.at(i + 5));
      codes.insert(line.at(i + 6));
      codes.insert(line.at(i + 7));
      codes.insert(line.at(i + 8));
      codes.insert(line.at(i + 9));
      codes.insert(line.at(i + 10));
      codes.insert(line.at(i + 11));
      codes.insert(line.at(i + 12));
      codes.insert(line.at(i + 13));
      if (codes.size() == 14) {
        return i + 14;
      }
    }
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
