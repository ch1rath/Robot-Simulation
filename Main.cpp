#include <algorithm>
#include <iostream>
#include <queue>
#include <string>
#include <vector>

#include "API.h"

void printMaze();
void printOrientation();

void changeOrientationRight();
void changeOrientationLeft();

void DFSmini();
void DFS();

void exploreMaze();

std::vector<std::vector<int>> getNeighbors(int currentRow, int currentColumn);
void BFS(int sR, int sC);
std::vector<std::vector<int>> shortestPath(int sR, int Sc, int eR, int eC);

void goToCell(std::vector<std::vector<int>> path);

bool nextCellVisited();
void DFS3Directions();

void exploreMazeNew();

int initialRow = 0;
int initialColumn = 0;

int currentRow = initialRow;
int currentColumn = initialColumn;

int posCounter[4] = {0};
int pos = 1;

// orientation of the robot
// North - 0
// East - 1
// South - 2
// West - 3
// change the orientation whenever turned left or right
int orientation = 1;

// visited or not
int mazeVisited[7][7];

// represents a Cell and its walls
struct Cell {
  int N = 0, E = 0, S = 0, W = 0;
};

// representaion of maze with walls
std::vector<std::vector<Cell *>> mazeWalls;

// previous row matrix for BFS
std::vector<std::vector<int>> prevRow;

// previous column matrix for BFS
std::vector<std::vector<int>> prevColumn;

int main(int argc, char *argv[]) {
  API::log("Running...");
  API::setColor(0, 0, 'G');
  API::setText(0, 0, "S");
  API::setText(0, 6, "B1");
  API::setText(6, 6, "B2");
  API::setText(6, 0, "B3");

  for (int i = 0; i < 7; i++)
    for (int j = 0; j < 7; j++)
      API::setText(i, j, std::to_string(i) + std::to_string(j));

  // Initialize mazeVisited to all 0
  for (int i = 0; i < 7; i++)
    for (int j = 0; j < 7; j++)
      mazeVisited[i][j] = 0;

  // Initialize mazeWalls
  for (int i = 0; i < 7; i++) {
    std::vector<Cell *> vec;
    for (int j = 0; j < 7; j++) {
      vec.push_back(new Cell());
    }
    mazeWalls.push_back(vec);
  }

  // Initialize previous row matrix
  for (int i = 0; i < 7; i++) {
    std::vector<int> r{-1, -1, -1, -1, -1, -1, -1};
    prevRow.push_back(r);
  }

  // Initialize previous column matrix
  for (int i = 0; i < 7; i++) {
    std::vector<int> r{-1, -1, -1, -1, -1, -1, -1};
    prevColumn.push_back(r);
  }

  // Because there is a front wall
  // API::turnRight();

  // DFS();

  // exploreMaze();

  // API::log("Done");

  // print out the mazeWalls
  // for (int i = 0; i < 7; i++) {
  //   for (int j = 0; j < 7; j++) {
  //     std::string output = "";

  //     output += "( " + std::to_string(j) + ", " + std::to_string(i) + " ) " +
  //               std::to_string(mazeWalls[i][j]->N) + ",  " +
  //               std::to_string(mazeWalls[i][j]->E) + ",  " +
  //               std::to_string(mazeWalls[i][j]->S) + ",  " +
  //               std::to_string(mazeWalls[i][j]->W) + ",  ";

  //     API::log(output);
  //   }
  // }

  // std::vector<std::vector<int>> path = shortestPath(0, 0, 0, 6);
  //  for (auto cp : path) {
  //    API::log(std::to_string(cp[1]) + ", " + std::to_string(cp[0]));
  //  }
  // goToCell(path);

  // path = shortestPath(0, 6, 4, 2);
  // goToCell(path);
  // mazeWalls[0][0]->W = 1;
  // API::turnRight();
  // DFS3Directions();

  exploreMazeNew();

  std::vector<std::vector<int>> path = shortestPath(0, 0, 0, 6);
  for (auto cp : path) {
    API::log(std::to_string(cp[1]) + ", " + std::to_string(cp[0]));
  }
  goToCell(path);

  path = shortestPath(0, 6, 4, 2);
  goToCell(path);
}

void printMaze() {
  std::string output = "";

  for (int i = 6; i >= 0; i--) {
    std::string row = "";

    for (int j = 0; j < 7; j++) {
      row += std::to_string(mazeVisited[i][j]) + " ";
    }

    row += "\n";

    output += row;
  }

  output += "\n\n";

  API::log(output);
}

