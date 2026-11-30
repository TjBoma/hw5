/*
 * STUDENT CODE - EDIT THIS FILE
 * Keep the class name and required interface.
 * Otherwise, add or change any data members or
 * member functions.
 */

#pragma once

#include "mothership.h"
#include "seafloor_survey.h"
#include <vector>

// #include "examples/robot_selector.h" // EXAMPLE

class Search
{
public:
  explicit Search(Mothership &mothership); // REQUIRED

  SearchResult findShipwreck(); // REQUIRED

private:
  // heuristic constants
  static constexpr int STRIDE = 5;          // probe every 5th robot
  static constexpr int PROBE_DEPTH = 1000;  // segments per probe
  static constexpr int STRONG_SIGNAL = 3;   // signal needed to follow
  static constexpr int MAX_TRAVEL = 5000;   // max catch-up drive for a neighbor

  Mothership &mothership; // REQUIRED
  int n;
  SeafloorSurvey survey;
  std::vector<int> limit;

  bool found = false;
  Location foundAt{};

  int pos(int robot) const { return mothership.getRobotPosition(robot); }
  bool drive(int robot, int maxSegments);
  bool probe(int robot);
  void follow(int robot, int target);
};


