#include <iostream>
#include <fstream>
#include <string>

#include "File.h"
#include <limits>
using namespace std;

template<typename T>
T getInput(std::string text) {
    T value;
    cout << text << flush;
    while (!(cin >> value)) {
        cout << "Erreur de lecture, veuillez recommencer" << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << text << flush;
    };
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return value;
}

int main(int argc, char *argv[]) {
    int domainDim, funcDim, domNum, domType;

    DomainFile domfile("Generated_Domain.h");
    do {
        domainDim = getInput<int>("Quelle dimension du domaine souhaitez-vous utiliser ? (1, 2 ou 3) : ");
    } while ((domainDim < 1) || (domainDim > 3));


    do { domNum = getInput<int>("Combien de domaines souhaitez-vous utiliser ? : "); } while (domNum < 1);
    for (int k = 0; k < domNum; ++k) {
        vector<double> bounds, center;
        vector<size_t> N;
        if (domainDim != 1) {
            do {
                domType = getInput<int>(
                    "Voulez-vous utiliser un domaine rectangulaire (entrez 0) ou spherique (entrez 1) :");
            } while ((domType != 0) && (domType != 1));
        } else { domType = 0; }


        if (domType == 1) {
            double radius;
            for (int i = 0; i < domainDim; ++i) {
                double x;
                x = getInput<double>("Entrez la coordonee du centre pour la dimension " + std::to_string(i + 1) + ": ");
                center.push_back(x);
            }

            do { radius = getInput<double>("Entrez le rayon de la sphere/boule : "); } while (radius <= 0);
            for (int i = 0; i < domainDim; ++i) {
                int num;
                do {
                    num = getInput<int>(
                        "Entrez le nombre de subdivisions pour la dimension " + std::to_string(i + 1) +
                        " (doit etre pair) : ");
                } while (num < 1 || num % 2 != 0);
                N.push_back(num);
            }
            domfile.addDomain(center, N, radius);
        } else {
            for (int i = 0; i < domainDim; ++i) {
                double min = 1, max = 0;
                do {
                    min = getInput<double>(
                        "Entrez la valeur min pour la dimension " + std::to_string(i + 1) + " (max > min) : ");
                    max = getInput<double>(
                        "Entrez la valeur max pour la dimension " + std::to_string(i + 1) + " (max > min) : ");
                } while (min >= max);
                bounds.push_back(min);
                bounds.push_back(max);
            }
            for (int i = 0; i < domainDim; ++i) {
                int num;
                do {
                    num = getInput<int>(
                        "Entrez le nombre de subdivisions pour la dimension " + std::to_string(i + 1) +
                        " (doit etre pair) : ");
                } while (num % 2 != 0 || num < 1);
                N.push_back(num);
                num = 0;
            }
            domfile.addDomain(bounds, N);
        }
        bounds.clear();
        center.clear();
        N.clear();
    }
    domfile.bottom();
    domfile.write();
    do {
        funcDim = getInput<int>("Quelle dimension souhaitez-vous pour l'espace d'arrivee de f (R^m) : ");
    } while (funcDim < 1 || funcDim > 3);

    vector<string> expressions(funcDim);
    for (int i = 0; i < funcDim; ++i) {
        do {
            expressions[i] = getInput<string>(
                "Entrez les expressions des fonctions f_i en utilisant la syntaxe C++, par exemple exp(-x*x)*cos(y) + z :\nf"
                + std::to_string(i + 1) + " : ");
        } while ((expressions[i].find('y') != std::string::npos && domainDim < 2) || (
                     expressions[i].find('z') != std::string::npos && domainDim < 3));
    }
    FunctionFile("Generated_Functions.h", domainDim, expressions).write();

    int compilation = system("g++ ex_code.cpp Grid.cpp Integration.cpp Functions.cpp Point.cpp -o code_new.exe");
    if (compilation == 0) {
        system("code_new.exe run");
        system("pause");
    }
    return 0;
}
