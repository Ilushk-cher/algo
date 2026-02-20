#include <algorithm>
#include <climits>
#include <cmath>
#include <iostream>
#include <set>
#include <vector>

struct Cell {
  int x, y;
  int time;
  int dist;

  int Cost() const {
    return time + dist;
  }

  Cell(int x, int y, int time, int dist) : x(x), y(y), time(time), dist(dist) {
  }

  bool operator<(const Cell& other) const {
    if (Cost() != other.Cost()) {
      return Cost() < other.Cost();
    }
    if (x != other.x) {
      return x < other.x;
    }
    return y < other.y;
  }
};

extern int GetDistance(int x_1, int y_1, int x_2, int y_2) {
  return abs(x_1 - x_2) + abs(y_1 - y_2);
}

int main() {
  int rows_num = 0;
  int columns_num = 0;
  int start_x = 0;
  int start_y = 0;
  int end_x = 0;
  int end_y = 0;

  std::cin >> rows_num >> columns_num >> start_x >> start_y >> end_x >> end_y;

  start_x--;
  start_y--;
  end_x--;
  end_y--;

  std::vector<std::string> field(rows_num);
  for (int i = 0; i < rows_num; ++i) {
    std::cin >> field[i];
  }

  if (field[start_x][start_y] == '#' || field[end_x][end_y] == '#') {
    std::cout << "-1\n";
    return 0;
  }

  std::vector<std::vector<int>> distances(rows_num, std::vector<int>(columns_num, INT_MAX));
  std::vector<std::vector<std::pair<int, int>>> parent(
      rows_num, std::vector<std::pair<int, int>>(columns_num, {-1, -1})
  );
  std::vector<std::vector<char>> direction_parent(rows_num, std::vector<char>(columns_num, ' '));

  std::set<Cell> open_set;
  distances[start_x][start_y] = 0;
  int dist_start = GetDistance(start_x, start_y, end_x, end_y);
  open_set.insert(Cell(start_x, start_y, 0, dist_start));

  const std::vector<int> dx = {-1, 0, 1, 0};
  const std::vector<int> dy = {0, 1, 0, -1};
  const std::vector<char> directions = {'N', 'E', 'S', 'W'};

  bool is_found = false;

  while (!open_set.empty()) {
    Cell current = *open_set.begin();
    open_set.erase(open_set.begin());

    int cur_x = current.x;
    int cur_y = current.y;

    if (cur_x == end_x && cur_y == end_y) {
      is_found = true;
      break;
    }

    for (int i = 0; i < 4; i++) {
      int new_x = cur_x + dx[i];
      int new_y = cur_y + dy[i];

      if (new_x < 0 || new_x >= rows_num || new_y < 0 || new_y >= columns_num ||
          field[new_x][new_y] == '#') {
        continue;
      }

      int moving_time = (field[new_x][new_y] == '.') ? 1 : 2;
      int new_time = distances[cur_x][cur_y] + moving_time;

      if (new_time < distances[new_x][new_y]) {
        auto iter = open_set.find(
            Cell(new_x, new_y, distances[new_x][new_y], GetDistance(new_x, new_y, end_x, end_y))
        );
        if (iter != open_set.end()) {
          open_set.erase(iter);
        }

        distances[new_x][new_y] = new_time;
        parent[new_x][new_y] = {cur_x, cur_y};
        direction_parent[new_x][new_y] = directions[i];

        int new_dist = GetDistance(new_x, new_y, end_x, end_y);
        open_set.insert(Cell(new_x, new_y, new_time, new_dist));
      }
    }
  }

  if (!is_found) {
    std::cout << "-1\n";
    return 0;
  }

  std::cout << distances[end_x][end_y] << "\n";

  std::vector<char> path;
  int cur_x = end_x;
  int cur_y = end_y;
  while (cur_x != start_x || cur_y != start_y) {
    path.push_back(direction_parent[cur_x][cur_y]);
    auto par = parent[cur_x][cur_y];
    cur_x = par.first;
    cur_y = par.second;
  }
  std::reverse(path.begin(), path.end());

  for (char dir : path) {
    std::cout << dir;
  }
  std::cout << "\n";
}