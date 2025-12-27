#include "LBM.h"
#include <iostream>
#include <cmath>

const double LBM::w[Q] = {
    1.0/3.0, 1.0/18.0, 1.0/18.0, 1.0/18.0, 1.0/18.0, 1.0/18.0, 1.0/18.0,
    1.0/36.0, 1.0/36.0, 1.0/36.0, 1.0/36.0, 1.0/36.0, 1.0/36.0, 1.0/36.0,
    1.0/36.0, 1.0/36.0, 1.0/36.0, 1.0/36.0, 1.0/36.0
};

const int LBM::cx[Q] = {0, 1, -1, 0, 0, 0, 0, 1, -1, 1, -1, 1, -1, 1, -1, 0, 0, 0, 0};
const int LBM::cy[Q] = {0, 0, 0, 1, -1, 0, 0, 1, 1, -1, -1, 0, 0, 0, 0, 1, -1, 1, -1};
const int LBM::cz[Q] = {0, 0, 0, 0, 0, 1, -1, 0, 0, 0, 0, 1, 1, -1, -1, 1, 1, -1, -1};
const int LBM::opposite[Q] = {0, 2, 1, 4, 3, 6, 5, 8, 7, 10, 9, 12, 11, 14, 13, 16, 15, 18, 17};



LBM::LBM(Grid& grid, double tau) : grid(grid), tau(tau) {
}

LBM::~LBM() {
}

void LBM::initialize(double initial_rho, double initial_ux, double initial_uy, double initial_uz) {
    for (int z = 0; z < grid.getDepth(); ++z) {
        for (int y = 0; y < grid.getHeight(); ++y) {
            for (int x = 0; x < grid.getWidth(); ++x) {
                int index = grid.getIndex(x, y, z);

                grid.rho[index] = initial_rho;
                grid.ux[index] = initial_ux;
                grid.uy[index] = initial_uy;
                grid.uz[index] = initial_uz;

                double u_sq = initial_ux * initial_ux + initial_uy * initial_uy + initial_uz * initial_uz;
                for (int i = 0; i < Q; ++i) {
                    double cu = cx[i] * initial_ux + cy[i] * initial_uy + cz[i] * initial_uz;
                    double feq = w[i] * initial_rho * (1.0 + 3.0 * cu + 4.5 * cu * cu - 1.5 * u_sq);

                    double* f = nullptr;
                    double* f_tmp_ptr = nullptr;
                    switch(i) {
                        case 0: f = &grid.f0[index]; f_tmp_ptr = &grid.f0_tmp[index]; break;
                        case 1: f = &grid.f1[index]; f_tmp_ptr = &grid.f1_tmp[index]; break;
                        case 2: f = &grid.f2[index]; f_tmp_ptr = &grid.f2_tmp[index]; break;
                        case 3: f = &grid.f3[index]; f_tmp_ptr = &grid.f3_tmp[index]; break;
                        case 4: f = &grid.f4[index]; f_tmp_ptr = &grid.f4_tmp[index]; break;
                        case 5: f = &grid.f5[index]; f_tmp_ptr = &grid.f5_tmp[index]; break;
                        case 6: f = &grid.f6[index]; f_tmp_ptr = &grid.f6_tmp[index]; break;
                        case 7: f = &grid.f7[index]; f_tmp_ptr = &grid.f7_tmp[index]; break;
                        case 8: f = &grid.f8[index]; f_tmp_ptr = &grid.f8_tmp[index]; break;
                        case 9: f = &grid.f9[index]; f_tmp_ptr = &grid.f9_tmp[index]; break;
                        case 10: f = &grid.f10[index]; f_tmp_ptr = &grid.f10_tmp[index]; break;
                        case 11: f = &grid.f11[index]; f_tmp_ptr = &grid.f11_tmp[index]; break;
                        case 12: f = &grid.f12[index]; f_tmp_ptr = &grid.f12_tmp[index]; break;
                        case 13: f = &grid.f13[index]; f_tmp_ptr = &grid.f13_tmp[index]; break;
                        case 14: f = &grid.f14[index]; f_tmp_ptr = &grid.f14_tmp[index]; break;
                        case 15: f = &grid.f15[index]; f_tmp_ptr = &grid.f15_tmp[index]; break;
                        case 16: f = &grid.f16[index]; f_tmp_ptr = &grid.f16_tmp[index]; break;
                        case 17: f = &grid.f17[index]; f_tmp_ptr = &grid.f17_tmp[index]; break;
                        case 18: f = &grid.f18[index]; f_tmp_ptr = &grid.f18_tmp[index]; break;
                    }
                    *f = feq;
                    *f_tmp_ptr = feq;
                }
            }
        }
    }
}

