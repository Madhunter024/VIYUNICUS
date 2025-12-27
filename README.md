# VIYUNICUS

VIYUNICUS is a C++ fluid simulation tool designed to simulate airflow through real-world 3D environments. It uses the **Lattice Boltzmann Method (LBM)** to solve fluid dynamics and allows you to import 3D scans of rooms or objects to see how air moves around them.

### **Key Components**
*   **Input:** Takes `.xyz` point cloud files (e.g., from LiDAR scans using apps like Scaniverse or Polycam).
*   **Core:** A custom C++ LBM solver (`LBM.cpp`, `Grid.cpp`).
*   **Voxelizer:** Converts your 3D point cloud into a voxel grid that the fluid simulation can interact with (`Voxelizer.cpp`).
*   **Output:** Exports results to `.vtk` format (`VTKExporter.cpp`) for visualization in scientific tools like **ParaView**.
*   **Configuration:** Controlled via `config.txt` (grid size, wind speed, timesteps, etc.).

---

### **Software You Will Need**

1.  **3D Scanning (Free):**
    *   **For iPhone/iPad with LiDAR:** [Scaniverse](https://scaniverse.com/) or [Polycam](https://polycam.ai/). These apps can export point clouds in the `.xyz` format.
2.  **Point Cloud Editing (Free & Optional, but Recommended):**
    *   [**CloudCompare**](https://www.cloudcompare.org/): An excellent open-source tool for viewing, cleaning, and editing point cloud data. This is useful for removing scanning errors or for making architectural changes (like adding a window).
3.  **Visualization (Free):**
    *   [**ParaView**](https://www.paraview.org/download/): A powerful, open-source application for visualizing scientific data, including the `.vtk` files our simulation produces.
4.  **Text Editor:**
    *   Any standard text editor (like VS Code, Notepad++, Sublime Text, etc.) to edit the `config.txt` file.

---

### **A Realistic Step-by-Step Workflow**

Let's imagine you want to analyze the airflow in a small, poorly ventilated room to see where airborne particles might linger.

#### **Step 1: Scan the Environment**

1.  **Action:** Take your LiDAR-equipped iPhone or iPad into the room.
2.  **Tool:** Open the **Scaniverse** or **Polycam** app.
3.  **Process:** Slowly and steadily walk around the room, making sure to capture all the walls, the ceiling, the floor, and any large furniture.
4.  **Export:** When you are done, use the app's export function.
    *   **Format:** Choose **XYZ (.xyz)**.
    *   **Save:** Save the file (e.g., `my_room.xyz`) and transfer it to your computer, placing it inside the `/home/mad-hunter/Documents/Programs/Icurus/Prototype 0.1/open-lbm/` directory.

#### **Step 2: Configure the Simulation**

1.  **Action:** Open the `config.txt` file located in the `open-lbm` directory with your text editor.
2.  **Process:** You will now edit the parameters to match your scenario.

    ```ini
    # Simulation Parameters

    # Set grid dimensions slightly larger than your room's dimensions in meters.
    # You may need to open the .xyz file in CloudCompare to see its extents.
    grid_width = 40
    grid_height = 30
    grid_depth = 40

    # LBM parameters (tau relates to fluid viscosity)
    tau = 0.8

    # Set the initial wind conditions. This simulates a very gentle breeze
    # coming from the positive X-direction.
    initial_rho = 1.0
    initial_ux = 0.02
    initial_uy = 0.0
    initial_uz = 0.0

    # Increase timesteps for a more developed, stable flow.
    num_timesteps = 2000

    # I/O files
    point_cloud_file = my_room.xyz
    output_vtk_file = room_simulation.vtk
    ```

#### **Step 3: Run the Simulation**

1.  **Action:** Open your terminal.
2.  **Process:** Navigate to the `build` directory and run the simulation, pointing it to your config file.

    ```bash
    # Navigate to the build directory
    cd /home/mad-hunter/Documents/Programs/Icurus/Prototype 0.1/open-lbm/build

    # Run the executable, passing the path to the config file
    ./viyunicus ../config.txt
    ```
3.  **Wait:** The simulation will now run. With `2000` timesteps, it might take a few minutes. Once it's finished, a new `room_simulation.vtk` file will be created in your `open-lbm` directory.

#### **Step 4: Visualize the Results**

1.  **Action:** Open the **ParaView** application.
2.  **Process:**
    1.  Go to `File -> Open...` and navigate to your `open-lbm` directory to open `room_simulation.vtk`.
    2.  Click the **Apply** button in the *Properties* panel on the left. You should see a block representing your simulation grid.
    3.  In the toolbar at the top, you can switch between viewing `density`, `is_solid`, and the `velocity` magnitude.
    4.  **To see airflow:**
        *   With your dataset selected in the *Pipeline Browser*, go to the top menu and click `Filters -> Alphabetical -> Stream Tracer`.
        *   A new "StreamTracer" item will appear. In its *Properties* panel, find the **Seed Type** section. It defaults to a "Point Source". Drag the point source in the 3D view to the area where you want the "wind" to start.
        *   Click **Apply**.
        *   You will now see streamlines flowing through your room, bending around the geometry you scanned. Areas with few or no streamlines are zones of stagnant air.