#include <algorithm>
#include <iostream>
#include <map>
#include <print>
#include <string>
#include <vector>

using std::string;
using std::vector;

const string PATTERN = "roygbv";

int part1(string line) {
  size_t total = 0;
  size_t cursor = 1;

  for (char c : line) {
    while (1) {
      char current = PATTERN[cursor % PATTERN.size()];
      total++;
      cursor++;
      if (current == c) {
        break;
      }
      // print("total: {}, cursor: {}, cursor: {}, \n", total);
    };
  }
  return total;
}

int part2(string line) {
  // std::map<char, size_t> dist = {
  //     {'r', 6}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5},
  // };
  string distanceOrder = "rvbgyo";
  size_t total = 0;
  string orderedInput = "";

  std::array<int, 6> rank{};
  rank.fill(6);
  for (size_t i = 0; i < distanceOrder.size(); ++i) {
    rank[static_cast<char>(distanceOrder[i])] = i;
  }

  std::sort(line.begin(), line.end(),
            [&rank](char a, char b) { return rank[a] < rank[b]; });
  // print("{}\n", line);
  return part1(line);

  return total;
}

int main(int argc, char **argv) {
  string part = argc > 1 ? argv[1] : "";
  string line;
  vector<string> lines;

  while (std::getline(std::cin, line)) {
    lines.push_back(line);
  }

  string line0 = lines[0];
  if (part != "2")
    std::cout << "part1: " << part1(line0) << "\n";
  if (part != "1")
    std::cout << "part2: " << part2(line0) << "\n";
}
