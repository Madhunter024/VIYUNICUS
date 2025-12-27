#include "VTKExporter.h"
#include <fstream>
#include <iostream>

VTKExporter::VTKExporter(const Grid& grid) : grid(grid) {
}

VTKExporter::~VTKExporter() {
}

void VTKExporter::writeToFile(const std::string& filename) {
    std::ofstream vtkFile(filename);
    if (!vtkFile.is_open()) {
        std::cerr << "Error: Could not open file " << filename << " for writing." << std::endl;
        return;
    }

    // VTK Header
    vtkFile << "# vtk DataFile Version 3.0\n";
    vtkFile << "Open-LBM Simulation Data\n";
    vtkFile << "ASCII\n";
    vtkFile << "DATASET STRUCTURED_POINTS\n";
    vtkFile << "DIMENSIONS " << grid.getWidth() << " " << grid.getHeight() << " " << grid.getDepth() << "\n";
    vtkFile << "ORIGIN 0 0 0\n";
    vtkFile << "SPACING 1 1 1\n";
    vtkFile << "POINT_DATA " << grid.getWidth() * grid.getHeight() * grid.getDepth() << "\n";

    // Write density data
    vtkFile << "SCALARS density double 1\n";
    vtkFile << "LOOKUP_TABLE default\n";
    for (int z = 0; z < grid.getDepth(); ++z) {
        for (int y = 0; y < grid.getHeight(); ++y) {
            for (int x = 0; x < grid.getWidth(); ++x) {
                int index = grid.getIndex(x, y, z);
                vtkFile << grid.rho[index] << "\n";
            }
        }
    }

    // Write velocity data
    vtkFile << "VECTORS velocity double\n";
    for (int z = 0; z < grid.getDepth(); ++z) {
        for (int y = 0; y < grid.getHeight(); ++y) {
            for (int x = 0; x < grid.getWidth(); ++x) {
                int index = grid.getIndex(x, y, z);
                vtkFile << grid.ux[index] << " " << grid.uy[index] << " " << grid.uz[index] << "\n";
            }
        }
    }
    
    // Write solid/fluid data
    vtkFile << "SCALARS is_solid int 1\n";
    vtkFile << "LOOKUP_TABLE default\n";
    for (int z = 0; z < grid.getDepth(); ++z) {
        for (int y = 0; y < grid.getHeight(); ++y) {
            for (int x = 0; x < grid.getWidth(); ++x) {
                int index = grid.getIndex(x, y, z);
                vtkFile << grid.is_solid[index] << "\n";
            }
        }
    }

    vtkFile.close();
}
