#include <iostream>
#include <map>
#include <set>
#include <string>
#include <vector>

using std::print;
using std::string;
using std::vector;

bool match(string seq, string text) {
  for (size_t i = 0; i < text.size(); i++) {
    if (text.at(i) != '?' && text.at(i) != seq.at(i % seq.size())) {
      return false;
    }
  }
  return true;
}

string findSequence(string text) {
  if (match("r", text)) {
    return "r";
  }
  std::set<char> chars = {};
  string seq = "";

  for (size_t i = 0; i < text.size(); i++) {
    if (text.at(i) != '?')
      chars.insert(text.at(i));
  }

  if (chars.size() == 1) {
    return string(1, *chars.begin());
  }
  return seq;
}

int findLengthOfSeq(string text) {
  std::map<char, vector<int>> map = {};
  for (size_t i = 0; i < text.size(); i++) {
    char c = text.at(i);
    if (c == '?')
      continue;

    auto item = map.find(c);
    if (item != map.end()) {
      item->second.push_back(i);
    } else {
      map.emplace(c, vector<int>{static_cast<int>(i)});
    }
  }
  if (map.size() < 2) {
    return 1;
  }

  std::set<size_t> diffs = {};
  for (const auto &[c1, pos1] : map) {
    for (const auto &[c2, pos2] : map) {
      if (c1 == c2)
        continue;

      for (int i : pos1) {
        for (int j : pos2) {
          diffs.insert(std::abs(i - j));
        }
      }
    }
  }

  // if (text == "r?vb??og")
  print("{}\n", diffs);

  for (size_t i = 1; i < 1000000; i++) {
    bool passing = true;
    for (const auto &diff : diffs) {
      // if (text == "r?vb??og")
      // print("{} % {} = {}\n", diff, i, diff % i);
      if (diff % i == 0) {
        passing = false;
        break;
      }
    }
    if (passing) {
      return i;
    }
  }
  print("{}", text);
  throw;

  // for (const auto i : diffs) {
  //   print("{} \n", i);
  // }

  return 0;
}

int part1(vector<string> lines) {
  // print("\n");
  int result = 0;
  for (string line : lines) {
    int seq = findLengthOfSeq(line);
    result += seq;
  }
  // print("{}", text);
  return result;
}

int part2(vector<string> lines) {
  // print("\n");
  string text = "";
  for (string line : lines) {
    // line.;
    text += line;
  }
  print("{}\n", text);
  return findLengthOfSeq(text);
}

int main(int argc, char **argv) {
  string part = argc > 1 ? argv[1] : "";
  string line;
  vector<string> lines;

  while (std::getline(std::cin, line)) {
    lines.push_back(line);
  }

  // if (part != "2")
  //   std::cout << "part1: " << part1(lines) << "\n";
  if (part != "1")
    std::cout << "part2: " << part2(lines) << "\n";
}
