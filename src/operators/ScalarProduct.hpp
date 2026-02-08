#ifndef SCALAR_PRODUCT_HPP
#define SCALAR_PRODUCT_HPP
#include <array>
/*
Computes a scalar product of two fields for each basis function over the element.
*/
template<template<int, int, int> class IMAGE, int SHAPE, int DIMENSION, int DEGREE>
std::array<std::array<double, DIMENSION + 1>, DIMENSION + 1> scalarProduct(const IMAGE<SHAPE, DIMENSION, DEGREE>& v1, const IMAGE<SHAPE, DIMENSION, DEGREE>& v2);

#endif // SCALAR_PRODUCT_HPP