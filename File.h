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
public:
    DomainFile(std::string fname);
    void addDomain(std::vector<double> &center, std::vector<size_t> &N, double &r);
    void addDomain(std::vector<double> &bounds, std::vector<size_t> &N);
    void bottom();
};

class FunctionFile : public File {
private:
    size_t m;

public:
    FunctionFile(std::string fname, int &domDim, std::vector<std::string> &expres);
};
#endif //MYPROJECT_FILE_H
