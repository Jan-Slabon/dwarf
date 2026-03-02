#ifndef ELEMENT_HPP
#define ELEMENT_HPP

#include "mesh/Simplex.hpp"
/*
A simple wrapper around a simplex of given degree.
Might be extended in the future to include additional properties or methods.
*/
template<int DIMENSION, int DEGREE>
class Element {
public:
    Simplex<DIMENSION> simplex;
    Element() {}
    Element(const Simplex<DIMENSION>& simplex) : simplex(simplex) {}
};

#endif // ELEMENT_HPP