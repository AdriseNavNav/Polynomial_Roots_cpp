/* Description */

/* Libraries */

#include <iostream>
#include <vector>
#include <string>
#include <cmath>
#include "complexOperations.h"
#include "polynomialRoot.h"

/* Macros definition */

/* Global variables */

/* Constants */

/* Functions */

int gradeAsignment()
{
    int grade;
    std::cout << "Introduce el grado del polinomio: ";
    std::cin >> grade;
    return grade;
}

std::vector<double> polynomialAsignment(int grade)
{
    std::vector<double> polynomial(grade + 1);

    std::cout << "Introduce los coeficientes del polinomio." << std::endl;

    for (int i = 0; i <= grade; i++)
    {
        if (i == 0)
            std::cout << "Término independiente: ";
        else if (i == 1)
            std::cout << "Término lineal: ";
        else if (i == 2)
            std::cout << "Término cuadrático: ";
        else
            std::cout << "Término de grado " << i << ": ";
        std::cin >> polynomial[i];
    }

    while (polynomial[grade] == 0)
    {
        std::cout << "El término de grado " << grade << " no puede ser cero. Introduce un nuevo valor: ";
        std::cin >> polynomial[grade];
    }
    return polynomial;
}

std::string polynomialToString(const std::vector<double> &polynomial, const int grade)
{
    std::string polynomialString = "";
    for (int i = 0; i <= grade; i++)
    {
        if (i == 0)
        {
            if (polynomial[i] > 0)
                polynomialString += " + " + std::to_string(polynomial[i]);
            else if (polynomial[i] < 0)
                polynomialString += " - " + std::to_string(-polynomial[i]);
            continue;
        }

        if (i == 1)
        {
            if (polynomial[i] == 1)
                polynomialString = " + x" + polynomialString;
            else if (polynomial[i] == -1)
                polynomialString = " - x" + polynomialString;
            else if (polynomial[i] > 0)
                polynomialString = " + " + std::to_string(polynomial[i]) + "x" + polynomialString;
            else if (polynomial[i] < 0)
                polynomialString = " - " + std::to_string(-polynomial[i]) + "x" + polynomialString;
            continue;
        }

        if (polynomial[i] == 1)
            polynomialString = " + x^" + std::to_string(i) + polynomialString;
        else if (polynomial[i] == -1)
            polynomialString = " - x^" + std::to_string(i) + polynomialString;
        else if (polynomial[i] > 0)
            polynomialString = " + " + std::to_string(polynomial[i]) + "x^" + std::to_string(i) + polynomialString;
        else if (polynomial[i] < 0)
            polynomialString = " - " + std::to_string(-polynomial[i]) + "x^" + std::to_string(i) + polynomialString;
    }

    return polynomialString.empty() ? "0" : polynomialString;
}

std::vector<double> derivatePolynomialOperation(const std::vector<double> &polynomial, const int grade)
{
    std::vector<double> derivatePolynomial(grade);

    for (int i = 0; i < grade; i++)
    {
        derivatePolynomial[i] = polynomial[i + 1] * (i + 1);
    }
    return derivatePolynomial;
}

Complex evaluatePolynomial(const std::vector<double> &polynomial, const int grade, Complex z)
{
    Complex result = {0, 0, false};

    for (int i = 0; i <= grade; i++)
    {
        result = addC(result, mulC({polynomial[i], 0, false}, intPowC(z, i)));
    }

    return result;
}

Complex quadraticFormula(const double a, const double b, const double c)
{
    Complex result;
    double discriminant = b * b - 4 * a * c;
    if (discriminant >= 0)
    {
        result.real = (-b + sqrt(discriminant)) / (2 * a);
        result.img = 0;
        result.none = false;
    }
    else
    {
        result.real = -b / (2 * a);
        result.img = sqrt(-discriminant) / (2 * a);
        result.none = false;
    }
    return result;
}

Complex newtonRaphson(const std::vector<double> &polynomial, const int grade, Complex initialGuess)
{
    Complex z = initialGuess;                                                                // Valor inicial para el método de Newton-Raphson
    std::vector<double> derivatePolynomial = derivatePolynomialOperation(polynomial, grade); // Derivada del polinomio

    for (int i = 0; i < 1000; i++)
    {
        Complex f = evaluatePolynomial(polynomial, grade, z);              // Evaluar el polinomio en el punto actual
        Complex df = evaluatePolynomial(derivatePolynomial, grade - 1, z); // Evaluar la derivada del polinomio en el punto actual

        if (df.real == 0 && df.img == 0)
        {
            z = addC(mulC(z, {1.1, 1.2, false}), {0.1, 0.1, false}); // Modifica el valor de la seed si df es cero
            continue;                                                // Evita división por cero
        }

        z = difC(z, divC(f, df)); // Formula de Newton-Raphson

        if (moduleC(f) < precisionDefault) // Si el valor de f(z) es suficientemente pequeño, se considera que se ha encontrado una raíz
            return z;                      // Retorna la raíz encontrada
    }

    return z; // Retorna la última aproximación si no se encuentra una raíz
}

Complex onePolynomialRoot(const std::vector<double> &polynomial, const int grade, Complex initialGuess)
{
    if (grade == 1)
    {
        return {-polynomial[0] / polynomial[1], 0, false};
    }
    else if (grade == 2)
    {
        return quadraticFormula(polynomial[2], polynomial[1], polynomial[0]);
    }
    else
    {
        return newtonRaphson(polynomial, grade, initialGuess);
    }
}

std::vector<double> realPolynomialDivision(const std::vector<double> &polynomial, const int grade, const double root)
{
    std::vector<double> result(grade);
    result[grade - 1] = polynomial[grade]; // El primer coeficiente es el mismo
    for (int i = grade - 2; i >= 0; i--)
    {
        result[i] = result[i + 1] * root + polynomial[i + 1];
    }
    return result; // Retorna el polinomio resultante de la división
}

std::vector<double> complexPolynomialDivision(const std::vector<double> &polynomial, const int grade, const Complex root)
{
    std::vector<double> result(grade - 1);
    std::vector<double> currentPolynomial = polynomial;

    for (int i = grade - 2; i >= 0; i--)
    {
        result[i] = currentPolynomial[i + 2];
        currentPolynomial[i + 1] += 2 * root.real * result[i];
        currentPolynomial[i] -= (root.real * root.real + root.img * root.img) * result[i];
    }

    return result; // Retorna el polinomio resultante de la división
}

std::vector<Complex> findAllPolynomialRoots(const std::vector<double> &polynomial, int grade)
{
    std::vector<Complex> roots;
    std::vector<double> currentPolynomial = polynomial;

    while (grade > 0)
    {
        if (grade == 1)
        {
            roots.push_back(onePolynomialRoot(currentPolynomial, grade));
            grade--;
        }
        else
        {
            Complex root = onePolynomialRoot(currentPolynomial, grade);

            if (std::abs(root.img) < precisionDefault)
            {
                roots.push_back({root.real, 0, false});
                currentPolynomial = realPolynomialDivision(currentPolynomial, grade, root.real);
                grade--;
            }
            else
            {
                roots.push_back(root);
                roots.push_back({root.real, -root.img, false});
                currentPolynomial = complexPolynomialDivision(currentPolynomial, grade, root);
                grade -= 2;
            }
        }
    }

    return roots; // Retorna todas las raíces encontradas
}