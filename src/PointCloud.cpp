#include "PointCloud.h"
#include <fstream>
#include <iostream>

PointCloud::PointCloud() {
}

PointCloud::~PointCloud() {
}

void PointCloud::addPoint(const Point& point) {
    points.push_back(point);
}

const std::vector<Point>& PointCloud::getPoints() const {
    return points;
}

bool PointCloud::loadFromFile(const std::string& filename) {
    if (filename.substr(filename.find_last_of(".") + 1) != "xyz") {
        std::cerr << "Warning: PointCloud::loadFromFile only supports .xyz files. Could not load " << filename << std::endl;
        return false;
    }

    std::ifstream infile(filename);
    if (!infile.is_open()) {
        std::cerr << "Error: Could not open point cloud file " << filename << std::endl;
        return false;
    }

    points.clear();
    double x, y, z;
    while (infile >> x >> y >> z) {
        points.push_back({x, y, z});
    }
    return true;
}
