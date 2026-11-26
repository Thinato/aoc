
#include <iostream>
#include <string>
#include <vector>

using std::string;
using std::vector;

std::array<uint, 4> parse(string line) {
  uint commaPos = line.find(',');
  string elf1 = line.substr(0, commaPos);
  string elf2 = line.substr(commaPos + 1);

  uint tackPos1 = elf1.find('-');
  uint tackPos2 = elf2.find('-');

  uint x1 = std::stoi(elf1.substr(0, tackPos1));
  uint y1 = std::stoi(elf1.substr(tackPos1 + 1));

  uint x2 = std::stoi(elf2.substr(0, tackPos2));
  uint y2 = std::stoi(elf2.substr(tackPos2 + 1));

  return {x1, y1, x2, y2};
}

int part1(vector<string> lines) {
  uint count = 0;
  for (string line : lines) {
    auto [x1, y1, x2, y2] = parse(line);

    if ((x1 >= x2 && y1 <= y2) || (x2 >= x1 && y2 <= y1)) {

      count++;
    }
  }
  return count;
}

int part2(vector<string> lines) {
  uint count = 0;
  for (string line : lines) {
    auto [s1, e1, s2, e2] = parse(line);

    if ((s2 >= s1 && s2 <= e1) || (e2 >= s1 && e2 <= e1) ||
        (s1 >= s2 && s1 <= e2) || (e1 >= s2 && e1 <= e2)) {

      count++;
    }
  }
  return count;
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