void printOrientation() {
  std::string output = "";

  switch (orientation) {
  case 0:
    output = "N";
    break;

  case 1:
    output = "E";
    break;

  case 2:
    output = "S";
    break;

  case 3:
    output = "W";
    break;

  default:
    break;
  }

  API::log("Orientation: " + output);
}

// change orientation when turned right
void changeOrientationRight() { orientation = (orientation + 1) % 4; }

// change orientation when turned left
void changeOrientationLeft() {
  if (orientation == 0)
    orientation = 3;
  else
    orientation -= 1;
}

void DFSmini() {
  if (API::wallFront())
    return;

  API::moveForward();
  DFSmini();
  API::turnRight();
  DFSmini();
  API::turnLeft();
  API::turnLeft();
  DFSmini();
  API::turnLeft();
  API::moveForward();
  API::turnRight();
  API::turnRight();
}

void DFS() {
  int currentRow = initialRow + posCounter[0] - posCounter[2];
  int currentColumn = initialColumn + posCounter[1] - posCounter[3];

  mazeVisited[currentRow][currentColumn] = 1;
  // printMaze();
  // printOrientation();

  posCounter[pos % 4]++;
  int nextRow = initialRow + posCounter[0] - posCounter[2];
  int nextColumn = initialColumn + posCounter[1] - posCounter[3];

  if (API::wallFront() || mazeVisited[nextRow][nextColumn] == 1) {
    posCounter[pos % 4]--;

    // if there is a wall add it to the mazeWalls
    if (API::wallFront()) {
      // API::log(std::to_string(currentColumn) + ", " +
      //          std::to_string(currentRow) + "  (WALL)  " +
      //          std::to_string(orientation));
      if (orientation == 0)
        mazeWalls[currentRow][currentColumn]->N = 1;
      else if (orientation == 1)
        mazeWalls[currentRow][currentColumn]->E = 1;
      else if (orientation == 2)
        mazeWalls[currentRow][currentColumn]->S = 1;
      else if (orientation == 3)
        mazeWalls[currentRow][currentColumn]->W = 1;
    }

    return;
  }

  // explore forward
  API::moveForward();
  DFS();

  // right explore
  API::turnRight();
  changeOrientationRight();

  pos++;
  DFS();

  // left explore
  API::turnLeft();
  changeOrientationLeft();

  API::turnLeft();
  changeOrientationLeft();

  pos += 2;
  DFS();

  // go back
  API::turnLeft();
  changeOrientationLeft();

  API::moveForward();

  API::turnRight();
  changeOrientationRight();

  API::turnRight();
  changeOrientationRight();

  pos -= 3;

  posCounter[pos % 4]--;
}

void exploreMaze() {
  bool frontWall = API::wallFront();
  bool rightWall = API::wallRight();

  mazeWalls[0][0]->S = 1;
  mazeWalls[0][0]->W = 1;

  if (frontWall)
    mazeWalls[0][0]->N = 1;

  if (rightWall)
    mazeWalls[0][0]->E = 1;

  if (frontWall) {
    pos = 1;
    orientation = 1;

    API::turnRight();
  } else {
    pos = 0;
    orientation = 0;
  }

  DFS();
}

// Get the accessible neighbors of a cell
std::vector<std::vector<int>> getNeighbors(int currentRow, int currentColumn) {
  std::vector<std::vector<int>> neighbors{};

  if (mazeWalls[currentRow][currentColumn]->N == 0) {
    std::vector<int> nC{currentRow + 1, currentColumn};
    neighbors.push_back(nC);
  }

  if (mazeWalls[currentRow][currentColumn]->E == 0) {
    std::vector<int> eC{currentRow, currentColumn + 1};
    neighbors.push_back(eC);
  }

  if (mazeWalls[currentRow][currentColumn]->S == 0) {
    std::vector<int> sC{currentRow - 1, currentColumn};
    neighbors.push_back(sC);
  }

  if (mazeWalls[currentRow][currentColumn]->W == 0) {
    std::vector<int> wC{currentRow, currentColumn - 1};
    neighbors.push_back(wC);
  }

  return neighbors;
}

