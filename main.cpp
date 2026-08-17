#include <iostream>
#include <utility>
#include <vector>

#include "poly.h"

void displayPolynomial(
    const std::string& label,
    const polynomial& poly)
{
    std::cout << label;

    auto terms = poly.canonical_form();

    bool first = true;

    for (const auto& term : terms)
    {
        power exponent = term.first;
        coeff coefficient = term.second;

        if (!first && coefficient >= 0)
        {
            std::cout << " + ";
        }
        else if (coefficient < 0)
        {
            std::cout << " - ";
            coefficient = -coefficient;
        }

        if (exponent == 0)
        {
            std::cout << coefficient;
        }
        else
        {
            if (coefficient != 1)
            {
                std::cout << coefficient;
            }

            std::cout << "x";

            if (exponent != 1)
            {
                std::cout << "^" << exponent;
            }
        }

        first = false;
    }

    std::cout << "\n";
}

int main()
{
    std::cout << "=====================================\n";
    std::cout << "     C++ Polynomial Arithmetic Demo\n";
    std::cout << "=====================================\n\n";

    // p(x) = x^2 + 2x + 1
    std::vector<std::pair<power, coeff>> pTerms = {
        {2, 1},
        {1, 2},
        {0, 1}
    };

    // q(x) = x + 1
    std::vector<std::pair<power, coeff>> qTerms = {
        {1, 1},
        {0, 1}
    };

    polynomial p(pTerms.begin(), pTerms.end());
    polynomial q(qTerms.begin(), qTerms.end());

    std::cout << "Original polynomials\n";
    std::cout << "--------------------\n";

    displayPolynomial("p(x) = ", p);
    displayPolynomial("q(x) = ", q);

    // -------------------------------------------------
    // Addition
    // -------------------------------------------------

    polynomial sum = p + q;

    std::cout << "\nAddition\n";
    std::cout << "--------\n";

    displayPolynomial("p(x) + q(x) = ", sum);

    // -------------------------------------------------
    // Constant addition
    // -------------------------------------------------

    polynomial plusConstant = p + 5;

    std::cout << "\nConstant addition\n";
    std::cout << "-----------------\n";

    displayPolynomial("p(x) + 5 = ", plusConstant);

    // -------------------------------------------------
    // Multiplication
    // -------------------------------------------------

    polynomial product = p * q;

    std::cout << "\nMultiplication\n";
    std::cout << "--------------\n";

    displayPolynomial("p(x) * q(x) = ", product);

    // -------------------------------------------------
    // Constant multiplication
    // -------------------------------------------------

    polynomial scaled = 3 * p;

    std::cout << "\nScalar multiplication\n";
    std::cout << "---------------------\n";

    displayPolynomial("3 * p(x) = ", scaled);

    // -------------------------------------------------
    // Polynomial remainder
    // -------------------------------------------------

    polynomial remainder = p % q;

    std::cout << "\nPolynomial remainder\n";
    std::cout << "--------------------\n";

    displayPolynomial("p(x) % q(x) = ", remainder);

    // -------------------------------------------------
    // Degree
    // -------------------------------------------------

    std::cout << "\nPolynomial degree\n";
    std::cout << "-----------------\n";

    std::cout << "Degree of p(x): "
              << p.find_degree_of()
              << "\n";

    // -------------------------------------------------
    // Copy behavior
    // -------------------------------------------------

    std::cout << "\nCopy constructor\n";
    std::cout << "----------------\n";

    polynomial copiedPolynomial(p);

    displayPolynomial("Copied polynomial = ",
                      copiedPolynomial);

    return 0;
}
