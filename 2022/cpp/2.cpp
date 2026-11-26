#include <iostream>
#include <string>
#include <vector>

using std::string;
using std::vector;

int part1(vector<string> lines) {
  int totalScore = 0;
  for (string line : lines) {
    char op = line.at(0);
    char me = line.at(2);

    int score = 0;
    switch (me) {
    case 'X':          // rock
      if (op == 'A') { // rock
        score += 3;
      } else if (op == 'B') { // paper
        score += 0;
      } else if (op == 'C') { // scissors
        score += 6;
      }
      score += 1;
      break;
    case 'Y':          // paper
      if (op == 'A') { // rock
        score += 6;
      } else if (op == 'B') { // paper
        score += 3;
      } else if (op == 'C') { // scissors
        score += 0;
      }
      score += 2;
      break;
    case 'Z':          // scissors
      if (op == 'A') { // rock
        score += 0;
      } else if (op == 'B') { // paper
        score += 6;
      } else if (op == 'C') { // scissors
        score += 3;
      }
      score += 3;
      break;
    }

    totalScore += score;
  }

  return totalScore;
}

int part2(vector<string> lines) {
  int totalScore = 0;
  for (string line : lines) {
    char op = line.at(0);
    char me = line.at(2);

    int score = 0;
    switch (me) {
    case 'X':          // loose
      if (op == 'A') { // rock
        score += 3;
      } else if (op == 'B') { // paper
        score += 1;
      } else if (op == 'C') { // scissors
        score += 2;
      }
      break;
    case 'Y':          // draw
      if (op == 'A') { // rock
        score += 1;
      } else if (op == 'B') { // paper
        score += 2;
      } else if (op == 'C') { // scissors
        score += 3;
      }
      score += 3;
      break;
    case 'Z':          // win
      if (op == 'A') { // rock
        score += 2;
      } else if (op == 'B') { // paper
        score += 3;
      } else if (op == 'C') { // scissors
        score += 1;
      }
      score += 6;
      break;
    }

    totalScore += score;
  }

  return totalScore;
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
