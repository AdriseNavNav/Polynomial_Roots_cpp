#ifndef POLYNOMIAL_ROOT_H
#define POLYNOMIAL_ROOT_H

#include <vector>
#include "complexOperations.h"

int gradeAsignment();

std::vector<double> polynomialAsignment(int grade);

std::string polynomialToString(const std::vector<double> &polynomial, const int grade);

std::vector<double> derivatePolynomialOperation(const std::vector<double> &polynomial, const int grade);

Complex evaluatePolynomial(const std::vector<double> &polynomial, const int grade, Complex z);

Complex quadraticFormula(double a, double b, double c);

Complex newtonRaphson(const std::vector<double> &polynomial, const int grade, Complex initialGuess = {1, 1, false});

Complex onePolynomialRoot(const std::vector<double> &polynomial, const int grade, Complex initialGuess = {1, 1, false});

std::vector<double> realPolynomialDivision(const std::vector<double> &polynomial, const int grade, const double root);

std::vector<double> complexPolynomialDivision(const std::vector<double>& polynomial, const int grade, const Complex root);

std::vector<Complex> findAllPolynomialRoots(const std::vector<double> &polynomial, int grade);

#endif