void LBM::collide() {
    for (int z = 0; z < grid.getDepth(); ++z) {
        for (int y = 0; y < grid.getHeight(); ++y) {
            for (int x = 0; x < grid.getWidth(); ++x) {
                int index = grid.getIndex(x, y, z);

                if (grid.is_solid[index]) {
                    continue;
                }

                // Calculate macroscopic properties
                double rho = grid.f0[index] + grid.f1[index] + grid.f2[index] + grid.f3[index] + grid.f4[index] +
                             grid.f5[index] + grid.f6[index] + grid.f7[index] + grid.f8[index] + grid.f9[index] +
                             grid.f10[index] + grid.f11[index] + grid.f12[index] + grid.f13[index] +
                             grid.f14[index] + grid.f15[index] + grid.f16[index] + grid.f17[index] +
                             grid.f18[index];

                double ux = (grid.f1[index] * cx[1] + grid.f2[index] * cx[2] + grid.f7[index] * cx[7] +
                             grid.f8[index] * cx[8] + grid.f9[index] * cx[9] + grid.f10[index] * cx[10] +
                             grid.f11[index] * cx[11] + grid.f12[index] * cx[12] + grid.f13[index] * cx[13] +
                             grid.f14[index] * cx[14]) / rho;

                double uy = (grid.f3[index] * cy[3] + grid.f4[index] * cy[4] + grid.f7[index] * cy[7] +
                             grid.f8[index] * cy[8] + grid.f9[index] * cy[9] + grid.f10[index] * cy[10] +
                             grid.f15[index] * cy[15] + grid.f16[index] * cy[16] + grid.f17[index] * cy[17] +
                             grid.f18[index] * cy[18]) / rho;

                double uz = (grid.f5[index] * cz[5] + grid.f6[index] * cz[6] + grid.f11[index] * cz[11] +
                             grid.f12[index] * cz[12] + grid.f13[index] * cz[13] + grid.f14[index] * cz[14] +
                             grid.f15[index] * cz[15] + grid.f16[index] * cz[16] + grid.f17[index] * cz[17] +
                             grid.f18[index] * cz[18]) / rho;

                grid.rho[index] = rho;
                grid.ux[index] = ux;
                grid.uy[index] = uy;
                grid.uz[index] = uz;


                // Collision
                double u_sq = ux * ux + uy * uy + uz * uz;
                for (int i = 0; i < Q; ++i) {
                    double cu = cx[i] * ux + cy[i] * uy + cz[i] * uz;
                    double feq = w[i] * rho * (1.0 + 3.0 * cu + 4.5 * cu * cu - 1.5 * u_sq);
                    double* f = nullptr;
                    double* f_tmp = nullptr;
                    switch(i) {
                        case 0: f = &grid.f0[index]; f_tmp = &grid.f0_tmp[index]; break;
                        case 1: f = &grid.f1[index]; f_tmp = &grid.f1_tmp[index]; break;
                        case 2: f = &grid.f2[index]; f_tmp = &grid.f2_tmp[index]; break;
                        case 3: f = &grid.f3[index]; f_tmp = &grid.f3_tmp[index]; break;
                        case 4: f = &grid.f4[index]; f_tmp = &grid.f4_tmp[index]; break;
                        case 5: f = &grid.f5[index]; f_tmp = &grid.f5_tmp[index]; break;
                        case 6: f = &grid.f6[index]; f_tmp = &grid.f6_tmp[index]; break;
                        case 7: f = &grid.f7[index]; f_tmp = &grid.f7_tmp[index]; break;
                        case 8: f = &grid.f8[index]; f_tmp = &grid.f8_tmp[index]; break;
                        case 9: f = &grid.f9[index]; f_tmp = &grid.f9_tmp[index]; break;
                        case 10: f = &grid.f10[index]; f_tmp = &grid.f10_tmp[index]; break;
                        case 11: f = &grid.f11[index]; f_tmp = &grid.f11_tmp[index]; break;
                        case 12: f = &grid.f12[index]; f_tmp = &grid.f12_tmp[index]; break;
                        case 13: f = &grid.f13[index]; f_tmp = &grid.f13_tmp[index]; break;
                        case 14: f = &grid.f14[index]; f_tmp = &grid.f14_tmp[index]; break;
                        case 15: f = &grid.f15[index]; f_tmp = &grid.f15_tmp[index]; break;
                        case 16: f = &grid.f16[index]; f_tmp = &grid.f16_tmp[index]; break;
                        case 17: f = &grid.f17[index]; f_tmp = &grid.f17_tmp[index]; break;
                        case 18: f = &grid.f18[index]; f_tmp = &grid.f18_tmp[index]; break;
                    }
                    *f_tmp = *f - (1.0 / tau) * (*f - feq);
                }
            }
        }
    }
}

