#ifndef PCSC_GRID_H_
#define PCSC_GRID_H_
#include <vector>
#include <initializer_list>
#include <cstddef>
#include "Point.h"

/**
 * @brief Grid est une classe qui définit un domaine "rectangulaire", qui correspond au produit
 * cartésien d'intervalles de R.
 *
 * Grid est défini comme un domaine avec une valeur minimale, une valeur maximale et un nombre
 * de sous-divisions dans chaque dimension.
 */

class Grid {
protected:
    std::size_t nx_, ny_, nz_; ///< nombre de sous-divisions dans chaque dimension.
    double xmin_, xmax_, ymin_, ymax_, zmin_, zmax_; ///< Valeurs minimales / maximales dans chaque dimension
    std::size_t dim_; ///< dimension du domaine, de 1 à 3
    std::vector<Point> points_; ///< vecteur stockant les coordonnées de chaque point

public:
    /**
     *
     * @param bounds bords des intervalles, par ex en 2D [0,20] X [-5, 10] : {0, 20, -5, 10}
     * @param N nombre de sous-divisions par intervalle
     *
     *Initialise un domaine de dimension de la longueur de @ref N et initialise la valeur min/max du domaine dans chaque dimension.
     *Crée aussi la grille et crée le vecteur @ref points_ .
     */
    Grid(std::vector<double> bounds, std::vector<std::size_t> N);
    /**
     * @param p Point p
     *
     * calcule le jacobien au point p, dans le cas d'une grille rectangulaire vaut juste 1
     */
    virtual double Jacobian(const Point &p) const;
    virtual ~Grid() = default;
    /**
     * @brief Initialise les points en fonction de @ref xmin_, @ref xmax_, @ref nx_, @ref ymin_, ...
     *
     * Itère sur chaque dimension du domaine.
     */
    virtual void BuildGrid();

    /**
     *@brief récupère les coordonnées d'un sommet de la grille
     *
     * Ne nécessite pas de donner les 3 coordonnées si le domaine est en 1D ou 2D.
     *
     * @param i coordonnée en x
     * @param j coordonnée en y
     * @param k coordonnée en z
     *
     * @return Le point de coordonnées (x_i, y_i, z_i)
     */
    Point GetPoint(std::size_t i, std::size_t j = 0, std::size_t k = 0) const;

    /**
     * @brief calcule le centre d'une cellule
     *
     * Le centre est obtenu en décalant le point d'un demi-intervalle (0.5 * h) par rapport au sommet inférieur
     * @param i coordonnée en x
     * @param j coordonnée en y
     * @param k coordonnée en z
     * @return Le point au dessus de l'indice dans chaque dimension
     */
    virtual Point GetCellCenter(std::size_t i, std::size_t j, std::size_t k) const;
    std::size_t GetNx() const; ///< retourne @ref nx_
    std::size_t GetNy() const; ///< retourne @ref ny_
    std::size_t GetNz() const; ///< retourne @ref nz_
    std::size_t GetDimension() const; ///< retourne @ref dim_
    /**
     *@brief Calcule la taille d'une cellule
     *
     *
     * @return La taille d'une cellule, soit la longueur, l'aire ou le volume en fonction de la dimension
     */
    double GetCellMeasure() const;
};

/**
 * @brief Une sous-classe de @ref Grid qui représente une boule en 2D ou 3D plutôt qu'un domaine rectangulaire
 *
 * Fonctionne globalement comme @ref Grid, sauf que le domaine est un rectangle avec en première coordonnée r, en deuxième
 * theta et en troisième phi. Il faut donc faire un changement de coordonnées, ce qui explique la présence d'un jacobien.
 * Cette classe est implémentée en 2 ou 3 dimensions.
 */
class Circle : public Grid {
private:
    double radius_; ///< rayon du domaine
    std::vector<double> center_; ///< centre du domaine

public:
    /**
     * @brief Crée une Boule de centre @ref coords, de rayon @ref r et de sous-divisions @ref N
     *
     * Les points vont : dans la première dimension de 0 à @ref radius_, dans la deuxième de 0 à 2*pi. Dans le cas d'une
     * 3ème dimension, ils vont de 0 à pi. Il s'agit donc d'une @ref Grid avec comme dimensions [0, r] X [0, 2pi] X [0, pi]
     * @param coords coordonnées du centre
     * @param N Nombre de sous-divisions dans chaque direction
     * @param r Rayon de la boule
     */
    Circle(std::vector<double> coords, std::vector<size_t> N, double r);

    /**
     *@brief Calcule la coordonnée du centre de la cellule d'indice i,j,k
     *
     * Le centre est obtenu en décalant le point d'un demi-intervalle (0.5 * h) par rapport au sommet inférieur
     *
     * @param i coordonnée en x
     * @param j coordonnée en y
     * @param k coordonnée en z
     * @return La coodonnée du milieu de la cellule
     */
    Point GetCellCenter(std::size_t i, std::size_t j, std::size_t k) const override;

    /**@brief Calcule le jacobien au point p
     *
     * En 2D, le jacobien vaut r et en 3D il vaut r^2 sin(theta)
     *
     * @param p Point p
     * @return la valeur du jacobien au point p
     */
    double Jacobian(const Point &p) const override;
    void BuildGrid() override; ///< construit la grille comme décrit dans le constructeur #Circle
};


#endif //PCSC_GRID_H_
