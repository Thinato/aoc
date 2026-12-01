#include <cmath>
#include <iostream>
#include <set>
#include <string>
#include <tuple>
#include <vector>

using std::print;
using std::string;
using std::vector;

struct Coord {
  int x;
  int y;
};

bool isTailAttached(Coord head, Coord tail) {
  if (std::abs(head.x - tail.x) > 1 || std::abs(head.y - tail.y) > 1) {
    return false;
  }
  return true;
}

int part1(vector<string> lines) {
  Coord head = {0, 0};
  Coord tail = {0, 0};
  std::set<std::tuple<int, int>> tailVisited;

  tailVisited.emplace(tail.x, tail.y);

  for (string line : lines) {
    char direction = line[0];
    size_t stepCount = std::stoi(line.substr(2));

    switch (direction) {
    case 'L':
      for (size_t i = 0; i < stepCount; i++) {
        head.x--;
        if (!isTailAttached(head, tail)) {
          tail.x = head.x + 1;
          tail.y = head.y;
          tailVisited.emplace(tail.x, tail.y);
        }
      }
      break;
    case 'R':
      for (size_t i = 0; i < stepCount; i++) {
        head.x++;
        if (!isTailAttached(head, tail)) {
          tail.x = head.x - 1;
          tail.y = head.y;
          tailVisited.emplace(tail.x, tail.y);
        }
      }
      break;
    case 'U':
      for (size_t i = 0; i < stepCount; i++) {
        head.y++;
        if (!isTailAttached(head, tail)) {
          tail.x = head.x;
          tail.y = head.y - 1;
          tailVisited.emplace(tail.x, tail.y);
        }
      }
      break;
    case 'D':
      for (size_t i = 0; i < stepCount; i++) {
        head.y--;
        if (!isTailAttached(head, tail)) {
          tail.x = head.x;
          tail.y = head.y + 1;
          tailVisited.emplace(tail.x, tail.y);
        }
      }
      break;
    default:
      throw;
    }
  }

  // for (auto i : tailVisited) {
  //   print("visited: {}\n", i);
  // }
  return tailVisited.size();
}

void moveTail(Coord &head, vector<Coord> &tail,
              std::set<std::tuple<int, int>> tailVisited) {
  if (isTailAttached(head, tail[0])) {
    return;
  } else {
    tail[0].x = head.x - 1;
    tail[0].y = head.y;
  }
  for (size_t i = 1; i < tail.size(); i++) {
    if (!isTailAttached(tail[i - 0], tail[i])) {
      tail[i].x = tail[i - 1].x - 1;
      tail[i].y = head.y;
    }
  }
  tailVisited.emplace(tail[9].x, tail[9].y);
}

int part2(vector<string> lines) {
  Coord head = {0, 0};
  vector<Coord> tail = {
      {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0},
      {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0},
  };
  std::set<std::tuple<int, int>> tailVisited;
  tailVisited.emplace(tail[9].x, tail[9].y);

  for (string line : lines) {
    char direction = line[0];
    size_t stepCount = std::stoi(line.substr(2));

    switch (direction) {
    case 'L':
      for (size_t i = 0; i < stepCount; i++) {
        head.x--;
        moveTail(head, tail, tailVisited);
      }
      break;
    case 'R':
      for (size_t i = 0; i < stepCount; i++) {
        head.x++;
        moveTail(head, tail, tailVisited);
      }
      break;
    case 'U':
      for (size_t i = 0; i < stepCount; i++) {
        head.y++;
        moveTail(head, tail, tailVisited);
      }
      break;
    case 'D':
      for (size_t i = 0; i < stepCount; i++) {
        head.y--;
        moveTail(head, tail, tailVisited);
      }
      break;
    default:
      throw;
    }
  }

  // for (auto i : tailVisited) {
  //   print("visited: {}\n", i);
  // }
  return tailVisited.size();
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