// Breadth first search
void BFS(int sR, int sC) {
  std::queue<int> rowQueue;
  std::queue<int> columnQueue;

  rowQueue.push(sR);
  columnQueue.push(sC);

  // Initialize visited matrix
  std::vector<std::vector<bool>> visited;
  for (int i = 0; i < 7; i++) {
    std::vector<bool> out;
    for (int j = 0; j < 7; j++) {
      out.push_back(false);
    }
    visited.push_back(out);
  }

  // reset previous row matrix
  for (int i = 0; i < 7; i++)
    for (int j = 0; j < 7; j++)
      prevRow[i][j] = -1;

  // reset previous column matrix
  for (int i = 0; i < 7; i++)
    for (int j = 0; j < 7; j++)
      prevColumn[i][j] = -1;

  visited[sR][sC] = true;

  while (!rowQueue.empty()) {
    int nodeRow = rowQueue.front();
    int nodeColumn = columnQueue.front();
    rowQueue.pop();
    columnQueue.pop();

    std::vector<std::vector<int>> neighbors = getNeighbors(nodeRow, nodeColumn);

    for (auto N : neighbors) {
      int nextRow = N[0], nextColumn = N[1];
      if (!visited[nextRow][nextColumn]) {
        rowQueue.push(nextRow);
        columnQueue.push(nextColumn);

        visited[nextRow][nextColumn] = true;

        prevRow[nextRow][nextColumn] = nodeRow;
        prevColumn[nextRow][nextColumn] = nodeColumn;
      }
    }
  }
}

// get the shortest path from a start node to an end node
std::vector<std::vector<int>> shortestPath(int sR, int sC, int eR, int eC) {
  BFS(sR, sC);

  std::vector<std::vector<int>> path;

  int parentRow = eR;
  int parentColumn = eC;

  std::vector<int> cell{parentRow, parentColumn};
  path.push_back(cell);

  int tempParentRow;
  int tempParentColumn;

  while (prevRow[parentRow][parentColumn] != -1 &&
         prevColumn[parentRow][parentColumn] != -1) {

    tempParentRow = prevRow[parentRow][parentColumn];
    tempParentColumn = prevColumn[parentRow][parentColumn];

    std::vector<int> pCell{tempParentRow, tempParentColumn};
    path.push_back(pCell);

    parentRow = tempParentRow;
    parentColumn = tempParentColumn;
  }

  // reverse the path to get from start node to end node
  std::reverse(path.begin(), path.end());

  return path;

  // What if there is no path (CONSIDER THAT AS WELL)
}

void goToCell(std::vector<std::vector<int>> path) {
  // Go to the cell given by the shortest path
  for (auto cell = path.begin() + 1; cell < path.end(); cell++) {
    int nextRow = (*cell)[0];
    int nextColumn = (*cell)[1];

    int deltaRow = nextRow - currentRow;
    int deltaColumn = nextColumn - currentColumn;

    int requiredOrientation = orientation;

    if (deltaRow == 1 && deltaColumn == 0)
      requiredOrientation = 0;
    if (deltaRow == 0 && deltaColumn == 1)
      requiredOrientation = 1;
    if (deltaRow == -1 && deltaColumn == 0)
      requiredOrientation = 2;
    if (deltaRow == 0 && deltaColumn == -1)
      requiredOrientation = 3;

    int deltaOrientation = abs(requiredOrientation - orientation);

    if (deltaOrientation == 3) {
      if (requiredOrientation > orientation) {
        API::turnLeft();
        changeOrientationLeft();
      } else {
        API::turnRight();
        changeOrientationRight();
      }
    } else if (deltaOrientation == 1) {
      if (requiredOrientation > orientation) {
        API::turnRight();
        changeOrientationRight();
      } else {
        API::turnLeft();
        changeOrientationLeft();
      }
    } else if (deltaOrientation == 2) {
      API::turnRight();
      changeOrientationRight();

      API::turnRight();
      changeOrientationRight();
    }

    API::moveForward();

    if (orientation == 0) {
      currentRow += 1;
    } else if (orientation == 1) {
      currentColumn += 1;
    } else if (orientation == 2) {
      currentRow -= 1;
    } else if (orientation == 3) {
      currentColumn -= 1;
    }
  }
}

bool nextCellVisited() {
  bool visited = false;

  int nextRow = currentRow;
  int nextColumn = currentColumn;

  // calculate the next cell
  if (orientation == 0) {
    nextRow += 1;
  } else if (orientation == 1) {
    nextColumn += 1;
  } else if (orientation == 2) {
    nextRow -= 1;
  } else if (orientation == 3) {
    nextColumn -= 1;
  }

  API::log("Next: " + std::to_string(nextColumn) + ", " +
           std::to_string(nextRow));

  visited = mazeVisited[nextRow][nextColumn];

  return visited;
}

