#include "File.h"

#include <fstream>
#include <filesystem>
#include <string>
#include <vector>

void File::Write() {
    std::filesystem::create_directories("generated");
    std::ofstream file(filename_);
    for (std::string i : content_) {
        file << i;
    }

    file.close();
}

File::File(const std::string &fname) : filename_(fname) {
}


DomainFile::DomainFile(const std::string &fname) : File(fname) {
    content_.emplace_back("#ifndef PCSC_GENERATED_DOMAINS_H_\n");
    content_.emplace_back("#define PCSC_GENERATED_DOMAINS_H_\n\n");
    content_.emplace_back("#include \"lib/Grid.h\"\n");
    content_.emplace_back("#include <memory>\n");
    content_.emplace_back("#include <vector>\n\n");

    content_.emplace_back("inline std::vector<std::unique_ptr<Grid>> CreateGrid() {");
    content_.emplace_back("std::vector<std::unique_ptr<Grid>> grids; \n");
}

FunctionFile::FunctionFile(std::string const &fname, int &domDim, std::vector<std::string> &expres) : File(fname),
    m_(expres.size()) {
    content_.emplace_back("#ifndef PCSC_GENERATED_FUNCTIONS_H_\n");
    content_.emplace_back("#define PCSC_GENERATED_FUNCTIONS_H_\n\n");
    content_.emplace_back("#include \"lib/Functions.h\"\n");
    content_.emplace_back("#include \"lib/Point.h\"\n");
    content_.emplace_back("#include <cmath>\n\n");
    content_.emplace_back("inline Functions f([](const Point& p) {\n");
    for (int j = 0; j < domDim; ++j) {
        char variable = 'x' + j;
        std::string s(1, variable);
        content_.emplace_back("    double " + s + " = p[" + std::to_string(j) + "];\n");
    }
    content_.emplace_back("    return Point{");
    for (int i = 0; i < m_; ++i) {
        content_.emplace_back(" " + expres[i]);
        if (i < m_ - 1)
            content_.emplace_back(",");
    }
    content_.emplace_back("};");
    content_.emplace_back("});\n\n");
    content_.emplace_back("#endif //PCSC_GENERATED_FUNCTIONS_H_\n");
}

void DomainFile::AddDomain(std::vector<double> &center, std::vector<size_t> &N, double &r) {
    content_.emplace_back("grids.push_back(std::make_unique<Circle>(std::vector<double>{");
    for (size_t i = 0; i < center.size(); ++i) {
        content_.emplace_back(std::to_string(center[i]));
        if (i < center.size() - 1) content_.emplace_back(", ");
    }
    content_.emplace_back("}, std::vector<std::size_t>{");
    for (size_t i = 0; i < N.size(); ++i) {
        content_.emplace_back(std::to_string(N[i]));
        if (i < N.size() - 1) content_.emplace_back(", ");
    }
    content_.emplace_back("}, " + std::to_string(r) + "));\n\n");
}

void DomainFile::AddDomain(std::vector<double> &bounds, std::vector<size_t> &N) {
    content_.emplace_back("grids.push_back(std::make_unique<Grid>(std::vector<double>{");
    for (size_t i = 0; i < bounds.size(); ++i) {
        content_.emplace_back(std::to_string(bounds[i]));
        if (i < bounds.size() - 1) content_.emplace_back(", ");
    }
    content_.emplace_back("}, std::vector<size_t>{");
    for (size_t i = 0; i < N.size(); ++i) {
        content_.emplace_back(std::to_string(N[i]));
        if (i < N.size() - 1) content_.emplace_back(", ");
    }
    content_.emplace_back("}));\n\n");
}

void DomainFile::Bottom() {
    content_.emplace_back("return grids; \n}\n");
    content_.emplace_back("#endif //PCSC_GENERATED_DOMAINS_H_\n");
}
