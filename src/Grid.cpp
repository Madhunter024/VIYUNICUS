#include "Grid.h"

Grid::Grid(int width, int height, int depth)
    : width(width), height(height), depth(depth) {
    size = width * height * depth;

    f0.resize(size); f1.resize(size); f2.resize(size); f3.resize(size); f4.resize(size);
    f5.resize(size); f6.resize(size); f7.resize(size); f8.resize(size); f9.resize(size);
    f10.resize(size); f11.resize(size); f12.resize(size); f13.resize(size); f14.resize(size);
    f15.resize(size); f16.resize(size); f17.resize(size); f18.resize(size);

    f0_tmp.resize(size); f1_tmp.resize(size); f2_tmp.resize(size); f3_tmp.resize(size); f4_tmp.resize(size);
    f5_tmp.resize(size); f6_tmp.resize(size); f7_tmp.resize(size); f8_tmp.resize(size); f9_tmp.resize(size);
    f10_tmp.resize(size); f11_tmp.resize(size); f12_tmp.resize(size); f13_tmp.resize(size); f14_tmp.resize(size);
    f15_tmp.resize(size); f16_tmp.resize(size); f17_tmp.resize(size); f18_tmp.resize(size);

    rho.resize(size);
    ux.resize(size);
    uy.resize(size);
    uz.resize(size);
    is_solid.resize(size, false);
}

Grid::~Grid() {
}

int Grid::getWidth() const {
    return width;
}

int Grid::getHeight() const {
    return height;
}

int Grid::getDepth() const {
    return depth;
}

int Grid::getIndex(int x, int y, int z) const {
    return z * width * height + y * width + x;
}
