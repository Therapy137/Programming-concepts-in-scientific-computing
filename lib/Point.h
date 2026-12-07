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
    std::vector<double> p_; ///< valeurs du point
public:
    double operator[](std::size_t i) const; ///< accès à l'élément d'incice i
    Point(std::initializer_list<double> values);
    /**@brief permet d'additionner deux vecteurs
     *
     * @param other autre point
     * @return la somme des deux points
     */
    Point operator+(const Point &other) const;

    /**@brief permet la soustraction entre deux vecteurs
     *
     * @param other autre point
     * @return la différence entre chaque coordonnée
     */
    Point operator-(const Point &other) const;

    /**@brief multiplie chaque valeur par un scalaire
     *
     * @param scalar valeur a multiplier
     * @return p*scalar
     */
    Point operator*(double scalar) const;
    std::size_t Dimension() const; ///< retourne la dimension du point
};
std::ostream& operator<<(std::ostream &os, const Point &pt);
#endif //PCSC_POINT_H_
