#ifndef PCSC_INTEGRATION_H_
#define PCSC_INTEGRATION_H_

#include "Grid.h"
#include "Functions.h"

/**
 * @brief Classe virtuelle qui permet de définir des fonctions / valeurs communes aux types d'intégrations
 */
class Integration {
protected:
    const Grid &grid_; ///< Domaine d'intégration
    const Functions &func_; ///< Intégrande
public:
    /**@brief Initialise @ref grid_ et @ref func_
     *
     * @param g Domaine #Grid
     * @param f Fonction à intégrer #Functions
     */
    Integration(const Grid &g, const Functions &f);
    virtual ~Integration() = default;
    virtual Point Integrate() const =0;
};

/**
 * @brief Classe qui permet l'intégration avec la méthode Midpoint
 */
class Midpoint : public Integration {
public:
    using Integration::Integration;

    /**@brief Calcul de l'intégrale
     *
     *Évalue la fonction au centre de chaque cellule et multiplie par le jacobien à chaque point. Finalement,
     *multiplie par la mesure de la cellule.
     *
     * @return Intégrale de @ref func_ sur le domaine @ref grid_ sous forme de @ref Point
     */
    Point Integrate() const override;
};
/**
 * @brief Classe qui permet l'intégration avec la méthode Trapezoidal
 */
class Trapezoidal : public Integration {
public:
    using Integration::Integration;

    /**@brief Calcul de l'intégrale
     *
     * En 1D, il s'agit de la valeur moyenne des extrémités de chaque cellule.
     * En 2D et 3D, évalue la fonction à chaque sommet de cellule et multiplie par le jacobien @ref Grid::Jacobian. Il y a donc
     * 4 évaluations en 2D et 8 en 3D. Multiplie ensuite la somme par la taille de chaque cellule.
     * @return Intégrale de @ref func_ sur le domaine @ref grid_ sous forme de @ref Point
     */
    Point Integrate() const override;
};
/**
 * @brief classe qui permet l'intégration avec la méthode de Cavalieri-Simpson
 */
class Simpson : public Integration {
public:
    using Integration::Integration;

    /**@brief Calcul de l'intégrale
     *
     * Utilise la règle de Simpson composite (1-4-2-4-...-1) dans chaque dimension, avec en poids
     * pour chaque point sa position dans la grille. Si le point est au bord du domaine le poids vaut 1, si il est pair il vaut 4 sinon 2.
     * Multiplie aussi par le jacobien #Grid::Jacobian puis par la taille de chaque cellule, divisée par un facteur en dépendant de la dimension (3 en 1D, 9 en 2D et 27 en 3D).
     *
     * @return Intégrale de @ref func_ sur le domaine @ref grid_ sous forme de @ref Point
     */
    Point Integrate() const override;
};

#endif //PCSC_INTEGRATION_H_
