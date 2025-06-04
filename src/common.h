#ifndef COMMON_H
#define COMMON_H

using Coordinate = int;

struct Terminal
{
  Coordinate x;
  Coordinate y;
};

using Point = Terminal;
using Edge = std::pair<Point, Point>;


#endif /*COMMON_H */
