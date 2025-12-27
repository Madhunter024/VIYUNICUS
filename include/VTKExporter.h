#ifndef VTKEXPORTER_H
#define VTKEXPORTER_H

#include "Grid.h"
#include <string>

class VTKExporter {
public:
    VTKExporter(const Grid& grid);
    ~VTKExporter();

    void writeToFile(const std::string& filename);

private:
    const Grid& grid;
};

#endif // VTKEXPORTER_H
