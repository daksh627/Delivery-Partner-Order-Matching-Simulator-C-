#pragma once
#include <cmath>

struct Point { double x, y; };

inline double dist(const Point& a, const Point& b) {
    return std::sqrt((a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y));
}

struct Restaurant {
    int id;
    Point loc;
    double radius;   // partners within this radius are eligible to pick up from here
};

struct Partner {
    int id;
    Point loc;       // partners have no radius of their own
};

struct Order {
    int id;
    int restaurantId;
    Point houseLoc;  // where the order needs to be delivered
};
