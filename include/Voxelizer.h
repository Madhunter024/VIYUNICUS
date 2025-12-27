#ifndef VOXELIZER_H
#define VOXELIZER_H

#include "Grid.h"
#include "PointCloud.h"

class Voxelizer {
public:
    Voxelizer(Grid& grid, const PointCloud& pointCloud);
    ~Voxelizer();

    void voxelize();

private:
    Grid& grid;
    const PointCloud& pointCloud;
};

#endif // VOXELIZER_H