void DFS3Directions() {
  API::log(std::to_string(currentColumn) + ", " + std::to_string(currentRow));

  mazeVisited[currentRow][currentColumn] = 1;

  bool wallFront = API::wallFront();
  bool wallRight = API::wallRight();
  bool wallLeft = API::wallLeft();

  if (orientation == 0) {
    mazeWalls[currentRow][currentColumn]->N = int(wallFront);
    mazeWalls[currentRow][currentColumn]->E = int(wallRight);
    mazeWalls[currentRow][currentColumn]->W = int(wallLeft);
  } else if (orientation == 1) {
    mazeWalls[currentRow][currentColumn]->N = int(wallLeft);
    mazeWalls[currentRow][currentColumn]->E = int(wallFront);
    mazeWalls[currentRow][currentColumn]->S = int(wallRight);
  } else if (orientation == 2) {
    mazeWalls[currentRow][currentColumn]->E = int(wallLeft);
    mazeWalls[currentRow][currentColumn]->S = int(wallFront);
    mazeWalls[currentRow][currentColumn]->W = int(wallRight);
  } else if (orientation == 3) {
    mazeWalls[currentRow][currentColumn]->S = int(wallLeft);
    mazeWalls[currentRow][currentColumn]->W = int(wallFront);
    mazeWalls[currentRow][currentColumn]->N = int(wallRight);
  }

  API::log(std::to_string(mazeWalls[currentRow][currentColumn]->N) + ", " +
           std::to_string(mazeWalls[currentRow][currentColumn]->E) + ", " +
           std::to_string(mazeWalls[currentRow][currentColumn]->S) + ", " +
           std::to_string(mazeWalls[currentRow][currentColumn]->W) + ", ");

  if (!wallFront) {
    if (!nextCellVisited()) {
      API::moveForward();

      // change the current cell
      if (orientation == 0) {
        currentRow += 1;
      } else if (orientation == 1) {
        currentColumn += 1;
      } else if (orientation == 2) {
        currentRow -= 1;
      } else if (orientation == 3) {
        currentColumn -= 1;
      }

      DFS3Directions();
    }
  }

  if (!wallRight) {
    changeOrientationRight();

    if (!nextCellVisited()) {
      API::turnRight();
      // changeOrientationRight();

      API::moveForward();

      // change the current cell
      if (orientation == 0) {
        currentRow += 1;
      } else if (orientation == 1) {
        currentColumn += 1;
      } else if (orientation == 2) {
        currentRow -= 1;
      } else if (orientation == 3) {
        currentColumn -= 1;
      }

      DFS3Directions();

      API::turnLeft();
      // changeOrientationLeft();
    }

    changeOrientationLeft();
  }

  if (!wallLeft) {

    changeOrientationLeft();

    if (!nextCellVisited()) {
      API::turnLeft();
      // changeOrientationLeft();

      API::moveForward();

      // change the current cell
      if (orientation == 0) {
        currentRow += 1;
      } else if (orientation == 1) {
        currentColumn += 1;
      } else if (orientation == 2) {
        currentRow -= 1;
      } else if (orientation == 3) {
        currentColumn -= 1;
      }

      DFS3Directions();

      API::turnRight();
      // changeOrientationRight();
    }

    changeOrientationRight();
  }

  if (currentRow != 0 || currentColumn != 0) {
    // effectively go backwards
    API::turnLeft();
    changeOrientationLeft();

    API::turnLeft();
    changeOrientationLeft();

    API::moveForward();

    // change the current cell
    if (orientation == 0) {
      currentRow += 1;
    } else if (orientation == 1) {
      currentColumn += 1;
    } else if (orientation == 2) {
      currentRow -= 1;
    } else if (orientation == 3) {
      currentColumn -= 1;
    }

    API::turnRight();
    changeOrientationRight();

    API::turnRight();
    changeOrientationRight();
  }
}

void exploreMazeNew() {
  bool frontWall = API::wallFront();
  bool rightWall = API::wallRight();

  mazeWalls[0][0]->S = 1;
  mazeWalls[0][0]->W = 1;

  if (frontWall)
    mazeWalls[0][0]->N = 1;

  if (rightWall)
    mazeWalls[0][0]->E = 1;

  if (frontWall) {
    pos = 1;
    orientation = 1;

    API::turnRight();
  } else {
    pos = 0;
    orientation = 0;
  }

  DFS3Directions();
}