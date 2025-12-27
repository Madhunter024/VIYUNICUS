#include "Voxelizer.h"

Voxelizer::Voxelizer(Grid& grid, const PointCloud& pointCloud)
    : grid(grid), pointCloud(pointCloud) {
}

Voxelizer::~Voxelizer() {
}

void Voxelizer::voxelize() {
    const std::vector<Point>& points = pointCloud.getPoints();
    for (const auto& point : points) {
        // Simple mapping from point coordinates to grid indices.
        // This assumes the point cloud is already in the grid's coordinate system.
        int x = static_cast<int>(point.x);
        int y = static_cast<int>(point.y);
        int z = static_cast<int>(point.z);

        if (x >= 0 && x < grid.getWidth() &&
            y >= 0 && y < grid.getHeight() &&
            z >= 0 && z < grid.getDepth()) {
            int index = grid.getIndex(x, y, z);
            grid.is_solid[index] = true;
        }
    }
}
