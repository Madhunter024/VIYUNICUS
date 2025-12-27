# VIYUNICUS

VIYUNICUS is a C++ fluid simulation tool designed to simulate airflow through real-world 3D environments. It uses the **Lattice Boltzmann Method (LBM)** to solve fluid dynamics and allows you to import 3D scans of rooms or objects to see how air moves around them.

### **Key Features**
*   **Real-World Input:** Import `.xyz` point cloud files from LiDAR scans (e.g., iPhone/iPad).
*   **Fluid Solver:** Custom C++ implementation of the Lattice Boltzmann Method (LBM).
*   **Voxelization:** Automatically converts point clouds into voxel grids for simulation.
*   **Visualization:** Exports results to `.vtk` format for analysis in ParaView.

---

### **Prerequisites**
To build and run VIYUNICUS, you will need:
*   A C++ compiler (supporting C++17)
*   [CMake](https://cmake.org/) (version 3.10 or higher)
*   [ParaView](https://www.paraview.org/download/) (for visualizing results)

---

### **Build Instructions**

1.  **Clone the repository:**
    ```bash
    git clone https://github.com/Madhunter024/VIYUNICUS.git
    cd VIYUNICUS
    ```

2.  **Create a build directory:**
    ```bash
    mkdir build
    cd build
    ```

3.  **Compile the project:**
    ```bash
    cmake ..
    make
    ```

---

### **Quick Start / Demo**

To verify that everything is working, you can run the included example:

```bash
# From the build directory
./viyunicus ../examples/config_wall.txt
```

This will run a simulation on a simple wall obstacle (`examples/simple_wall.xyz`) and generate `examples/simulation_output.vtk`. Open this file in ParaView to see the flow around the wall.

---

### **Step-by-Step Workflow**

Here is how to go from scanning a room to visualizing airflow.

#### **Step 1: Scan the Environment**
1.  Use a LiDAR scanning app (like **Scaniverse** or **Polycam**) on your mobile device.
2.  Scan the room or object you want to simulate.
3.  Export the scan as an **XYZ Point Cloud (.xyz)**.
4.  Place the `.xyz` file in the project's root directory (e.g., `VIYUNICUS/my_room.xyz`).

#### **Step 2: Configure the Simulation**
Edit the `config.txt` file in the root directory:

```ini
# Simulation Parameters
grid_width = 40     # Grid size in meters (X)
grid_height = 30    # Grid size in meters (Y)
grid_depth = 40     # Grid size in meters (Z)

# Fluid Properties
tau = 0.8           # Relaxation time (relates to viscosity)

# Initial Wind Conditions
initial_rho = 1.0   # Air density
initial_ux = 0.02   # Wind speed in X direction
initial_uy = 0.0    # Wind speed in Y direction
initial_uz = 0.0    # Wind speed in Z direction

# Simulation Steps
num_timesteps = 2000

# File Paths
point_cloud_file = my_room.xyz
output_vtk_file = simulation_output.vtk
```

#### **Step 3: Run the Simulation**
From the `build` directory, run the executable and pass the configuration file:

```bash
./viyunicus ../config.txt
```

The simulation will run and generate a `.vtk` file (e.g., `simulation_output.vtk`) in the root directory.

#### **Step 4: Visualize Results**
1.  Open **ParaView**.
2.  Load the generated `.vtk` file.
3.  Click **Apply**.
4.  To visualize airflow:
    *   Select **Stream Tracer** from the filters.
    *   Set the **Seed Type** to "Point Source".
    *   Position the seed source near the "inlet" of your wind (e.g., the window or fan location).
    *   Click **Apply** to see the streamlines.

---
**License**
This project is open-source. Feel free to contribute or modify.