#ifndef IMAGE_HPP
#define IMAGE_HPP

#include "Element.hpp"
#include <array>

/*
A prototype class representing an image (field) over a given element.
*/
template<typename SHAPE, int DIMENSION = 2, int DEGREE = 1>
class Image {
public:
    Element<DIMENSION, DEGREE> element;
    /*
    Represents the transformation of all basis functions over the element.
    */
    std::array<SHAPE, DIMENSION + 1> value;
    Image(const Element<DIMENSION, DEGREE>& underlying, const std::array<SHAPE, DIMENSION + 1>& shape)
        : element(underlying), value(shape) {}
};
/*
Represents a scalar field over the element.
*/
template<int FIELD_DIMENSION = 1, int DIMENSION = 2, int DEGREE = 1>
class ScalarField : public Image<double, DIMENSION, DEGREE> {
public:
    ScalarField(const Element<DIMENSION, DEGREE>& underlying, const std::array<double, DIMENSION + 1>& value)
        : Image<double, DIMENSION, DEGREE>(underlying, value) {}
};
/*
Represents a vector field over the element.
*/
template<int FIELD_DIMENSION, int DIMENSION = 2, int DEGREE = 1>
class VectorField : public Image<std::array<double, FIELD_DIMENSION>, DIMENSION, DEGREE> {
public:
    VectorField(const Element<DIMENSION, DEGREE>& underlying, const std::array<std::array<double, FIELD_DIMENSION>, DIMENSION + 1>& value)
        : Image<std::array<double, FIELD_DIMENSION>, DIMENSION, DEGREE>(underlying, value) {}
};
/*
Represents a tensor field over the element.
Tensors are assumed to be square matrices of size DIMENSION x DIMENSION.
*/
template<int FIELD_DIMENSION, int DIMENSION = 2, int DEGREE = 1>
class TensorField : public Image<std::array<std::array<double, FIELD_DIMENSION>, FIELD_DIMENSION>, DIMENSION, DEGREE> {
public:
    TensorField(const Element<DIMENSION, DEGREE>& underlying, const std::array<std::array<std::array<double, FIELD_DIMENSION>, FIELD_DIMENSION>, DIMENSION + 1>& value)
        : Image<std::array<std::array<double, FIELD_DIMENSION>, FIELD_DIMENSION>, DIMENSION, DEGREE>(underlying, value) {}
};

#endif // IMAGE_HPP