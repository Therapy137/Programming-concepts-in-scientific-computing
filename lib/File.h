#ifndef MYPROJECT_FILE_H
#define MYPROJECT_FILE_H
#include <vector>
#include <string>

/**
     * @brief This class is used to create the necessary files
     *
     * Useful so that the user can simply
     * enter the function expression in
     * the command prompt as well as use multiple domains
     */
class File {
protected:
    std::string filename_; ///< Name of the file
    std::vector<std::string> content_; ///< Content of the file

public:
    /**
     * @brief Writes the content of @ref content_ into the file named @ref filename_ .
     */
    void Write();

    File(const std::string &);
};

/**
     * @brief Corresponds to a @ref File for domains.
     *
     * There can be multiple domains, but only one function,
     * hence the usefulness of having two separate classes.
     */
class DomainFile : public File {
public:
    DomainFile(const std::string &fname); ///< Initializes the content with the beginning of the file
    void AddDomain(std::vector<double> &center, std::vector<size_t> &N, double &r);

    ///< Adds a line for a @ref Circle domain
    void AddDomain(std::vector<double> &bounds, std::vector<size_t> &N); ///< Adds a line for a @ref Grid domain
    /**
     * @brief End of the file
     *
     * Used to add the #endif, given that there may be an arbitrary number of domains not known in advance.
     */
    void Bottom();
};

/**
     * @brief Corresponds to a @ref File for functions.
     */
class FunctionFile : public File {
private:
    size_t m_; ///< Dimension of the function, f : R^m -> R^m

public:
    /**
     *  @param expres Function expression as a string
     *  @param dom_dim Domain dimension
     *
     *  @brief Creates the file content for the function
     *
     *  Here, @ref expres is the function expression
     *  and @ref domDim is the domain dimension
     */
    FunctionFile(std::string const &fname, int &dom_dim, std::vector<std::string> &expres);
};
#endif //MYPROJECT_FILE_H