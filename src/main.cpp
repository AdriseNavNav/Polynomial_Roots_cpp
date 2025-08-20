/* Description */

/* Libraries */

#include <iostream>
#include <vector>
#include "polynomialRoot.h"
#include "complexOperations.h"

/* Constants */

/* Main */

int main()
{

    int grade = gradeAsignment(); // Asignación del grado del polinomio

    std::vector<double> polynomial = polynomialAsignment(grade); // Asignación de los coeficientes del polinomio

    std::cout << "Polinomio: " << polynomialToString(polynomial, grade) << std::endl;

    std::vector<Complex> roots = findAllPolynomialRoots(polynomial, grade); // Encontrar todas las raíces del polinomio

    std::cout << "Raíces del polinomio:" << std::endl;

    for(int i = 0; i < grade; i++) {

        std::cout << "Raíz " << i + 1 << ": " << complexToString(roots[i]) << std::endl;

    }

    return 0;
}