#include <iostream>
#include <fstream>
#include <string>
#include "Grid.h"
#include "integration.h"
#include "Point.h"
#include "GeneratedFunctions.h"

using namespace std;
int main(int argc, char* argv[]){
    
    Square grid2D({0,1}, 100, {0,1}, 100);
    
    if (argc > 1 && string(argv[1]) == "run"){
        
        cout << "Midpoint : " << Midpoint(grid2D, f).integrate() << endl << flush;
        cout << "Trapezoidal : " << Trapezoidal(grid2D, f).integrate() << endl <<flush;
        cout << "Simpson : " << Simpson(grid2D, f).integrate() << endl << flush;


        return 0;
    
    }

    int n, m;
    cout << "Quelle dimension du domaine souhaitez-vous utiliser ? (1, 2 ou 3) : ";
    cin >> n;
    cout << "Nombre de fonctions : "; cin >> m;
    cin.ignore();

    ofstream file("GeneratedFunctions.h");
    vector<string> expressions(m);
    for (int i = 0; i < m; ++i){
        cout << "f" << i + 1 << " = ";
        getline(cin, expressions[i]);}

    file << "#ifndef GENERATED_FUNCTIONS_H\n";
    file << "#define GENERATED_FUNCTIONS_H\n\n";
    file << "#include \"Functions.h\"\n";
    file << "#include <cmath>\n\n";
    file << "inline Functions f([](const Point& p) {\n";

    for (int j = 0; j < n; ++j) {
        char variable = 'x' + j;
        file << "    double " << variable << " = p[" << j << "];\n";}
    file << "    return Point{\n";
    for (int i = 0; i < m; ++i) {
        file << "        " << expressions[i];
        if (i < m - 1)
            file << ",";
        file << "\n";}
    file << "    };\n";
    file << "});\n\n";
    file << "#endif\n";
    file.close();
    int compilation = system("g++ code.cpp Grid.cpp Integration.cpp Functions.cpp Point.cpp -o code_new.exe");

    if (compilation == 0){
        system("code_new.exe run");system("pause");}

    file.close();
    return 0;
}
