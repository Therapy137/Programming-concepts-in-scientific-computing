
#ifndef MYPROJECT_FILE_H
#define MYPROJECT_FILE_H
#include <vector>
#include <string>

class File {
protected:
    std::string filename_;
    std::vector<std::string> content_;

public:
    void Write();

    File(const std::string&);
};

class DomainFile : public File {
public:
    DomainFile(const std::string &fname);
    void AddDomain(std::vector<double> &center, std::vector<size_t> &N, double &r);
    void AddDomain(std::vector<double> &bounds, std::vector<size_t> &N);
    void Bottom();
};

class FunctionFile : public File {
private:
    size_t m_;

public:
    FunctionFile(std::string const &fname, int &domDim, std::vector<std::string> &expres);
};
#endif //MYPROJECT_FILE_H
