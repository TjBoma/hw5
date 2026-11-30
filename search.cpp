/*
 * STUDENT CODE - EDIT THIS FILE
 */

#include "search.h"

#include <algorithm>

Search::Search(Mothership &mothership)
  : mothership(mothership),
      n(mothership.getRobotCount()),
      survey(n),
      limit(n, TETHER_LENGTH)
{
  for (const Location &abyss : mothership.getAbysses())
  {
    limit[abyss.robot] = std::min(limit[abyss.robot], abyss.segment - 1);
  }
}

bool Search::drive(int robot, int maxSegments)
{
  int room = limit[robot] - pos(robot);
  if (room <= 0)
  {
    return false;
  }
  if (mothership.getActiveRobot() != robot)
  {
    mothership.switchToRobot(robot);
  }

  int before = pos(robot);
  DriveResult result = mothership.driveActiveRobot(
      std::min({maxSegments, room, MAX_SEGMENTS_PER_DRIVE}));

  if (result.reason == DriveStopReason::ShipwreckFound)
  {
    found = true;
    foundAt = Location{robot, pos(robot)};
    return false;
  }
  bool moved = pos(robot) > before;
  if (moved && result.reason == DriveStopReason::DebrisFound)
  {
    survey.recordDebris(Location{robot, pos(robot)});
  }
  return moved;
}

bool Search::probe(int robot)
{
  int start = pos(robot);
  while (pos(robot) - start < PROBE_DEPTH)
  {
    if (!drive(robot, PROBE_DEPTH - (pos(robot) - start)))
    {
      return false;
    }
    if (survey.getSignalStrength(Location{robot, pos(robot)}) >= STRONG_SIGNAL)
    {
      return true;
    }
  }
  return false;
}
void Search::follow(int robot, int target)
{
  while (pos(robot) < target - SIGNAL_RANGE)
  {
    if (!drive(robot, target - SIGNAL_RANGE - pos(robot)))
    {
      return;
    }
  }
  while (survey.getSignalStrength(Location{robot, pos(robot)}) > 0)
  {
    if (!drive(robot, MAX_SEGMENTS_PER_DRIVE))
    {
      return;
    }
  }
}

// Explore every 5th robot in rounds of PROBE_DEPTH.
//Follow stronger signals and check neighbors
SearchResult Search::findShipwreck()
{
  const int offsets[5] = {0, 2, 4, 1, 3};
  bool anyActive = true;

  while (anyActive)
  {
    anyActive = false;
    for (int offset : offsets)
    {
      for (int robot = offset; robot < n; robot += STRIDE)
      {
        if (pos(robot) >= limit[robot])
        {
          continue;
        }
        anyActive = true;

        if (probe(robot))
        {
          int hotspot = pos(robot);
          follow(robot, hotspot);
          for (int neighbor : {(robot + n - 1) % n, (robot + 1) % n})
          {
            if (!found && neighbor != robot && pos(neighbor) <= hotspot &&
                hotspot - pos(neighbor) <= MAX_TRAVEL)
            {
              follow(neighbor, hotspot);
            }
          }
        }
        if (found)
        {
          return SearchResult{true, foundAt};
        }
      }
    }
  }
  return SearchResult{false, Location{}};
}


