#include "matrice.hpp"
#include <cassert>
#include <ostream>
#include <stdexcept>

Matrice::Matrice(int lignes, int colonnes) : nb_colonnes(colonnes), nb_lignes(lignes)
{
    nb_elements = nb_colonnes * nb_lignes;
    data.resize(nb_elements);
}

int &Matrice::operator()(const int i, const int j)
{
    if (i >= nb_lignes || j >= nb_colonnes)
        throw std::invalid_argument("Indices hors limites");
    return (this->data[nb_colonnes * i + j]);
}

int Matrice::operator()(const int i, const int j) const
{
    if (i >= nb_lignes || j >= nb_colonnes)
        throw std::invalid_argument("Indices hors limites");
    return (this->data[nb_colonnes * i + j]);
}

Matrice Matrice::operator=(const Matrice &a)
{

    if (this->nb_lignes != a.nb_lignes || this->nb_colonnes != a.nb_colonnes || this->nb_elements != a.nb_elements)
        throw std::invalid_argument("La matrice résultante n'a pas le même nombre d'éléments !");
    for (int i = 0; i < a.nb_lignes; i++)
    {
        for (int j = 0; j < a.nb_colonnes; j++)
        {
            (*this)(i, j) = a(i, j);
        }
    }

    return (*this);
}

Matrice operator+(const Matrice &a, const Matrice &b)
{
    if ((a.nb_elements != b.nb_elements) || (a.nb_lignes != b.nb_lignes) || (a.nb_colonnes != b.nb_colonnes))
        throw std::invalid_argument("Les 2 matrices doivent avoir le même nombre d'éléments");
    Matrice c{a.nb_lignes, a.nb_colonnes};
    for (int i = 0; i < a.nb_elements; i++)
    {
        c.data[i] = a.data[i] + b.data[i];
    }
    if (c.nb_elements != a.nb_elements || c.get_colonnes() != a.get_colonnes() || c.get_lignes() != a.get_lignes())
        throw std::invalid_argument("La matrice résultante n'a pas le même nombre d'élements");

    return c;
}

Matrice operator*(Matrice &a, Matrice &b)
{
    Matrice c{a.nb_lignes, b.nb_colonnes};
    if ((a.nb_elements != b.nb_elements) || (a.nb_lignes != b.nb_lignes) || (a.nb_colonnes != b.nb_colonnes))
        throw std::invalid_argument("Les 2 matrices doivent avoir le même nombre d'éléments");
    for (int i = 0; i < c.nb_lignes; i++)
    {
        for (int j = 0; j < c.nb_colonnes; j++)
        {
            for (int k = 0; k < a.nb_colonnes; k++)
                c(i, j) += a(i, k) * b(k, j);
        }
    }

    return c;
}

Matrice operator*(int a, Matrice &b)
{
    for (auto &element : b.data)
    {
        element *= a;
    }
    return b;
}

Matrice operator*(Matrice &b, int a)
{
    return a * b;
}

Matrice Matrice::transposition()
{

    Matrice m{nb_colonnes, nb_lignes};
    for (int i = 0; i < nb_lignes; i++)
    {
        for (int j = 0; j < nb_colonnes; j++)
        {
            m(j, i) = (*this)(i, j);
        }
    }
    return m;
}

void Matrice::affichage() const
{
    if (data.size() != nb_elements)
        throw std::invalid_argument("Le tableau n'est pas complètement rempli !");
    for (int i = 0; i < nb_lignes; i++)
    {

        for (int j = 0; j < nb_colonnes; j++)
        {
            std::cout << (*this)(i, j);
            std::cout << " ";
        }
        std::cout << std::endl;
    }
    std::cout << std::endl;
}

int Matrice::get_lignes() const
{
    return (*this).nb_lignes;
}

int Matrice::get_colonnes() const
{
    return (*this).nb_colonnes;
}

std::ostream &operator<<(std::ostream &s, const Matrice &m)
{
    for (int i = 0; i < m.nb_lignes; i++)
    {
        for (int j = 0; j < m.nb_colonnes; j++)
        {
            s << m(i, j);
            s << " ";
        }
        s << std::endl;
    }
    s << std::endl;
    return s;
}
