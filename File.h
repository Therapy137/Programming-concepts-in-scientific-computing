//
// Created by Theo on 02.12.2026.
//

#ifndef MYPROJECT_FILE_H
#define MYPROJECT_FILE_H
#include <vector>
#include <string>

class File {
protected:
    std::string filename;
    std::vector<std::string> content;

public:
    void write();

    File(std::string);
};

class DomainFile : public File {
private:
    int domainType;

public:
    DomainFile(std::string fname, std::vector<double> &bounds, std::vector<size_t> &N);

    DomainFile(std::string fname, std::vector<double> &coords, std::vector<size_t> &N, double &radius);
};

class FunctionFile : public File {
private:
    int m;
    size_t domSize;

public:
    FunctionFile(std::string fname, int &domDim, std::vector<std::string> &expres);
};
#endif //MYPROJECT_FILE_H
