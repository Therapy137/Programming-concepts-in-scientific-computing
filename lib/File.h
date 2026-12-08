#ifndef MYPROJECT_FILE_H
#define MYPROJECT_FILE_H
#include <vector>
#include <string>

/**
     * @brief Cette classe sert a créer les fichiers nécessaires
     *
     * Utile pour que l'utilisateur puisse simplement
     * entrer l'expression de la fonction dans
     * l'invite de commande ainsi que pour utiliser plusieurs domaines
     */
class File {
protected:
    std::string filename_; ///< Nom du fichier
    std::vector<std::string> content_; ///< Contenu du fichier

public:
    /**
     * @brief Écrit le contenu de @ref content_ dans le fichier portant le nom @ref filename_ .
     */
    void Write();

    File(const std::string &);
};

/**
     * @brief Correspond à un @ref File pour les domaines.
     *
     * Il peut y avoir plusieurs domaines, mais une seule fonction,
     * d'où l'utilité de faire deux classes distinctes.
     */
class DomainFile : public File {
public:
    DomainFile(const std::string &fname); ///< Initialise le contenu avec le début du fichier
    void AddDomain(std::vector<double> &center, std::vector<size_t> &N, double &r);

    ///< Ajoute une ligne pour un domaine @ref Circle
    void AddDomain(std::vector<double> &bounds, std::vector<size_t> &N); ///< Ajoute une ligne pour un domaine @ref Grid
    /**
     * @brief Fin du fichier
     *
     * Sert à ajouter le #endif, étant donné qu'il peut y avoir un certain nombre de domaines qu'on ne connaît pas à l'avance.
     */
    void Bottom();
};

/**
     * @brief Correspond à un @ref File pour les fonctions.
     */
class FunctionFile : public File {
private:
    size_t m_; ///< Dimension de la fonction, f : R^m -> R^m

public:
    /**
     *  @param expres Expression de la fonction sous forme de string
     *  @param dom_dim Dimension du domaine
     *
     *  @brief Crée le contenu du fichier pour la fonction
     *
     *  Ici, @ref expres est l'expression de la fonction
     *  et @ref domDim la dimension du domaine
     */
    FunctionFile(std::string const &fname, int &dom_dim, std::vector<std::string> &expres);
};
#endif //MYPROJECT_FILE_H
