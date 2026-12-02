#include <iostream>
#include <fstream>
#include <string>
#include "Grid.h"
#include "integration.h"
#include "Point.h"
#include "Generated_Functions.h"
#include "Generated_Domain.h"

using namespace std;

void run_simulation(Grid& grid, Functions& f);

int main(int argc, char* argv[]){

    if (argc > 1 && string(argv[1]) == "run") {
        run_simulation(grid, f);
        return 0;}

    int n, m;

    cout << "Quelle dimension du domaine souhaitez-vous utiliser ? (1, 2 ou 3) : "<< flush;
    cin >> n;

    vector<double> bounds;
    vector<double> center;
    vector<size_t> N;

    ofstream file_domain("Generated_Domain.h");
    file_domain << "#ifndef GENERATED_DOMAIN_H\n";
    file_domain << "#define GENERATED_DOMAIN_H\n\n";
    file_domain << "#include \"Grid.h\"\n";
    file_domain << "#include <vector>\n\n";

    cout << "Voulez-vous utiliser un domaine rectangulaire (entrez 0) ou spherique (entrez 1) ? ";
    int domain_type;
    cin >> domain_type;
    if (domain_type == 1) {
        double radius;
        for (int i = 0; i < n; ++i) {
            double x;
            cout << "Entrez la coordonee du centre pour la dimension " << i + 1 << ": ";
            cin >> x;
            center.push_back(x);}
        cout << "Entrez le rayon du sphere/boule : ";
        cin >> radius;
        for (int i = 0; i < n; ++i) {
        size_t num;
        cout << "Entrez le nombre de subdivisions pour la dimension " << i + 1 << " : ";
        cin >> num;
        N.push_back(num);}

        file_domain << "inline Circle grid({";
        for (size_t i = 0; i < center.size(); ++i) {
            file_domain << center[i];
            if (i < center.size() - 1) file_domain << ", ";}
        file_domain << "}, {";
        for (size_t i = 0; i < N.size(); ++i) {
            file_domain << N[i];
            if (i < N.size() - 1) file_domain << ", ";}
        file_domain << "}, " << radius << ");\n\n";}
    else {
        for (int i = 0; i < n; ++i) {
            double min, max;
            cout << "Entrez les bornes pour la dimension " << i + 1 << " (min max) : ";
            cin >> min >> max;
            bounds.push_back(min);
            bounds.push_back(max);}
        for (int i = 0; i < n; ++i) {
            size_t num;
            cout << "Entrez le nombre de subdivisions pour la dimension " << i + 1 << " : ";
            cin >> num;
            N.push_back(num);}

        file_domain << "inline Grid grid({";
        for (size_t i = 0; i < bounds.size(); ++i) {
            file_domain << bounds[i];
            if (i < bounds.size() - 1) file_domain << ", ";}
        file_domain << "}, {";
        for (size_t i = 0; i < N.size(); ++i) {
            file_domain << N[i];
            if (i < N.size() - 1) file_domain << ", ";}
        file_domain << "});\n\n";}
    file_domain << "#endif\n";
    file_domain.close();

    cout << "Quelle dimension souhaitez-vous pour l'espace d'arrivee de f (R^m) : "; cin >> m;
    cin.ignore();
    ofstream file_function("Generated_Functions.h");
    vector<string> expressions(m);
    cout << "Entrez les expressions des fonctions f_i en utilisant la syntaxe C++, par exemple exp(-x*x)*cos(y) + z :\n";
    for (int i = 0; i < m; ++i){
        cout << "f" << i + 1 << " = ";
        getline(cin, expressions[i]);}
    file_function << "#ifndef GENERATED_FUNCTIONS_H\n";
    file_function << "#define GENERATED_FUNCTIONS_H\n\n";
    file_function << "#include \"Functions.h\"\n";
    file_function << "#include <cmath>\n\n";
    file_function << "inline Functions f([](const Point& p) {\n";
    for (int j = 0; j < n; ++j) {
        char variable = 'x' + j;
        file_function << "    double " << variable << " = p[" << j << "];\n";}
    file_function << "    return Point{";
    for (int i = 0; i < m; ++i) {
        file_function << " " << expressions[i];
        if (i < m - 1)
            file_function << ",";}
    file_function << "};";
    file_function << "});\n\n";
    file_function << "#endif\n";
    file_function.close();
    int compilation = system("g++ code.cpp Grid.cpp Integration.cpp Functions.cpp Point.cpp -o code_new.exe");
    if (compilation == 0){system("code_new.exe run");system("pause");}
    file_function.close();
    return 0;
}

void run_simulation(Grid& grid, Functions& f) {
    cout << "Midpoint : "; Midpoint(grid, f).integrate().affiche();
    cout << "Trapezoidal : "; Trapezoidal(grid, f).integrate().affiche();
    cout << "Simpson : "; Simpson(grid, f).integrate().affiche();
}