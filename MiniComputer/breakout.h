/*

  breakout.h
  The Point and Rect classes, as well as other game data 

*/

#include <math.h>
#include <stdint.h>

uint8_t difficulty = 1; // Difficulty. Controls the speed of the ball. Range: 1-5

class Point {
public:
  int x;
  int y;
  bool simulated = true;
  Point(int x_, int y_) {
    x = x_;
    y = y_;
  }
  Point() {
    x = 0;
    y = 0;
  }
  static bool Equals(Point a, Point b) {
    if (a.x == b.x && a.y == b.y) {
      return true;
    } else {
      return false;
    }
  }
  float distanceTo(Point b){
    int distX = b.x - x;
    int distY = b.y - y;
    distX *= distX;
    distY *= distY;
    return sqrtf(distX + distY);
  }
};

class Rect {
public:
  int x;
  int y;
  int w;
  int h;
  bool simulated = true;
  Rect(int x_, int y_, int w_, int h_) {
    x = x_;
    y = y_;
    w = w_;
    h = h_;
  }
  Rect(Point origin, int w_, int h_) {
    x = origin.x;
    y = origin.y;
    w = w_;
    h = h_;
  }
  Rect() { 
    x = 0;
    y = 0;
    w = 0;
    h = 0;
  }
  bool pointInRect(Point otherPoint, int rectInflation = 0) {
    if (
      (otherPoint.x >= x - rectInflation && 
      otherPoint.x <= x + w + rectInflation) && 
      (otherPoint.y >= y - rectInflation && 
      otherPoint.y <= y + h + rectInflation)) {
      return true;
    } else {
      return false;
    }
  }
  bool touching(Rect otherRect, int rectInflation = 0) {
    if (
      pointInRect(Point(otherRect.x, otherRect.y), rectInflation) ||
      pointInRect(Point(otherRect.x + otherRect.w, otherRect.y), rectInflation) ||
      pointInRect(Point(otherRect.x, otherRect.y + otherRect.h), rectInflation) || 
      pointInRect(Point(otherRect.x + otherRect.w, otherRect.y + otherRect.h), rectInflation)) {
      return true;
    } else {
      return false;
    }
  }
};