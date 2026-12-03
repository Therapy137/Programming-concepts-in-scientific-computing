#include "Grid.h"
#include <iostream>
#include "Functions.h"
#include "Integration.h"
#include "Generated_Domain.h"
#include "Generated_Functions.h"
#include "Point.h"

#include <string>

using namespace std;

int main(int argc, char *argv[]) {
    if (argc > 1 && string(argv[1]) == "run") {
        auto grids = createGrid();
        Point summ = f.evaluate(grids[0]->getCellCenter(0, 0, 0)) * 0.0;
        Point sumt = summ;
        Point sums = summ;
        Point cm = summ;
        Point ct = summ;
        Point cs = summ;
        int i = 1;
        for (const auto &g : grids) {
            cout << "Calcul pour le domaine " << i << flush <<endl;
            cm = Midpoint(*g,f).integrate();
            ct = Trapezoidal(*g,f).integrate();
            cs = Simpson(*g,f).integrate();
            cout << "Midpoint pour le domaine " << i << " : " << cm << flush<< endl;
            cout << "Trapezoidal pour le domaine " << i << " : " << ct << flush<< endl;
            cout << "Simpson pour le domaine " << i << " : " << cs << flush<< endl << endl;
            summ = summ + cm;
            sumt = sumt+ ct;
            sums = sums + cs;
            i++;
        }
        if (grids.size()>1) {
            cout << "Somme des domaines : " << endl;
            cout << "Midpoint : " << summ << endl;
            cout << "Trapezoidal : " << sumt << endl;
            cout << "Simpson : " << sums << endl;
        }
        return 0;
    }
}
