#include "poly.h"

// Helper adder function 
void polynomial::add_term(const std::pair<power, coeff> &pairs) {

    for (auto &pair : terms) {
        // Checking for like terms (same powers)
        if (pair.first == pairs.first) {
            // adding the coefficients of like terms
            pair.second += pairs.second; 
            return;
        }
    }
    // If no like terms, add new term to vector
    terms.push_back(pairs);
}

// Constructor
polynomial::polynomial() {
    // Create polynomial object that is the number 0 ({power, coefficient})
    terms.push_back({0,0});
}

// Copy Constructor (from an existing polynomial object)
polynomial::polynomial(const polynomial &other) {
    terms = other.terms;
}

// Print the polynomial (Used for debugging)
void polynomial::print() const {
    for (const auto &term : terms) {
        std::cout << term.second << "x^" << term.first << " ";
    }
    std::cout << std::endl;
}

// Assignment Operator (Deep Copy from current polynomial)
polynomial &polynomial::operator=(const polynomial &other) {
    if (this != &other) {
        terms = other.terms;
    }
    return *this;
}

// Overload Addition Operator (poly(*this) + poly)
polynomial polynomial::operator+(const polynomial &other) const {
    
    // New Polynomial to hold the new poly after the addition
    polynomial result;

    // Add all terms from the first polynomial
    for (auto &pair : terms) {
        result.add_term(pair);
    }
    // Add all terms from the second polynomial
    for (auto &other_pair : other.terms) {
        result.add_term(other_pair);
    }
    return result;
}

// (poly + int)
polynomial polynomial::operator+(int constant) const {
    
    polynomial result;

    // Add all terms from the first polynomial
    for (auto &pair : terms) {
        result.add_term(pair);
    }
    // Add constant to the matching coefficients with a power of 0 (constants)
    result.add_term({0, constant});

    return result;
}

// (int + poly)
polynomial operator+(int constant, const polynomial &poly) {
   
    return poly + constant;
}

// Overload Multiplication Operator
polynomial polynomial::operator*(const polynomial &other) const {
    
    // New Polynomial to hold the new poly after the multiplication
    polynomial result;

    // Multiply each term in the first polynomial with each term in the second polynomial
    for (auto &og_pair : terms) {
        for (auto &other_pair : other.terms) {
            power new_power = og_pair.first + other_pair.first;     // Powers get added when multiplied
            coeff new_coeff = og_pair.second * other_pair.second;   // Coefficients get multiplied when multiplied
            // Add new terms to the result polynomial
            result.add_term({new_power, new_coeff});
        }
    }

    return result;
}
// (poly * int)
polynomial polynomial::operator*(int constant) const {

    // New Polynomial to hold the new poly after the multiplication
    polynomial result;

    // Multiply each term in the polynomial with the constant
    for (auto &pair : terms) {
        power new_power = pair.first;               // Power remains the same when multiplied by a constant
        coeff new_coeff = pair.second * constant;   // Coefficient gets multiplied by the constant
        // Add new terms to the result polynomial
        result.add_term({new_power, new_coeff});
    }

    return result;
}

// (int * poly)
polynomial operator*(int constant, const polynomial &poly) {
    return poly * constant;
}

// Overload Modulo Operator (poly % poly)
polynomial polynomial::operator%(const polynomial &other) const {
    
    polynomial remainder = *this;
    polynomial divisor = other;

    // Sort the divisor using the conical form
    auto divisor_sort = divisor.canonical_form();
    
    // Check for zero polynomial as the divisor
    if ((divisor_sort.size() == 1 && divisor_sort[0].second == 0)) {
        return remainder;
    }

    // Get leading degree and coefficient of divisor
    power divisor_degree = divisor_sort[0].first;
    coeff divisor_leadcoeff = divisor_sort[0].second;

    while (true) {

        // Get degree and leading coeff of remainder
        auto remainder_sort = remainder.canonical_form();
        power remainder_degree = remainder_sort[0].first;
        coeff remainder_leadcoeff = remainder_sort[0].second;

        // IF remainder degree is larger then original poly is the result
        if (remainder_degree < divisor_degree) {
            break;
        }

        // Calculate the degree and coeff needed to cancel the leading term (long division)
        power degree_diff = remainder_degree - divisor_degree;
        coeff coeff_quotient = remainder_leadcoeff / divisor_leadcoeff;

        // Get term that will be subtracted from the divisor
        polynomial temp_product;
        temp_product.terms.clear();

        // Update the power and coeff for each term in the divisor
        for (auto &pair : divisor_sort) {
            power new_power = pair.first + degree_diff;
            coeff new_coeff = pair.second * coeff_quotient;
            temp_product.terms.push_back({new_power, new_coeff});
        }

        // Subtract the temp_product from the remainder
        for (auto &pair : temp_product.terms) {
            remainder.add_term({pair.first, -pair.second});
        }
    }

    return remainder;
}


// Getting the Degree of the Polynomial (largest power)
size_t polynomial::find_degree_of() {
    auto canonical_poly = this->canonical_form();
    return canonical_poly[0].first;
}

// Getting the Canonical Form of the Polynomial
std::vector<std::pair<power, coeff>> polynomial::canonical_form() const{
    
    // New vector to hold the sorted polynomial
    std::vector<std::pair<power, coeff>> canonical_poly;

    // Remove all zero coefficient terms
    for (auto &pair : terms) {
        if (pair.second != 0) {
            canonical_poly.push_back(pair);
        }
    }

    // Account for the zero polynomial [{0,0}]
    if (canonical_poly.empty()) {
        canonical_poly.push_back({0, 0});
    }

    // Sort the polynomial in with the largest power first (using lamba)
    // Lambda Template: : [capture-list](parameter-list){function-body}
    std::sort(canonical_poly.begin(), canonical_poly.end(),
              [](auto &term_a, auto &term_b) {return term_a.first > term_b.first;});

    return canonical_poly;
}
