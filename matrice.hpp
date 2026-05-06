#ifndef MATRICE_HPP
#define MATRICE_HPP

#include <iostream>
#include <vector>

class Matrice
{
public:
    Matrice(int lignes, int colonnes);
    friend Matrice operator+(const Matrice &a, const Matrice &b);
    friend Matrice operator*(Matrice &a, Matrice &b);
    friend Matrice operator*(int a, Matrice &b);
    Matrice transposition();
    friend Matrice operator*(Matrice &b, int a);
    Matrice operator=(const Matrice &a);
    void affichage() const;
    int &operator()(const int i, const int j);
    friend std::ostream &operator<<(std::ostream &s, const Matrice &m);
    int operator()(const int i, const int j) const;
    int get_lignes() const;
    int get_colonnes() const;

private:
    int nb_colonnes = 0;
    int nb_lignes = 0;
    std::vector<int> data{};
    int nb_elements = 0;
};

void test_addition();
void test_multiplication_entier();
void test_multiplication_matrice();
void test_affichage();
void test_transposition();

#endif