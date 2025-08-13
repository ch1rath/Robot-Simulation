#pragma once

#include <iostream>
#include <string>

class API {

public:
  static int mazeWidth();
  static int mazeHeight();

  static bool wallFront();
  static bool wallRight();
  static bool wallLeft();

  static void moveForward(int distance = 1);
  static void turnRight();
  static void turnLeft();

  static void setWall(int x, int y, char direction);
  static void clearWall(int x, int y, char direction);

  static void setColor(int x, int y, char color);
  static void clearColor(int x, int y);
  static void clearAllColor();

  static void setText(int x, int y, const std::string &text);
  static void clearText(int x, int y);
  static void clearAllText();

  static bool wasReset();
  static void ackReset();

  static void log(const std::string &text) { std::cerr << text << std::endl; }

  static void coordinate(int x, int y) {
    std::string xs = std::to_string(x);
    std::string ys = std::to_string(y);
    std::string fullS = "Current Position: ( " + xs + ", " + ys + " )";

    API::log(fullS);
  }
};
