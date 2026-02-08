#ifndef BILINEAR_FORM_HPP
#define BILINEAR_FORM_HPP

#include "function/Function.hpp"
#include "operators/ScalarProduct.hpp"
#include <assert.h>
/*
Bilinear form made representing <leftArgument, rightArgument>
We assume withount checking that both underlying functions are defined on the same mesh,
moreover that the order of elements is the same.
*/
template<template<int, int, int> class IMAGE, int DIMENSION, int OUT_DIMENSION, int DEGREE>
class BilinearForm {
    public:
    std::vector<std::vector<double>> assembledMatrix;
    BilinearForm( 
        Function<IMAGE, DIMENSION, OUT_DIMENSION, DEGREE> leftArgument,
        Function<IMAGE, DIMENSION, OUT_DIMENSION, DEGREE> rightArgument) 
        : leftArgument(leftArgument), rightArgument(rightArgument) {
            assert(leftArgument.baseDimension == rightArgument.baseDimension);
            assembledMatrix.resize(leftArgument.baseDimension, std::vector<double>(rightArgument.baseDimension, 0.0));
        }
    void multiply(){
        auto& leftElements = leftArgument.elements;
        auto& rightElements = rightArgument.elements;

        
        for (std::size_t i = 0; i < leftElements.size(); ++i) {
            const auto& leftValue = leftElements[i];
            const auto& rightValue = rightElements[i];
            //integrate(leftValue * rightValue over the element) for each basis function over element
            std::array<std::array<double, DIMENSION + 1>, DIMENSION + 1> result = scalarProduct(leftValue, rightValue);
            auto& simplex = leftValue.element.simplex;
            auto& globalIndices = simplex.globalIndices;
            for (size_t i = 0; i < globalIndices.size(); i++)
            {
                for(size_t j = 0; j < globalIndices.size(); j++)
                {
                    //TODO: Check for Dirichlet boundary conditions here and skip if necessary
                    int row = globalIndices[i];
                    int col = globalIndices[j];
                    double value = result[i][j];
                    assembledMatrix[row][col] += value;
                }
            }
            
        }
    }
    private:
        Function<IMAGE, DIMENSION, OUT_DIMENSION, DEGREE> leftArgument;
        Function<IMAGE, DIMENSION, OUT_DIMENSION, DEGREE> rightArgument;
};

#endif // BILINEAR_FORM_HPP