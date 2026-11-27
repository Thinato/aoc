#include <cmath>
#include <iostream>
#include <print>
#include <ranges>
#include <string>
#include <string_view>
#include <vector>

using std::print;
using std::string;
using std::vector;

struct move {
  int qty;
  int from;
  int to;
};

struct moveSet {
  vector<vector<char>> context;
  vector<move> moves;
};

void printMoveSet(moveSet moveset) {
  uint maxSize = 0;
  for (uint i = 0; i < moveset.context.size(); i++) {
    if (moveset.context.at(i).size() > maxSize) {
      maxSize = moveset.context.at(i).size();
    }
  }
  for (int i = maxSize - 1; i >= 0; i--) {
    for (uint j = 0; j < moveset.context.size(); j++) {
      if ((uint)i < moveset.context.at(j).size()) {
        print("[{}]", moveset.context.at(j).at(i));
      } else {
        print("[ ]");
      }

      if (j != moveset.context.size() - 1) {
        print(" ");
      }
    }
    std::cout << std::endl;
  }
  std::cout << std::endl;
}

moveSet parseInput(vector<string> lines) {
  int stackCount = 0;
  moveSet result;
  vector<vector<char>> context;

  for (string line : lines) {
    if (stackCount == 0) {
      stackCount = floor((line.size() + 1) / 4);
      for (int i = 0; i < stackCount; i++) {
        context.push_back(vector<char>());
      }
    }

    for (uint i = 0; i < line.size(); i++) {
      char c = line.at(i);

      if (c == '[') {
        char box = line.at(i + 1);
        int currentStack = floor((i + 3) / 4);

        auto vec = &context.at(currentStack);
        vec->insert(vec->begin(), box);
      }
    }
    if (line.starts_with("move")) {
      std::string_view sv = line;
      std::string_view delim = " ";
      vector<string> tokens;
      for (const auto word : std::views::split(sv, delim)) {
        tokens.emplace_back(std::string_view(word));
      }
      move mov = {std::stoi(tokens[1]), std::stoi(tokens[3]) - 1,
                  std::stoi(tokens[5]) - 1};
      result.moves.push_back(mov);
    }
  }
  result.context = context;

  return result;
}

void performMove() {}

string part1(vector<string> lines) {
  auto input = parseInput(lines);

  for (uint m = 0; m < input.moves.size(); m++) {
    auto move = input.moves.at(m);
    // print("{}/{}", m, input.moves.size() - 1);
    // for (auto move : input.moves) {
    // std::cout << std::endl;
    // printMoveSet(input);
    // print("move {} from {} to {}\n", move.qty, move.from, move.to);
    for (int i = 0; i < move.qty; i++) {
      char box = input.context.at(move.from).back();
      input.context.at(move.from).pop_back();
      auto vec = &input.context.at(move.to);
      vec->push_back(box);
    }
  }
  string result = "";
  for (auto i : input.context) {
    result.push_back(i.back());
  }

  return result;
}

string part2(vector<string> lines) {
  auto input = parseInput(lines);

  for (uint m = 0; m < input.moves.size(); m++) {
    auto move = input.moves.at(m);
    vector<char> buffer;
    for (int i = 0; i < move.qty; i++) {
      char box = input.context.at(move.from).back();
      input.context.at(move.from).pop_back();
      buffer.insert(buffer.begin(), box);
    }

    for (auto box : buffer) {
      input.context.at(move.to).push_back(box);
    }
  }
  string result = "";
  for (auto i : input.context) {
    result.push_back(i.back());
  }

  return result;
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
