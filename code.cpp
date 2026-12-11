#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <limits>

#include "lib/File.h"

/**@brief Permet de faire une demande à l'utilisateur en s'assurant que le type soit valide
 *
 *
 * @tparam T Type de la variable pour laquelle l'utilisateur doit entrer une valeur
 * @param text Prompt auquel l'utilisateur doit répondre
 * @return Entrée valide de l'utilisateur
 */
template<typename T>
T GetInput(std::string text) {
    T value;
    std::cout << text << std::flush;
    while (!(std::cin >> value)) {
        std::cout << "Erreur de lecture, veuillez recommencer" << std::endl;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << text << std::flush;
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return value;
}

/**
 * @file code.cpp
 * @brief Permet de chercher les entrées de l'utilisateur
 *
 * Afin de permettre à l'utilisateur d'entrer une fonction sous forme littérale, une solution est de créer un autre
 * fichier et de le compiler avec l'expression entrée par l'utilisateur. C'est pour cette raison qu'il y a
 * le fichier ex_code.cpp qui permet l'execution avec le domaine et la fonction entrée par l'utilisateur.
 */
int main(int argc, char *argv[]) {
    int domain_dim = 0, func_dim = 0, domain_num = 0, domain_type = -1;
    std::string const domain_file_name = "Generated_Domains.h";
    DomainFile domain_file(domain_file_name);
    do {
        domain_dim = GetInput<int>("Quelle dimension du domaine souhaitez-vous utiliser ( i.e la valeur de n ) ? (1, 2 ou 3) : ");
    } while ((domain_dim < 1) || (domain_dim > 3));


    do {
        domain_num = GetInput<int>("L'union de combien de domaines souhaitez-vous utiliser ? : ");
    } while (domain_num < 1);
    for (int k = 0; k < domain_num; ++k) {
        std::vector<double> bounds, center;
        std::vector<size_t> n;
        if (domain_dim != 1) {
            do {
                domain_type = GetInput<int>(
                    "Voulez-vous utiliser un domaine rectangulaire (entrez 0) ou spherique (entrez 1) :");
            } while ((domain_type != 0) && (domain_type != 1));
        } else {
            domain_type = 0;
        }


        if (domain_type == 1) {
            double radius;
            for (int i = 0; i < domain_dim; ++i) {
                double x;
                x = GetInput<double>("Entrez la coordonee du centre de la sphere/boule pour la dimension " + std::to_string(i + 1) + ": ");
                center.push_back(x);
            }

            do {
                radius = GetInput<double>("Entrez le rayon de la sphere/boule : ");
            } while (radius <= 0);
            for (int i = 0; i < domain_dim; ++i) {
                int num;
                do {
                    num = GetInput<int>(
                        "Entrez le nombre de subdivisions pour la dimension " + std::to_string(i + 1) +
                        " (doit etre pair) : ");
                } while (num < 1 || num % 2 != 0);
                n.push_back(num);
            }
            domain_file.AddDomain(center, n, radius);
        } else {
            for (int i = 0; i < domain_dim; ++i) {
                double min = 1, max = 0;
                do {
                    min = GetInput<double>(
                        "Entrez la valeur min pour la dimension " + std::to_string(i + 1) + " (max > min) : ");
                    max = GetInput<double>(
                        "Entrez la valeur max pour la dimension " + std::to_string(i + 1) + " (max > min) : ");
                } while (min > max);
                bounds.push_back(min);
                bounds.push_back(max);
            }
            for (int i = 0; i < domain_dim; ++i) {
                int num;
                do {
                    num = GetInput<int>(
                        "Entrez le nombre de subdivisions pour la dimension " + std::to_string(i + 1) +
                        " (cette valeur doit etre pair) : ");
                } while (num % 2 != 0 || num < 1);
                n.push_back(num);
                num = 0;
            }
            domain_file.AddDomain(bounds, n);
        }
        bounds.clear();
        center.clear();
        n.clear();
    }
    domain_file.Bottom();
    domain_file.Write();
    do {
        func_dim = GetInput<int>("Quelle dimension souhaitez-vous pour l'espace d'arrivee de f ( i.e la valeur de m ) : ");
    } while (func_dim < 1 || func_dim > 3);

    std::vector<std::string> expressions(func_dim);
    for (int i = 0; i < func_dim; ++i) {
        do {
            std::cout << "Entrez les expressions des fonctions f_i en utilisant la syntaxe C++, par exemple exp(-x*x)*cos(y) + z :\nf"
                + std::to_string(i + 1) + " : ";
            std::getline(std::cin, expressions[i]);
        } while ((expressions[i].find('y') != std::string::npos && domain_dim < 2) || (
                     expressions[i].find('z') != std::string::npos && domain_dim < 3));
    }
    std::string const function_file_name = "Generated_Function.h";
    FunctionFile(function_file_name, domain_dim, expressions).Write();

#if defined(_WIN32)
    int compilation = system(
        "g++ -I. ex_code.cpp lib/Grid.cpp lib/Integration.cpp lib/Functions.cpp lib/Point.cpp -o code_new.exe");
    if (compilation == 0) {
        system("code_new.exe run");
        system("pause");
    }
#elif defined(__linux__)
    int compilation = system(
        "g++ -I. ex_code.cpp lib/Grid.cpp lib/Integration.cpp lib/Functions.cpp lib/Point.cpp -o code_new");
    if (compilation == 0) {
        system("./code_new run");
    }
#endif

    return 0;
}
