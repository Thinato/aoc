#include <iostream>
#include <string>
#include <vector>

using std::print;
using std::string;
using std::vector;

int part1(vector<string> lines) {
  size_t squareCount = 0;
  // print("\n");
  for (size_t i = 0; i < lines.size(); i++) {
    for (size_t j = 0; j < lines[i].size(); j++) {
      size_t diff = 0;
      if (lines[i][j] == '#') {
        for (size_t k = j + 1; k < lines[i].size(); k++) {
          if (lines[i][k] == '#') {
            diff = k - j;
            if (lines[i + diff][j] == '#' && lines[i + diff][k] == '#') {
              squareCount++;
              // print("i: {}, j: {}, k: {}, diff: {}\n", i, j, k, diff);
            }
          }
        }
      }
    }
  }
  return squareCount;
}

int part2(vector<string> lines) {
  size_t squareCount = 0;
  // print("\n");
  auto isTree = [&](size_t i, size_t j) {
    return i >= 0 && i < lines.size() && j >= 0 && j < lines[i].size() &&
           lines[i][j] == '#';
  };
  for (size_t i = 0; i < lines.size(); i++) {
    for (size_t j = 0; j < lines[i].size(); j++) {
      if (isTree(i, j)) {
        for (size_t k = j + 1; k < lines[i].size(); k++) {
          size_t xDiff = k - j;
          if (isTree(i, k)) {
            if (isTree(i + xDiff, j) && isTree(i + xDiff, k)) {
              squareCount++;
              // print("i: {}, j: {}, k: {}, diff: {}\n", i, j, k, diff);
            }
          }
          for (size_t l = i + 1; l < lines.size(); l++) {
            if (isTree(l, k)) {
              size_t yDiff = l - i;
              if (isTree(i + xDiff, j - yDiff) &&
                  isTree(i + xDiff + yDiff, j - yDiff + xDiff)) {
                squareCount++;
                // print("i: {}, j: {}, k: {}, diff: {}\n", i, j, k, diff);
              }
            }
          }
        }
      }
    }
  }
  return squareCount;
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
