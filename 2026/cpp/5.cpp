#include <algorithm>
#include <iostream>
#include <map>
#include <queue>
#include <set>
#include <sstream>
#include <string>
#include <vector>

using std::map;
using std::print;
using std::set;
using std::string;
using std::vector;

enum Operator {
  Append,
  Multiply,
  Divide,
  Replace,
  Octal,
  Back,
};

struct Operation {
  Operator op;
  int a = 0;
  int b = 0;

  void debug() {
    std::cout << "[";
    switch (op) {
    case Operator::Append:
      std::cout << a;
      break;
    case Operator::Back:
      std::cout << "bksp";
      break;
    case Operator::Multiply:
      std::cout << '*' << a;
      break;
    case Operator::Divide:
      std::cout << '/' << a;
      break;
    case Operator::Replace:
      std::cout << a << "->" << b;
      break;
    case Operator::Octal:
      std::cout << "oct";
      break;
    }
    std::cout << "]";
  }
};

vector<Operation> parse(string text) {
  std::istringstream iss(text);
  std::vector<std::string> words;
  std::string word;

  while (iss >> word) {
    words.push_back(word);
  }
  vector<Operation> ops = {};

  for (const auto &w : words) {
    switch (w.at(1)) {
    case 'o':
      ops.push_back({Operator::Octal});
      break;
    case '*':
      ops.push_back({Operator::Multiply, std::stoi(string(1, w.at(2)))});
      break;
    case '/':
      ops.push_back({Operator::Divide, std::stoi(string(1, w.at(2)))});
      break;
    case 'b':
      ops.push_back({Operator::Back});
      break;
    default:
      if (w.at(2) == '-') {
        ops.push_back({Operator::Replace, std::stoi(string(1, w.at(1))),
                       std::stoi(string(1, w.at(4)))});
      } else {
        ops.push_back({Operator::Append, std::stoi(string(1, w.at(1)))});
      }
      break;
    }
  }

  return ops;
}

void executeOperation(int *result, Operation op) {
  string num = std::to_string(*result);
  switch (op.op) {
  case Operator::Append:
    num += std::to_string(op.a);
    if (std::stoi(num) < 10000)
      *result = std::stoi(num);
    return;
  case Operator::Back:
    num.pop_back();
    if (num.empty())
      *result = 0;
    else
      *result = std::stoi(num);
    return;
  case Operator::Multiply:
    if (*result * op.a < 10000)
      *result *= op.a;
    return;
  case Operator::Divide:
    *result = floor(*result / op.a);
    return;
  case Operator::Replace:
    std::replace(num.begin(), num.end(), op.a + '0', op.b + '0');
    *result = std::stoi(num);
    return;
  case Operator::Octal:
    std::stringstream ss;
    ss << std::oct << *result;
    if (std::stoi(ss.str()) < 10000)
      *result = std::stoi(ss.str());
    return;
  }
}

int execute(vector<Operation> ops) {
  int result = 0;
  for (auto op : ops) {
    // op.debug();
    executeOperation(&result, op);
    // print("executeOperation: {}\n", result);
  }
  return result;
}

// This was working on part1, but it was too innefficient for part2 :(
//
// template <typename Callback>
// void backtrack(const std::vector<Operation> &arr,
//                std::vector<Operation> &current, std::vector<size_t> &counts,
//                size_t maxRepeat, bool part2) {
//   if (!current.empty()) {
//     results.push_back(current);
//   }
//
//   if (current.size() == maxRepeat && !part2) {
//     return;
//   }
//
//   for (size_t i = 0; i < arr.size(); ++i) {
//     if (counts[i] >= maxRepeat) {
//       continue;
//     }
//     if (current.empty() && arr[i].op != Operator::Append) {
//       continue;
//     }
//
//     current.push_back(arr[i]);
//
//     if (execute(current) <= 9999) {
//       counts[i]++;
//       backtrack(arr, current, counts, maxRepeat, part2);
//       counts[i]--;
//     }
//
//     current.pop_back();
//   }
// }

// vector<vector<Operation>> getAllPermutations(vector<Operation> arr,
//                                              bool part2 = false) {
//   vector<vector<Operation>> results;
//   vector<Operation> current;
//   current.reserve(part2 ? arr.size() * 3 : 3);
//   vector<size_t> counts(arr.size(), 0);
//   size_t validCount = 0;
//
//   backtrack(arr, current, counts, 3, results, part2);
//   return results;
// }

int part1(string line) {
  auto ops = parse(line);
  // auto permutations = getAllPermutations(ops);
  // set<int> results = {};
  // // print("\n");
  // for (auto p : permutations) {
  //   for (auto i : p) {
  //     // i.debug();
  //     // print(" ");
  //   }
  //   int re = execute(p);
  //   // print(": {}", re);
  //   // print("\n");
  //   results.insert(execute(p));
  // }
  // for (auto r : results) {
  //   // print("result: {}\n", r);
  //   result += r;
  // }
  vector<bool> seen(10000, false);
  vector<int> level = {0};
  seen[0] = true;
  int result = 0;
  for (int presses = 0; presses <= 3; presses++) {
    vector<int> next;
    for (int value : level) {
      result += value;
      if (presses == 3)
        continue;
      for (auto op : ops) {
        int n = value;
        executeOperation(&n, op);
        if (!seen[n]) {
          seen[n] = true;
          next.push_back(n);
        }
      }
    }
    level = next;
  }
  return result;
}

long part2(string line) {
  auto ops = parse(line);
  vector<bool> seen(10000, false);
  std::queue<int> q;
  q.push(0);
  seen[0] = true;
  long result = 0;
  while (!q.empty()) {
    int value = q.front();
    q.pop();
    result += value;
    for (auto op : ops) {
      int n = value;
      executeOperation(&n, op);
      if (!seen[n]) {
        seen[n] = true;
        q.push(n);
      }
    }
  }
  return result;
}

int main(int argc, char **argv) {
  string part = argc > 1 ? argv[1] : "";
  string line;
  vector<string> lines;

  while (std::getline(std::cin, line)) {
    lines.push_back(line);
  }

  if (part != "2")
    std::cout << "part1: " << part1(lines[0]) << "\n";
  if (part != "1")
    std::cout << "part2: " << part2(lines[0]) << "\n";
}
