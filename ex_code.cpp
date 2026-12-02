//
// Created by Theo on 02.12.2026.
//
#include "Grid.h"
#include <iostream>
#include "Functions.h"
#include "Integration.h"
#include "Generated_Domain.h"
#include "Generated_Functions.h"
#include "Point.h"

#include <string>

using namespace std;

void run_simulation(Grid &grid, Functions &f) {
    cout << "Midpoint : ";
    Midpoint(grid, f).integrate().affiche();
    cout << "Trapezoidal : ";
    Trapezoidal(grid, f).integrate().affiche();
    cout << "Simpson : ";
    Simpson(grid, f).integrate().affiche();
}
int main(int argc, char *argv[]) {
    if (argc > 1 && string(argv[1]) == "run") {
        run_simulation(grid, f);
        return 0;
    }
}
