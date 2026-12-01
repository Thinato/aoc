#include <algorithm>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

using std::print;
using std::stoi;
using std::string;
using std::vector;

int part1(vector<string> lines) {
  std::unordered_map<std::string, int> map;
  for (string line : lines) {
    map[line]++;
  }
  vector<std::pair<string, int>> sorted_counts(map.begin(), map.end());

  std::sort(sorted_counts.begin(), sorted_counts.end(),
            [](const auto &a, const auto &b) { return a.second > b.second; });

  size_t result = stoi(sorted_counts[0].first) * stoi(sorted_counts[1].first) *
                  stoi(sorted_counts[2].first);

  return result;
}

int part2(vector<string> lines) {
  std::unordered_map<std::string, int> map;
  for (string line : lines) {
    map[line]++;
  }
  vector<std::pair<string, int>> sorted_counts(map.begin(), map.end());

  std::sort(sorted_counts.begin(), sorted_counts.end(),
            [](const auto &a, const auto &b) { return a.second < b.second; });

  size_t result = stoi(sorted_counts[0].first) * stoi(sorted_counts[1].first) *
                  stoi(sorted_counts[2].first);

  return result;
  return 0;
}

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
