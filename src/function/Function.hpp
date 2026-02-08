#ifndef FUNCTION_HPP
#define FUNCTION_HPP

#include <vector>
#include <string>
#include "Element.hpp"
/*
Represents a mathematical function from IN_DIMENSION dimension to OUT_DIMENSION space.
IN_DIMENSION: Dimension of the underlying mesh elements.
OUT_DIMENSION: Dimension of the output space.
IMAGE: Represents transformation applied to the elements.
DEGREE: Polynomial degree of the function.
For the time being assumes the underlying elements are spanned over simplices of given dimension.
(e.g. intervals in 1D, triangles in 2D, tetrahedra in 3D)
*/
template<template<int, int, int> class IMAGE, int IN_DIMENSION, int OUT_DIMENSION, int DEGREE = 1>
class Function {
    private: 
        /*
        Creates a Function object with given underlying basis dimension.
        This class should be mainly created via transformation operator ().
        */
    Function(uint32_t baseDimension)
        : underlyingOutputDimension(baseDimension) {}
    public:
        std::vector<IMAGE<OUT_DIMENSION, IN_DIMENSION, DEGREE>> elements;
        uint32_t underlyingOutputDimension;
        uint32_t baseDimension;
        /*
        This constructor should be used only for initial creation of the Function object.
        */
        Function(std::vector<IMAGE<OUT_DIMENSION, IN_DIMENSION, DEGREE>> elems, uint32_t outputDimension, uint32_t baseDimension)
            : elements(elems), underlyingOutputDimension(outputDimension), baseDimension(baseDimension) {}
        /*
        Main functionality of the Function class.
        Enables transformation of the basis functions to a different output image space.
        Result then can be used with a definition of scalar product on this new image space to construct
        various operators (e.g. mass matrix, stiffness matrix, etc.)
        */
        template<template<int, int, int> class OUTPUT_IMAGE, int TRANSFORMED_IN_DIMENSION, int TRANSFORMED_OUT_DIMENSION, int TRANSFORMED_DEGREE>
        Function<OUTPUT_IMAGE, TRANSFORMED_IN_DIMENSION, TRANSFORMED_OUT_DIMENSION, TRANSFORMED_DEGREE> operator() (OUTPUT_IMAGE<TRANSFORMED_OUT_DIMENSION, TRANSFORMED_IN_DIMENSION, TRANSFORMED_DEGREE>(*transform)(const IMAGE<OUT_DIMENSION, IN_DIMENSION, DEGREE>&)) const {
            Function<OUTPUT_IMAGE, TRANSFORMED_IN_DIMENSION, TRANSFORMED_OUT_DIMENSION, TRANSFORMED_DEGREE> result{{}, baseDimension, underlyingOutputDimension};
            for (const auto& elem : elements) {
                result.elements.push_back(transform(elem));
            }
            return result;
        }
};

#endif // FUNCTION_HPP