void LBM::stream() {
    for (int z = 0; z < grid.getDepth(); ++z) {
        for (int y = 0; y < grid.getHeight(); ++y) {
            for (int x = 0; x < grid.getWidth(); ++x) {
                int current_index = grid.getIndex(x, y, z);
                if (grid.is_solid[current_index]) {
                    continue;
                }

                for (int i = 0; i < Q; ++i) {
                    int sx = (x - cx[i] + grid.getWidth()) % grid.getWidth();
                    int sy = (y - cy[i] + grid.getHeight()) % grid.getHeight();
                    int sz = (z - cz[i] + grid.getDepth()) % grid.getDepth();
                    int source_index = grid.getIndex(sx, sy, sz);

                    double* f = nullptr;
                    double val;

                    if (grid.is_solid[source_index]) {
                        // Bounce-back
                        int opp_i = opposite[i];
                        double* f_tmp_opp = nullptr;
                        switch(opp_i) {
                            case 0: f_tmp_opp = &grid.f0_tmp[current_index]; break;
                            case 1: f_tmp_opp = &grid.f1_tmp[current_index]; break;
                            case 2: f_tmp_opp = &grid.f2_tmp[current_index]; break;
                            case 3: f_tmp_opp = &grid.f3_tmp[current_index]; break;
                            case 4: f_tmp_opp = &grid.f4_tmp[current_index]; break;
                            case 5: f_tmp_opp = &grid.f5_tmp[current_index]; break;
                            case 6: f_tmp_opp = &grid.f6_tmp[current_index]; break;
                            case 7: f_tmp_opp = &grid.f7_tmp[current_index]; break;
                            case 8: f_tmp_opp = &grid.f8_tmp[current_index]; break;
                            case 9: f_tmp_opp = &grid.f9_tmp[current_index]; break;
                            case 10: f_tmp_opp = &grid.f10_tmp[current_index]; break;
                            case 11: f_tmp_opp = &grid.f11_tmp[current_index]; break;
                            case 12: f_tmp_opp = &grid.f12_tmp[current_index]; break;
                            case 13: f_tmp_opp = &grid.f13_tmp[current_index]; break;
                            case 14: f_tmp_opp = &grid.f14_tmp[current_index]; break;
                            case 15: f_tmp_opp = &grid.f15_tmp[current_index]; break;
                            case 16: f_tmp_opp = &grid.f16_tmp[current_index]; break;
                            case 17: f_tmp_opp = &grid.f17_tmp[current_index]; break;
                            case 18: f_tmp_opp = &grid.f18_tmp[current_index]; break;
                        }
                        val = *f_tmp_opp;
                    } else {
                        // Stream from fluid
                        double* f_tmp_src = nullptr;
                        switch(i) {
                            case 0: f_tmp_src = &grid.f0_tmp[source_index]; break;
                            case 1: f_tmp_src = &grid.f1_tmp[source_index]; break;
                            case 2: f_tmp_src = &grid.f2_tmp[source_index]; break;
                            case 3: f_tmp_src = &grid.f3_tmp[source_index]; break;
                            case 4: f_tmp_src = &grid.f4_tmp[source_index]; break;
                            case 5: f_tmp_src = &grid.f5_tmp[source_index]; break;
                            case 6: f_tmp_src = &grid.f6_tmp[source_index]; break;
                            case 7: f_tmp_src = &grid.f7_tmp[source_index]; break;
                            case 8: f_tmp_src = &grid.f8_tmp[source_index]; break;
                            case 9: f_tmp_src = &grid.f9_tmp[source_index]; break;
                            case 10: f_tmp_src = &grid.f10_tmp[source_index]; break;
                            case 11: f_tmp_src = &grid.f11_tmp[source_index]; break;
                            case 12: f_tmp_src = &grid.f12_tmp[source_index]; break;
                            case 13: f_tmp_src = &grid.f13_tmp[source_index]; break;
                            case 14: f_tmp_src = &grid.f14_tmp[source_index]; break;
                            case 15: f_tmp_src = &grid.f15_tmp[source_index]; break;
                            case 16: f_tmp_src = &grid.f16_tmp[source_index]; break;
                            case 17: f_tmp_src = &grid.f17_tmp[source_index]; break;
                            case 18: f_tmp_src = &grid.f18_tmp[source_index]; break;
                        }
                        val = *f_tmp_src;
                    }

                     switch(i) {
                        case 0: grid.f0[current_index] = val; break;
                        case 1: grid.f1[current_index] = val; break;
                        case 2: grid.f2[current_index] = val; break;
                        case 3: grid.f3[current_index] = val; break;
                        case 4: grid.f4[current_index] = val; break;
                        case 5: grid.f5[current_index] = val; break;
                        case 6: grid.f6[current_index] = val; break;
                        case 7: grid.f7[current_index] = val; break;
                        case 8: grid.f8[current_index] = val; break;
                        case 9: grid.f9[current_index] = val; break;
                        case 10: grid.f10[current_index] = val; break;
                        case 11: grid.f11[current_index] = val; break;
                        case 12: grid.f12[current_index] = val; break;
                        case 13: grid.f13[current_index] = val; break;
                        case 14: grid.f14[current_index] = val; break;
                        case 15: grid.f15[current_index] = val; break;
                        case 16: grid.f16[current_index] = val; break;
                        case 17: grid.f17[current_index] = val; break;
                        case 18: grid.f18[current_index] = val; break;
                    }
                }
            }
        }
    }
}