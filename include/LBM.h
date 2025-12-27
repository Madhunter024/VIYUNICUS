#ifndef LBM_H
#define LBM_H

#include "Grid.h"

class LBM {
public:
    LBM(Grid& grid, double tau);
    ~LBM();

    void initialize(double initial_rho, double initial_ux, double initial_uy, double initial_uz);
    void collide();
    void stream();

private:
    Grid& grid;
    double tau;

    static const int D = 3;
    static const int Q = 19;

    static const double w[Q];
    static const int cx[Q];
    static const int cy[Q];
    static const int cz[Q];
    static const int opposite[Q];
};

#endif // LBM_H
