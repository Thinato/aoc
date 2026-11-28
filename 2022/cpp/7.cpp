#include <cstddef>
#include <iostream>
#include <ranges>
#include <string>
#include <string_view>
#include <vector>

using std::print;
using std::string;
using std::vector;

const uint MAX_DISK_SPACE = 70000000;
const uint REQUIRED_DISK_SPACE = 30000000;

enum ItemKind { File, Dir };
struct Item {
  Item *parent;
  string name;
  int size{0};
  ItemKind kind = ItemKind::Dir;
  vector<Item> children{vector<Item>()};

  void addItem(Item item) { children.push_back(item); }
};

vector<string> split(string text) {
  std::string_view sv = text;
  std::string_view delim = " ";
  vector<string> tokens;
  for (const auto word : std::views::split(sv, delim)) {
    tokens.emplace_back(std::string_view(word));
  }
  return tokens;
}

string kindStr(ItemKind kind) {
  return kind == ItemKind::File ? "File" : "Dir";
}

uint getAvailableSpace(Item root) { return MAX_DISK_SPACE - root.size; }

void printItems(Item root, int level = 0) {
  for (int i = level; i > 0; i--) {
    print("  ");
  }
  print("{} ({}, {})\n", root.name, kindStr(root.kind), root.size);
  for (auto child : root.children) {
    printItems(child, level + 1);
  }
}

void defineSizeOfDirs(Item *root) {
  for (uint i = 0; i < root->children.size(); i++) {
    auto child = &root->children.at(i);
    if (child->kind == ItemKind::Dir) {
      defineSizeOfDirs(&root->children.at(i));
      root->size += child->size;
    } else {
      root->size += child->size;
    }
  }
}

Item parseInput(vector<string> lines) {
  Item root = {nullptr, "/"};
  Item *currentItem = &root;
  for (string line : lines) {
    auto tokens = split(line);
    switch (tokens.at(0).at(0)) {
    case '$': // command
      if (tokens.at(1) == "cd") {
        if (tokens.at(2) == "/") {
          break;
        } else if (tokens.at(2) == "..") {
          currentItem = currentItem->parent;
          break;
        } else {
          for (uint i = 0; i < currentItem->children.size(); i++) {
            if (currentItem->children.at(i).name == tokens.at(2)) {
              currentItem = &currentItem->children.at(i);
              break;
            }
          }
          break;
        }
      }
      break;
    case 'd':
      currentItem->addItem({currentItem, tokens.at(1)});
      break;
    default:
      currentItem->addItem(
          {currentItem, tokens.at(1), std::stoi(tokens.at(0)), ItemKind::File});
      // currentItem->size += std::stoi(tokens.at(0));
      break;
    }
  }
  defineSizeOfDirs(&root);
  return root;
}

void searchDirs(Item root, int *result) {
  for (auto item : root.children) {
    if (item.kind == ItemKind::Dir && item.size <= 100000) {
      // print("adding {}\n", item.size);
      (*result) += item.size;
    }
    searchDirs(item, result);
  }
}

int part1(vector<string> lines) {
  Item root = parseInput(lines);
  // print("\n");
  // printItems(root);
  int result = 0;
  searchDirs(root, &result);
  return result;
}

void searchDirToDelete(Item root, vector<Item> *result, int spaceToFree) {

  for (auto item : root.children) {
    if (item.kind == ItemKind::Dir && item.size >= spaceToFree) {
      // print("suitable dir: {}\n", item.name);
      result->push_back(item);
    }
    searchDirToDelete(item, result, spaceToFree);
  }
}

int part2(vector<string> lines) {
  Item root = parseInput(lines);
  // print("\n");
  // printItems(root);
  vector<Item> result;
  int spaceToFree = REQUIRED_DISK_SPACE - getAvailableSpace(root);
  searchDirToDelete(root, &result, spaceToFree);
  Item smallest = root;
  for (auto item : result) {
    if (item.size < smallest.size) {
      smallest = item;
    }
  }
  return smallest.size;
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
