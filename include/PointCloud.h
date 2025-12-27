#ifndef POINTCLOUD_H
#define POINTCLOUD_H

#include <vector>
#include <string>

struct Point {
    double x, y, z;
};

class PointCloud {
public:
    PointCloud();
    ~PointCloud();

    void addPoint(const Point& point);
    const std::vector<Point>& getPoints() const;

    bool loadFromFile(const std::string& filename);

private:
    std::vector<Point> points;
};

#endif // POINTCLOUD_H
