#include <algorithm>
#include <iostream>
#include <map>
#include <queue>
#include <ranges>
#include <set>
#include <string>
#include <string_view>
#include <tuple>
#include <utility>
#include <vector>

using std::map;
using std::print;
using std::set;
using std::string;
using std::tuple;
using std::vector;

struct Coord {
  double x;
  double y;
};

struct Graph {
  map<int, set<int>> data = {};
  map<int, tuple<int, int>> coord = {};

  void addVertex(int a) {
    if (!data.contains(a)) {
      data.insert({a, {}});
    }
  }
  void addEdge(int a, int b) {
    addVertex(a);
    addVertex(b);
    data.at(a).insert(b);
    data.at(b).insert(a);
  }

  std::vector<int> findPath(int start, int end) {
    if (!data.contains(start) || !data.contains(end)) {
      throw;
    }

    std::queue<int> queue;
    set<int> visited;
    map<int, int> parent;

    queue.push(start);
    visited.insert(start);

    while (!queue.empty()) {
      int current = queue.front();
      queue.pop();

      if (current == end) {
        std::vector<int> path;

        for (int i = end; i != start; i = parent[i]) {
          path.push_back(i);
        }

        path.push_back(start);
        std::reverse(path.begin(), path.end());
        return path;
      }

      for (int neigh : data.at(current)) {
        if (!visited.contains(neigh)) {
          visited.insert(neigh);
          parent[neigh] = current;
          queue.push(neigh);
        }
      }
    }

    // throw;
    return {};
  }

  std::map<int, int> bfsDistances(const vector<int> &starts) {
    map<int, int> dists;
    std::queue<int> queue;

    for (int i : starts) {
      if (data.contains(i) && !dists.contains(i)) {
        dists[i] = 0;
        queue.push(i);
      }
    }

    while (!queue.empty()) {
      int curr = queue.front();
      queue.pop();

      for (int neigh : data.at(curr)) {
        if (!dists.contains(neigh)) {
          dists[neigh] = dists[curr] + 1;
          queue.push(neigh);
        }
      }
    }

    return dists;
  }

  Coord getCoordinate(int targetId, int v1, Coord p1, int v2, Coord p2, int v3,
                      Coord p3) {
    // findPath(v1, 2026);
    // findPath(v2, 2026);
    // findPath(v3, 2026);

    std::vector<int> corners;
    for (const auto &[node, nbrs] : data) {
      if (nbrs.size() == 2) {
        corners.push_back(node);
      }
    }
    auto it = data.at(corners[0]).begin();
    int neighRow = *it++;
    int neighCol = *it;

    // print("corners:{}\n", corners);
    // print("row    :{}\n", neighRow);
    // print("col    :{}\n", neighCol);

    auto distanceCorners = bfsDistances(corners);
    auto distanceRow = bfsDistances({neighRow});
    auto distanceCol = bfsDistances({neighCol});

    // print("Dcorners:{}\n", distanceCorners);
    // print("Drow    :{}\n", distanceRow);
    // print("Dcol    :{}\n", distanceCol);

    int width = std::min(findPath(corners.at(0), corners[1]).size(),
                         std::min(findPath(corners.at(0), corners[2]).size(),
                                  findPath(corners.at(0), corners[3]).size()));
    print("width: {}\n", width);

    int d01 = findPath(corners[0], corners[1]).size();
    // int d02 = findPath(corners.at(0), corners[2]).size();

    map<int, int> dTopLeft = bfsDistances({corners[2]});
    map<int, int> dTopRight = bfsDistances({corners[3]});
    // if (d01 == width) {
    //   // assume this is top right
    //   dTopRight = bfsDistances({corners[3]});
    // } else {
    //   throw;
    //   dTopRight = bfsDistances({corners[3]});
    // }
    // else {
    //   throw;
    // }

    // TODO: fix this
    // auto getGridPos = [&](int v) -> std::pair<int, int> {
    //   int r = (distanceCorner[v] - distanceRow[v] + 1) / 2;
    //   int c = (distanceCorner[v] - distanceCol[v] + 1) / 2;
    // };
    //   return {r, c};

    auto getGridPos = [&](int id) -> std::pair<int, int> {
      int c = (dTopLeft[id] - dTopRight[id] + width) / 2;
      int r = dTopLeft[id] - c;
      return {r, c};
    };

    auto [r1, c1] = getGridPos(v1);
    auto [r2, c2] = getGridPos(v2);
    auto [r3, c3] = getGridPos(v3);
    auto [rt, ct] = getGridPos(targetId);

    double dy = p1.y - r1;
    double dx = p1.x - c1;

    print("1: {}, {}\n", c1 + dx, r1 + dy);
    print("2: {}, {}\n", c2 + dx, r2 + dy);
    print("3: {}, {}\n", c3 + dx, r3 + dy);
    print("t: {}, {}\n", ct + dx, rt + dy);

    // lol this is so wrong
    print("answer?: {},{}\n", ct + dx, rt + dy);

    return {0, 0};
  }
};

