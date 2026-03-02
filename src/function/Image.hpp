#ifndef IMAGE_HPP
#define IMAGE_HPP

#include "Element.hpp"
#include <array>


template<int DIMENSION, int DEGREE>
class ScalarFunction{
    public:
    Element<DIMENSION, DEGREE> element;
    std::array<double, 1> values;
    ScalarFunction(){};
    ScalarFunction(const Element<DIMENSION, DEGREE>& elem, std::array<double, 1> values) : element(elem), values(values) {}
    template<int OTHER_DIMENSION, int OTHER_DEGREE>
    double operator*(const ScalarFunction<OTHER_DIMENSION, OTHER_DEGREE>& rhs) const;
};
/*
A prototype class representing an image (field) over a given element.
*/
template<typename SHAPE, int DIMENSION = 2, int DEGREE = 1>
class Image {
public:
    /*
    Represents the transformation of all basis functions over the element.
    */
    std::array<SHAPE, DIMENSION + 1> value;
    virtual Element<DIMENSION, DEGREE> element() const = 0;
    Image(const std::array<SHAPE, DIMENSION + 1>& shape)
        : value(shape) {}
};
/*
Represents a scalar field over the element.
*/
template<int FIELD_DIMENSION = 1, int DIMENSION = 2, int DEGREE = 1>
class ScalarField : public Image<ScalarFunction<DIMENSION, DEGREE>, DIMENSION, DEGREE> {
public:
    ScalarField(const std::array<ScalarFunction<DIMENSION, DEGREE>, DIMENSION + 1>& value)
        : Image<ScalarFunction<DIMENSION, DEGREE>, DIMENSION, DEGREE>(value) {}
    Element<DIMENSION, DEGREE> element() const override {
        return this->value.at(0).element;
    }
};
/*
Represents a vector field over the element.
*/
template<int FIELD_DIMENSION, int DIMENSION = 2, int DEGREE = 1>
class VectorField : public Image<std::array<ScalarFunction<DIMENSION, DEGREE>, FIELD_DIMENSION>, DIMENSION, DEGREE> {
public:
    VectorField(const std::array<std::array<ScalarFunction<DIMENSION, DEGREE>, FIELD_DIMENSION>, DIMENSION + 1>& value)
        : Image<std::array<ScalarFunction<DIMENSION, DEGREE>, FIELD_DIMENSION>, DIMENSION, DEGREE>(value) {}

    Element<DIMENSION, DEGREE> element() const override {
        return this->value.at(0).at(0).element;
    }
};
/*
Represents a tensor field over the element.
Tensors are assumed to be square matrices of size DIMENSION x DIMENSION.
*/
template<int FIELD_DIMENSION, int DIMENSION = 2, int DEGREE = 1>
class TensorField : public Image<std::array<std::array<ScalarFunction<DIMENSION, DEGREE>, FIELD_DIMENSION>, FIELD_DIMENSION>, DIMENSION, DEGREE> {
public:
    TensorField(const std::array<std::array<std::array<ScalarFunction<DIMENSION, DEGREE>, FIELD_DIMENSION>, FIELD_DIMENSION>, DIMENSION + 1>& value)
        : Image<std::array<std::array<ScalarFunction<DIMENSION, DEGREE>, FIELD_DIMENSION>, FIELD_DIMENSION>, DIMENSION, DEGREE>(value) {}
    
    Element<DIMENSION, DEGREE> element() const override {
        return this->value.at(0).at(0).at(0).element;
    }
};

#endif // IMAGE_HPP