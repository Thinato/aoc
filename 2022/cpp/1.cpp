#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

using std::string;
using std::vector;

int part1(vector<string> lines) {
  int currentMax = 0;
  int currentCal = 0;

  for (string line : lines) {
    if (line == "") {
      if (currentCal > currentMax) {
        currentMax = currentCal;
      }
      currentCal = 0;
      continue;
    }
    currentCal += std::stoi(line);
  }

  return currentMax;
}

int part2(vector<string> lines) {
  vector<int> max;
  int currentCal = 0;

  for (string line : lines) {
    if (line == "") {
      max.push_back(currentCal);
      currentCal = 0;
      continue;
    }
    currentCal += std::stoi(line);
  }

  std::sort(max.begin(), max.end(), std::greater<>());

  return max.at(0) + max.at(1) + max.at(2);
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