Graph parse(vector<string> lines) {
  Graph graph = {};
  for (string line : lines) {

    auto dashPos = line.find('-');

    int firstVal = std::stoi(std::string(line.substr(0, dashPos)));

    auto secondPart = line.substr(dashPos + 1);

    std::vector<int> listVals =
        secondPart | std::views::split(',') |
        std::views::transform([](auto &&subrange) {
          return std::stoi(std::string(std::string_view(subrange)));
        }) |
        std::ranges::to<std::vector>();
    graph.addVertex(firstVal);
    for (auto i : listVals) {
      graph.addEdge(firstVal, i);
    }
  }
  return graph;
}

int part1(vector<string> lines) {
  auto graph = parse(lines);

  // std::queue<int> queue;
  // map<int, int> dists;
  //
  // for (auto [vertex, neigh] : graph.data) {
  //   if (neigh.size() <= 3) {
  //     // if not in borders
  //     queue.push(vertex);
  //     dists[vertex] = 0;
  //   }
  // }
  //
  // int maxDist = 0;
  //
  // while (!queue.empty()) {
  //   int curr = queue.front();
  //   queue.pop();
  //
  //   for (int neigh : graph.data.at(curr)) {
  //     if (!dists.contains(neigh)) {
  //       dists[neigh] = dists[curr] + 1;
  //       if (dists.at(neigh) > maxDist) {
  //         maxDist = dists.at(neigh);
  //       }
  //       queue.push(neigh);
  //     }
  //   }
  // }
  //
  // for (auto [v, d] : dists) {
  //   if (d == maxDist) {
  //     return v;
  //   }
  // }
  vector<int> borders;
  for (auto &[vertex, neigh] : graph.data) {
    if (neigh.size() <= 3) {
      borders.push_back(vertex);
    }
  }

  auto dists = graph.bfsDistances(borders);

  int center = 0;
  int maxDist = 0;
  for (const auto &[v, d] : dists) {
    if (d > maxDist) {
      maxDist = d;
      center = v;
    }
  }

  return center;
}

int part2(vector<string> lines) {
  auto graph = parse(lines);
  vector<int> corners = {}; // size=4
  for (auto i : graph.data) {
    // find conrner
    if (i.second.size() == 2) {
      corners.push_back(i.first);
    }
  }
  print("\n");
  // print("0-1 {}\n", graph.findPath(corners[0], corners[1]).size());
  // print("0-2 {}\n", graph.findPath(corners[0], corners[2]).size());
  // print("0-3 {}\n", graph.findPath(corners[0], corners[3]).size());

  auto coords =
      graph.getCoordinate(2026, 1, {47, 30}, 2, {29, 59}, 3, {56, 35});

  // for (auto coord : coords) {
  //   print("{}: {},{}\n", coord.first, coord.second.x, coord.second.y);
  // }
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
