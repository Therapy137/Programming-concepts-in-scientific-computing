#ifndef PCSC_POINT_H_
#define PCSC_POINT_H_
#include <initializer_list>
#include <iostream>
#include <vector>

/**
 * @brief Une classe qui permet de calculer en plusieurs dimensions
 *
 * Permet de faire des calculs avec des vecteurs de doubles, comme +, - ou la multiplication par un scalaire.
 * Un point est sans surprise un vecteur dans une certaine dimension
 */
class Point {
private:
    std::vector<double> p_; ///< Valeurs du point
public:
    double operator[](std::size_t i) const; ///< Accès à l'élément d'incice i
    /** @brief Initialise le vecteur
     *
     * @param values Vecteur de valeurs {x,y,z}
     * @return Valeur à cet indice
     */
    Point(std::initializer_list<double> values);
    /**@brief Permet d'additionner deux vecteurs
     *
     * @param other Autre #Point
     * @return Somme des deux points, terme par terme
     */
    Point operator+(const Point &other) const;

    /**@brief Permet la soustraction entre deux vecteurs
     *
     * @param other Autre point
     * @return Différence entre chaque terme
     */
    Point operator-(const Point &other) const;

    /**@brief Multiplie chaque valeur par un scalaire
     *
     * @param scalar Valeur a multiplier
     * @return P*scalar
     */
    Point operator*(double scalar) const;
    std::size_t Dimension() const; ///< Retourne la dimension du point
};
std::ostream& operator<<(std::ostream &os, const Point &pt);
#endif //PCSC_POINT_H_
