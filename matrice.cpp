#include "matrice.hpp"
#include <cassert>
#include <ostream>

Matrice::Matrice(int lignes, int colonnes) : nb_colonnes(colonnes), nb_lignes(lignes)
{
    nb_elements = nb_colonnes * nb_lignes;
    data.resize(nb_elements);
}

int &Matrice::operator()(const int i, const int j)
{
    assert(i < nb_lignes && j < nb_colonnes && "Indices hors limites !");
    return (this->data[nb_colonnes * i + j]);
}

int Matrice::operator()(const int i, const int j) const
{
    assert(i < nb_lignes && j < nb_colonnes && "Indices hors limites !");
    return (this->data[nb_colonnes * i + j]);
}

Matrice operator+(const Matrice &a, const Matrice &b)
{
    Matrice c{a.nb_lignes, a.nb_colonnes};
    assert(a.nb_elements == b.nb_elements && "Les 2 matrices doivent avoir le même nombre d'éléments");
    assert(a.nb_lignes == b.nb_lignes && "Les 2 matrices doivent avoir le même nombre d'éléments");
    for (int i = 0; i < a.nb_elements; i++)
    {
        c.data[i] = a.data[i] + b.data[i];
    }

    return c;
}

Matrice operator*(Matrice &a, Matrice &b)
{
    Matrice c{a.nb_lignes, b.nb_colonnes};
    assert(a.nb_elements == b.nb_elements && "Les 2 matrices doivent avoir le même nombre d'éléments");
    assert(a.nb_lignes == b.nb_colonnes && "Les 2 matrices doivent avoir le même nombre d'éléments");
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
    assert(!this->data.empty() && "Le tableau est vide");
    assert(data.size() == nb_elements && "Le tableau n'est pas complètement rempli !");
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

void test_multiplication_entier()
{
    Matrice m1{2, 3};
    m1(0, 0) = 1;
    m1(0, 1) = 2;
    m1(0, 2) = 3;
    m1(1, 0) = 3;
    m1(1, 1) = 4;
    m1(1, 2) = 6;
    m1.affichage();

    Matrice resultat{2, 3};
    resultat(0, 0) = 2;
    resultat(0, 1) = 4;
    resultat(0, 2) = 6;
    resultat(1, 0) = 6;
    resultat(1, 1) = 8;
    resultat(1, 2) = 12;
    resultat.affichage();

    Matrice const multiplication{m1 * 2};

    assert(resultat.get_lignes() == multiplication.get_lignes() && "La multiplication par un entier n'est pas correcte.");
    assert(resultat.get_colonnes() == multiplication.get_colonnes() && "La multiplication par un entier n'est pas correcte.");
    for (int i{0}; i < multiplication.get_lignes(); ++i)
    {
        for (int j{0}; j < multiplication.get_colonnes(); ++j)
        {
            assert(resultat(i, j) == multiplication(i, j) && "La multiplication par un entier n'est pas correcte.");
        }
    }
}

void test_multiplication_matrice()
{
    Matrice m1{2, 3};
    m1(0, 0) = 1;
    m1(0, 1) = 2;
    m1(0, 2) = 3;
    m1(1, 0) = 3;
    m1(1, 1) = 4;
    m1(1, 2) = 6;
    m1.affichage();

    Matrice m2{3, 2};
    m2(0, 0) = 0;
    m2(0, 1) = 4;
    m2(1, 0) = 4;
    m2(1, 1) = -7;
    m2(2, 0) = 9;
    m2(2, 1) = 1;
    m2.affichage();

    Matrice resultat{2, 2};
    resultat(0, 0) = 35;
    resultat(0, 1) = -7;
    resultat(1, 0) = 70;
    resultat(1, 1) = -10;

    Matrice const multiplication{m1 * m2};
    multiplication.affichage();

    assert(resultat.get_lignes() == multiplication.get_lignes() && "La multiplication par une matrice n'est pas correcte.");
    assert(resultat.get_colonnes() == multiplication.get_colonnes() && "La multiplication par une matrice n'est pas correcte.");
    for (int i{0}; i < multiplication.get_lignes(); ++i)
    {
        for (int j{0}; j < multiplication.get_colonnes(); ++j)
        {
            assert(resultat(i, j) == multiplication(i, j) && "La multiplication par une matrice n'est pas correcte.");
        }
    }
}

void test_transposition()
{
    Matrice m1{2, 3};
    m1(0, 0) = 1;
    m1(0, 1) = 2;
    m1(0, 2) = 3;
    m1(1, 0) = 3;
    m1(1, 1) = 4;
    m1(1, 2) = 6;

    Matrice resultat{3, 2};
    resultat(0, 0) = 1;
    resultat(0, 1) = 3;
    resultat(1, 0) = 2;
    resultat(1, 1) = 4;
    resultat(2, 0) = 3;
    resultat(2, 1) = 6;

    Matrice const transposee{m1.transposition()};

    assert(resultat.get_lignes() == transposee.get_lignes() && "La transposition n'est pas correcte.");
    assert(resultat.get_colonnes() == transposee.get_colonnes() && "La transposition n'est pas correcte.");
    for (int i{0}; i < transposee.get_lignes(); ++i)
    {
        for (int j{0}; j < transposee.get_colonnes(); ++j)
        {
            assert(resultat(i, j) == transposee(i, j) && "La transposition n'est pas correcte.");
        }
    }
}

void test_affichage()
{
    Matrice m1{2, 2};
    m1(0, 0) = 1;
    m1(0, 1) = 2;
    m1(1, 0) = 3;
    m1(1, 1) = 3;

    Matrice m2{2, 2};
    m2(0, 0) = 0;
    m2(0, 1) = 4;
    m2(1, 0) = 4;
    m2(1, 1) = -7;

    std::cout << m1 << "\n";
    std::cout << m2 << "\n";
    std::cout << m1 + m2 << "\n";
    std::cout << (m1 + m2) + m2 << "\n";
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

void test_addition()
{
    Matrice m1{2, 3};
    m1(0, 0) = 1;
    m1(0, 1) = 2;
    m1(0, 2) = 3;
    m1(1, 0) = 3;
    m1(1, 1) = 4;
    m1(1, 2) = 6;
    m1.affichage();
    std::cout << std::endl;
    std::cout << "m1 a " << m1.get_lignes() << " lignes " << std::endl;

    Matrice m2{2, 3};
    m2(0, 0) = 0;
    m2(0, 1) = 4;
    m2(0, 2) = 9;
    m2(1, 0) = 4;
    m2(1, 1) = -7;
    m2(1, 2) = 1;

    m2.affichage();

    Matrice resultat{2, 3};
    resultat(0, 0) = 1;
    resultat(0, 1) = 6;
    resultat(0, 2) = 12;
    resultat(1, 0) = 7;
    resultat(1, 1) = -3;
    resultat(1, 2) = 7;

    Matrice const addition{m1 + m2};

    addition.affichage();

    assert(addition.get_lignes() == resultat.get_lignes() && "L'addition n'est pas correcte.");
    assert(addition.get_colonnes() == resultat.get_colonnes() && "L'addition n'est pas correcte.");
    for (int i{0}; i < (addition.get_lignes()); ++i)
    {
        for (int j{0}; j < (addition.get_colonnes()); ++j)
        {
            assert(resultat(i, j) == addition(i, j) && "L'addition n'est pas correcte.");
        }
    }
}
