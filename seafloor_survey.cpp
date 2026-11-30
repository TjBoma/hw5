/*
 * STUDENT CODE - OPTIONAL - EDIT, REPLACE, OR DELETE
 */

#include "seafloor_survey.h"
#include "algorithm"

void SeafloorSurvey::recordDebris(Location location)
{
  
  debris[location.robot].push_back(location.segment);
}
int SeafloorSurvey::count(int robot, int low, int high) const{

  std::unordered_map<int, std::vector<int>>::const_iterator it = debris.find(robot);
  if (it == debris.end())
  {
    return 0;
  }
  const std::vector<int> &v = it->second;

  std::vector<int>::const_iterator first = std::lower_bound(v.begin(), v.end(), low);
  std::vector<int>::const_iterator last = std::upper_bound(v.begin(), v.end(), high);
  return static_cast<int>(last - first);
}


int SeafloorSurvey::getSignalStrength(Location location) const
{
  /* TOY APPROACH */
  int end1 = location.segment - SIGNAL_RANGE;
  int end2 = location.segment + SIGNAL_RANGE;
  int strength = count(location.robot, end1,end2);
  if (n > 1) strength += count((location.robot + 1) % n, end1, end2);
  if (n > 2) strength += count((location.robot + n - 1) % n, end1, end2);
  return strength;
}