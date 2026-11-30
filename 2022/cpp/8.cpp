#include <ios>
#include <iostream>
#include <string>
#include <vector>

using std::print;
using std::string;
using std::vector;

vector<vector<uint>> parse(vector<string> lines) {
  vector<vector<uint>> map;
  for (uint i = 0; i < lines.size(); i++) {
    map.push_back(vector<uint>());
    for (uint j = 0; j < lines.at(i).size(); j++) {
      map.at(i).push_back(static_cast<unsigned int>(lines.at(i).at(j) - '0'));
    }
  }
  return map;
}

int part1(vector<string> lines) {
  auto map = parse(lines);
  uint visibleCount = 0;

  const size_t rows = map.size();
  const size_t cols = map.at(0).size();
  const size_t totalSize = rows * cols;

  for (size_t k = 0; k < totalSize; k++) {
    size_t i = k / cols;
    size_t j = k % cols;

    // validate edges
    if (i == 0 || j == 0 || i == map.size() - 1 || j == map.at(i).size() - 1) {
      visibleCount++;
      continue;
    }

    // validate neighbors
    bool visible = false;
    bool left = true;
    bool right = false;
    bool top = true;
    bool bottom = false;
    size_t target = map.at(i).at(j);

    for (size_t horizontal = 0; horizontal < cols; horizontal++) {
      if (horizontal == j) {
        if (left) {
          // print("\n{} is visible at x{}, y{} from left\n", target, i, j);
          visible = true;
          break;
        }
        right = true;
        continue;
      }

      size_t current = map.at(i).at(horizontal);
      if (horizontal < j && left) {
        if (current >= target) {
          left = false;
        }
      } else if (horizontal > j && right) {
        // print("\ncurrent: {}, target: {}", current, target);
        if (current >= target) {
          right = false;
        }
      }

      if (horizontal == rows - 1 && right) {
        // print("\n{} is visible at x{}, y{} from right\n", target, i, j);
        visible = true;
        break;
      }
    }

    if (visible) {
      visibleCount++;
      continue;
    }

    for (size_t vertical = 0; vertical < rows; vertical++) {
      if (vertical == i) {
        if (top) {
          // print("\n{} is visible at x{}, y{} from top\n", target, i, j);
          visible = true;
          break;
        }
        bottom = true;
        continue;
      }

      size_t current = map.at(vertical).at(j);
      if (vertical < i && top) {
        // print("\ncurrent: {}, target: {}", current, target);
        if (current >= target) {
          top = false;
        }
      } else if (vertical > i && bottom) {
        if (current >= target) {
          bottom = false;
        }
      }

      if (vertical == rows - 1 && bottom) {
        // print("\n{} is visible at x{}, y{} from bottom\n", target, i, j);
        visible = true;
        break;
      }
    }

    if (visible) {
      visibleCount++;
    }
  }
  return visibleCount;
}

int part2(vector<string> lines) {
  auto map = parse(lines);
  size_t maxScore = 0;

  // const size_t offset = 0;
  const size_t rows = map.size();
  const size_t cols = map.at(0).size();
  const size_t totalSize = rows * cols;

  for (size_t k = 0; k < totalSize; k++) {
    size_t i = k / cols; // row
    size_t j = k % cols; // col
    size_t currTree = map[i][j];

    size_t topScore = 0;
    size_t bottomScore = 0;
    size_t leftScore = 0;
    size_t rightScore = 0;

    for (size_t x = i; x-- > 0;) {
      topScore++;
      if (map[x][j] >= currTree)
        break;
    }

    for (size_t x = i + 1; x < rows; x++) {
      bottomScore++;
      if (map[x][j] >= currTree)
        break;
    }

    for (size_t y = j; y-- > 0;) {
      leftScore++;
      if (map[i][y] >= currTree)
        break;
    }

    for (size_t y = j + 1; y < cols; y++) {
      rightScore++;
      if (map[i][y] >= currTree)
        break;
    }

    // print("bot: {} top: {} lef: {} rig: {}\n", topScore, bottomScore,
    // leftScore,
    //       rightScore);
    size_t currentScore = topScore * bottomScore * leftScore * rightScore;
    // print("currentTree: {} at {},{}, score: {}\n", currTree, i, j,
    // currentScore);
    if (currentScore > maxScore) {
      maxScore = currentScore;
    }
  }

  return maxScore;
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
