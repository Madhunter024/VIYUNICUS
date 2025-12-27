#include <iostream>
#include "Config.h"
#include "Grid.h"
#include "LBM.h"
#include "PointCloud.h"
#include "Voxelizer.h"
#include "VTKExporter.h"

int main(int argc, char* argv[]) {
    // Load configuration
    std::string config_filename = "config.txt";
    if (argc > 1) {
        config_filename = argv[1];
    }
    Config config(config_filename);

    // Get grid dimensions
    int width = config.getInt("grid_width", 10);
    int height = config.getInt("grid_height", 10);
    int depth = config.getInt("grid_depth", 10);

    // Get LBM parameters
    double tau = config.getDouble("tau", 0.6);
    double initial_rho = config.getDouble("initial_rho", 1.0);
    double initial_ux = config.getDouble("initial_ux", 0.01);
    double initial_uy = config.getDouble("initial_uy", 0.0);
    double initial_uz = config.getDouble("initial_uz", 0.0);
    int num_timesteps = config.getInt("num_timesteps", 100);

    // Get I/O filenames
    std::string point_cloud_file = config.getString("point_cloud_file", "");
    std::string output_vtk_file = config.getString("output_vtk_file", "simulation_output.vtk");

    std::string config_dir = config.getConfigDir();
    if (!point_cloud_file.empty()) {
        point_cloud_file = config_dir + point_cloud_file;
    }
    output_vtk_file = config_dir + output_vtk_file;

    // Setup simulation
    Grid grid(width, height, depth);
    LBM lbm(grid, tau);

    // Create a point cloud
    if (!point_cloud_file.empty()) {
        PointCloud pc;
        if (pc.loadFromFile(point_cloud_file)) {
            // Voxelize the point cloud
            Voxelizer voxelizer(grid, pc);
            voxelizer.voxelize();
        }
    }

    std::cout << "Initializing LBM simulation..." << std::endl;
    lbm.initialize(initial_rho, initial_ux, initial_uy, initial_uz);

    std::cout << "Running LBM simulation for " << num_timesteps << " timesteps..." << std::endl;
    for (int t = 0; t < num_timesteps; ++t) {
        lbm.collide();
        lbm.stream();
    }
    std::cout << "LBM simulation finished." << std::endl;

    // Export the results to a VTK file
    VTKExporter exporter(grid);
    exporter.writeToFile(output_vtk_file);
    std::cout << "Simulation results saved to " << output_vtk_file << std::endl;

    return 0;
}


