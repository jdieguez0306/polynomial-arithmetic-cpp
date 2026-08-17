# C++ Polynomial Arithmetic

A custom polynomial arithmetic library implemented in C++ that supports polynomial construction, canonicalization, addition, multiplication, scalar operations, and polynomial remainders through operator overloading.

The project demonstrates how mathematical objects can be modeled using C++ classes while providing an intuitive interface through overloaded operators.

## Features

* Polynomial representation using power/coefficient pairs
* Generic polynomial construction using iterators
* Polynomial addition
* Polynomial multiplication
* Scalar addition
* Scalar multiplication
* Polynomial remainder calculation
* Automatic combination of like terms
* Canonical polynomial representation
* Polynomial degree calculation
* Copy constructor
* Copy-assignment operator
* Friend operator functions
* STL-based sorting and storage

## Example

Polynomials can be manipulated using normal mathematical syntax:

```cpp
polynomial sum = p1 + p2;

polynomial product = p1 * p2;

polynomial shifted = p1 + 5;

polynomial scaled = 3 * p1;

polynomial remainder = p1 % p2;
```

## Internal Representation

Polynomial terms are stored using:

```cpp
std::vector<std::pair<power, coeff>>
```

Each pair contains:

```text
(power, coefficient)
```

For example:

```text
3x^4 + 2x^2 + 7
```

can be represented as:

```text
(4, 3)
(2, 2)
(0, 7)
```

## Canonical Form

The `canonical_form()` method returns polynomial terms ordered by descending power.

Terms with zero coefficients are removed, while the zero polynomial is represented as:

```text
(0, 0)
```

For example:

```text
x^2 + 7x^4 + 1
```

is represented canonically as:

```text
(4, 7)
(2, 1)
(0, 1)
```

## Operator Overloading

The class overloads several C++ operators to provide natural polynomial syntax.

### Addition

Supported operations include:

```cpp
polynomial + polynomial

polynomial + int

int + polynomial
```

### Multiplication

Supported operations include:

```cpp
polynomial * polynomial

polynomial * int

int * polynomial
```

### Polynomial Remainder

Polynomial long-division logic is used to compute:

```cpp
polynomial % polynomial
```

The resulting object contains the polynomial remainder.

## C++ Concepts Demonstrated

* Classes and encapsulation
* Constructors
* Copy constructors
* Copy assignment
* Operator overloading
* Friend functions
* Templates
* Iterators
* STL containers
* `std::vector`
* `std::pair`
* Lambda expressions
* `std::sort`
* Algorithm implementation
* Mathematical abstraction

## Project Structure

```text
polynomial-arithmetic-cpp/
│
├── README.md
├── main.cpp
├── poly.cpp
└── poly.h
```

## Build and Run

Compile using a C++17-compatible compiler:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp poly.cpp -o polynomial-demo
```

Run:

```bash
./polynomial-demo
```

## Skills

`C++` `Operator Overloading` `Algorithms` `STL` `Object-Oriented Programming` `Mathematical Computing`
