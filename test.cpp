#include "matrice.hpp"
#include <stdexcept>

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

    Matrice multiplication{2, 3};

    try
    {
        multiplication = m1 * 2;
    }

    catch (const std::invalid_argument &e)
    {
        std::cerr << "Erreur : " << e.what() << "\n";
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

    Matrice multiplication{2, 2};

    try
    {
        multiplication = m1 * m2;
    }

    catch (const std::invalid_argument &e)
    {
        std::cerr << "Erreur : " << e.what() << "\n";
    }

    multiplication.affichage();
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

    Matrice transposee{3, 2};

    try
    {
        transposee = m1.transposition();
    }

    catch (const std::invalid_argument &e)
    {
        std::cerr << "Erreur : " << e.what() << "\n";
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

    Matrice addition{3, 3};

    try
    {
        addition = m1 + m2;
    }

    catch (const std::invalid_argument &e)
    {
        std::cerr << "Erreur : " << e.what() << "\n";
    }

    addition.affichage();
}
