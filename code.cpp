#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <limits>

#include "lib/File.h"

/**@brief Prompts the user for input while ensuring the type is valid
 *
 *
 * @tparam T Type of the variable for which the user must enter a value
 * @param text Prompt that the user must respond to
 * @return Valid user input
 */
template<typename T>
T GetInput(std::string text) {
    T value;
    std::cout << text << std::flush;
    while (!(std::cin >> value)) {
        std::cout << "Read error, please try again." << std::endl;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << text << std::flush;
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return value;
}

/**
 * @file code.cpp
 * @brief Collects user inputs
 *
 * In order to allow the user to enter a function in literal form, one solution is to create another
 * file and compile it with the expression entered by the user. This is why
 * the file ex_code.cpp exists, allowing execution with the domain and function entered by the user.
 */
int main(int argc, char *argv[]) {
    int domain_dim = 0, func_dim = 0, domain_num = 0, domain_type = -1;
    std::string const domain_file_name = "Generated_Domains.h";
    DomainFile domain_file(domain_file_name);
    do {
        domain_dim = GetInput<int>("Specify the dimension n = 1,2,3 of the integration space : ");
    } while ((domain_dim < 1) || (domain_dim > 3));


    do {
        domain_num = GetInput<int>("Over the union of how many domains do you wish to integrate? : ");
    } while (domain_num < 1);
    for (int k = 0; k < domain_num; ++k) {
        std::vector<double> bounds, center;
        std::vector<size_t> n;
        if (domain_dim != 1) {
            do {
                domain_type = GetInput<int>(
                    "Please specify the domain type: rectangular (input 0) or spherical (input 1) : ");
            } while ((domain_type != 0) && (domain_type != 1));
        } else {
            domain_type = 0;
        }


        if (domain_type == 1) {
            double radius;
            for (int i = 0; i < domain_dim; ++i) {
                double x;
                x = GetInput<double>(
                    "Please specify the coordinates of the center of the sphere/ball for the dimension " +
                    std::to_string(i + 1) + " : ");
                center.push_back(x);
            }

            do {
                radius = GetInput<double>("Please enter the radius of the sphere/ball : ");
            } while (radius <= 0);
            for (int i = 0; i < domain_dim; ++i) {
                int num;
                do {
                    num = GetInput<int>(
                        "Please enter an even number of subdivisions for the dimension " + std::to_string(i + 1) +
                        " : ");
                } while (num < 1 || num % 2 != 0);
                n.push_back(num);
            }
            domain_file.AddDomain(center, n, radius);
        } else {
            for (int i = 0; i < domain_dim; ++i) {
                double min = 1, max = 0;
                do {
                    min = GetInput<double>(
                        "Please enter the minimum value for the dimension " + std::to_string(i + 1) +
                        " (max > min) : ");
                    max = GetInput<double>(
                        "Please enter the maximum value for the dimension " + std::to_string(i + 1) +
                        " (max > min) : ");
                } while (min > max);
                bounds.push_back(min);
                bounds.push_back(max);
            }
            for (int i = 0; i < domain_dim; ++i) {
                int num;
                do {
                    num = GetInput<int>(
                        "Please enter an even number of subdivisions for the dimension " + std::to_string(i + 1) +
                        " : ");
                } while (num < 1 || num % 2 != 0);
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
        func_dim = GetInput<int>("Please specify the dimension m of the target space of f : ");
    } while (func_dim < 1 || func_dim > 3);

    std::vector<std::string> expressions(func_dim);
    for (int i = 0; i < func_dim; ++i) {
        std::cout << "Enter the expressions for the components f_i in C++ syntax, e.g. exp(-x*x)*cos(y) + z :\nf"
                + std::to_string(i + 1) + " : ";
        std::getline(std::cin, expressions[i]);
    }
    std::string const function_file_name = "Generated_Function.h";
    FunctionFile(function_file_name, domain_dim, expressions).Write();

#if defined(_WIN32)
    int compilation = system(
        "g++ -I. ex_code.cpp lib/Grid.cpp lib/Integration.cpp lib/Functions.cpp lib/Point.cpp -o code_new.exe");
    if (compilation == 0) {
        system("code_new.exe run");
        system("pause");
        system("del code_new.exe Generated_Function.h Generated_Domains.h");
    }
#elif defined(__linux__)
    int compilation = system(
        "g++ -I. ex_code.cpp lib/Grid.cpp lib/Integration.cpp lib/Functions.cpp lib/Point.cpp -o code_new");
    if (compilation == 0) {
        system("./code_new run");
        system("rm code_new Generated_Function.h Generated_Domains.h");
    }
#endif

    return 0;
}
