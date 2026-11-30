/*
 * STUDENT CODE - OPTIONAL - EDIT, REPLACE, OR DELETE
 */

#pragma once

#include <vector>
#include <unordered_map>

#include "mothership.h"

class SeafloorSurvey
{
public:
  void recordDebris(Location location);
  int getSignalStrength(Location location) const;
  explicit SeafloorSurvey(int robotCount) : n(robotCount) {}



private:
  std::vector<Location> debrisLocations; 
  int n;
  std::unordered_map<int, std::vector<int>> debris;
  int count(int robot, int low, int high) const;

};
