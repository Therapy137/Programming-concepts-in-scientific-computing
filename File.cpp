//
// Created by Theo on 02.12.2026.
//

#include "File.h"

#include <fstream>
#include <string>

void File::write(){
    std::ofstream file(filename);
    for (std::string i : content) {
        file << i;
    }

    file.close();
}

File::File(std::string fname) : filename(fname){}


DomainFile::DomainFile(std::string fname) : File(fname) {
    content.emplace_back("#ifndef GENERATED_DOMAIN_H\n");
    content.emplace_back("#define GENERATED_DOMAIN_H\n\n");
    content.emplace_back("#include \"Grid.h\"\n");
    content.emplace_back("#include <memory>\n");
    content.emplace_back("#include <vector>\n\n");

    content.emplace_back("inline std::vector<std::unique_ptr<Grid>> createGrid() {");
    content.emplace_back("std::vector<std::unique_ptr<Grid>> grids; \n");
}

FunctionFile::FunctionFile(std::string fname, int &domDim, std::vector<std::string>& expres) : File(fname), m(expres.size()) {
    content.emplace_back("#ifndef GENERATED_FUNCTIONS_H\n");
    content.emplace_back("#define GENERATED_FUNCTIONS_H\n\n");
    content.emplace_back("#include \"Functions.h\"\n");
    content.emplace_back("#include <cmath>\n\n");
    content.emplace_back("inline Functions f([](const Point& p) {\n");
    for (int j = 0; j < domDim; ++j) {
        char variable = 'x' + j;
        std::string s(1, variable);
        content.emplace_back("    double " + s + " = p[" + std::to_string(j) + "];\n");
    }
    content.emplace_back("    return Point{");
    for (int i = 0; i < m; ++i) {
        content.emplace_back(" " + expres[i]);
        if (i < m - 1)
            content.emplace_back(",");
    }
    content.emplace_back("};");
    content.emplace_back("});\n\n");
    content.emplace_back("#endif\n");

}

void DomainFile::addDomain(std::vector<double> &center, std::vector<size_t> &N, double &r) {
    content.emplace_back("grids.push_back(std::make_unique<Circle>(std::vector<double>{");
    for (size_t i = 0; i < center.size(); ++i) {
        content.emplace_back(std::to_string(center[i]));
        if (i < center.size() - 1) content.emplace_back(", ");
    }
    content.emplace_back("}, std::vector<std::size_t>{");
    for (size_t i = 0; i < N.size(); ++i) {
        content.emplace_back(std::to_string(N[i]));
        if (i < N.size() - 1) content.emplace_back(", ");
    }
    content.emplace_back("}, " + std::to_string(r) + "));\n\n");
}

void DomainFile::addDomain(std::vector<double> &bounds, std::vector<size_t> &N) {
    content.emplace_back("grids.push_back(std::make_unique<Grid>(std::vector<double>{");
    for (size_t i = 0; i < bounds.size(); ++i) {
        content.emplace_back(std::to_string(bounds[i]));
        if (i < bounds.size() - 1) content.emplace_back(", ");
    }
    content.emplace_back("}, std::vector<size_t>{");
    for (size_t i = 0; i < N.size(); ++i) {
        content.emplace_back(std::to_string(N[i]));
        if (i < N.size() - 1) content.emplace_back(", ");
    }
    content.emplace_back("}));\n\n");
}

void DomainFile::bottom() {
    content.emplace_back("return grids; \n}\n");
    content.emplace_back("#endif\n");
}
