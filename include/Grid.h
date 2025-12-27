#ifndef GRID_H
#define GRID_H

#include <vector>

class LBM; // Forward declaration
class Voxelizer; // Forward declaration
class VTKExporter; // Forward declaration

class Grid {
public:
    friend class LBM; // LBM is a friend
    friend class Voxelizer; // Voxelizer is a friend
    friend class VTKExporter; // VTKExporter is a friend

    Grid(int width, int height, int depth);
    ~Grid();

    int getWidth() const;
    int getHeight() const;
    int getDepth() const;

    int getIndex(int x, int y, int z) const;

private:
    int width;
    int height;
    int depth;
    int size;

    // D3Q19 model distribution functions
    std::vector<double> f0, f1, f2, f3, f4, f5, f6, f7, f8, f9, f10, f11, f12, f13, f14, f15, f16, f17, f18;
    std::vector<double> f0_tmp, f1_tmp, f2_tmp, f3_tmp, f4_tmp, f5_tmp, f6_tmp, f7_tmp, f8_tmp, f9_tmp, f10_tmp, f11_tmp, f12_tmp, f13_tmp, f14_tmp, f15_tmp, f16_tmp, f17_tmp, f18_tmp;


    // Macroscopic variables
    std::vector<double> rho; // Density
    std::vector<double> ux, uy, uz; // Velocity
    std::vector<bool> is_solid; // Solid/fluid flag
};

#endif // GRID_H
