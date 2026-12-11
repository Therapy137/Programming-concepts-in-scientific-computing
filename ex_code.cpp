#include <iostream>
#include <string>

#include "lib/Functions.h"
#include "lib/Integration.h"
#include "lib/Point.h"
#include "Generated_Domains.h"
#include "Generated_Function.h"

/**@file ex_code.cpp
 * @brief calcule les intégrales avec les valeurs entrées par l'utilisateur
 *
 * Les intégrales sont évaluées par les trois méthodes.
 */
int main(int argc, char *argv[]) {
    if (argc > 1 && std::string(argv[1]) == "run") {
        auto grids = CreateGrid();
        Point summ = f.evaluate(grids[0]->GetCellCenter(0, 0, 0)) * 0.0;
        Point sumt = summ;
        Point sums = summ;
        Point cm = summ;
        Point ct = summ;
        Point cs = summ;
        int i = 1;
        for (const auto &g: grids) {
            std::cout << "=======================================================" << std::flush << std::endl;
            std::cout << "-> Calculation for the domain " << i << std::flush << std::endl;
            cm = Midpoint(*g, f).Integrate();
            ct = Trapezoidal(*g, f).Integrate();
            cs = Simpson(*g, f).Integrate();
            std::cout << "Midpoint for the domain " << i << " : " << cm << std::flush << std::endl;
            std::cout << "Trapezoidal for the domain " << i << " : " << ct << std::flush << std::endl;
            std::cout << "Simpson for the domain " << i << " : " << cs << std::flush << std::endl;
            summ = summ + cm;
            sumt = sumt + ct;
            sums = sums + cs;
            i++;
        }
        if (grids.size() > 1) {
            std::cout << "-------------------------------------------------------" << std::flush << std::endl;
            std::cout << "-> Sum of the domains : " << std::endl;
            std::cout << "Midpoint : " << summ << std::endl;
            std::cout << "Trapezoidal : " << sumt << std::endl;
            std::cout << "Simpson : " << sums << std::endl;
        }
        return 0;
    }
}
