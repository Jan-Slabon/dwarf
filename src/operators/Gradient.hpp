#ifndef GRADIENT_HPP
#define GRADIENT_HPP

#include "function/Element.hpp"
#include "function/Image.hpp"
#include "mesh/Simplex.hpp"
#include <algorithm>

template<int DIMENSION, int DEGREE>
class Gradient {
private:
    // Simplex stores coordinates as std::array<std::array<double, 3>, DIMENSION + 1>
    static std::array<std::array<double, 3>, DIMENSION + 1> switchNode(const std::array<std::array<double, 3>, DIMENSION + 1>& _vertices, int nodeIndex) {
        std::array<std::array<double, 3>, DIMENSION + 1> vertices;
        for (int i = nodeIndex; i < DIMENSION + 1; ++i) {
            vertices[i - nodeIndex] = _vertices[i];
        }
        for(int i = 0; i < nodeIndex; ++i) {
            vertices[DIMENSION - nodeIndex + i] = _vertices[i];
        }
        return vertices;
    }
    static std::array<double, DIMENSION> calculateGradForNode(const std::array<std::array<double, 3>, DIMENSION + 1>& _vertices, int nodeIndex) {
        std::array<double, DIMENSION> grad;
        auto vertices = switchNode(_vertices, nodeIndex);
        if constexpr (DIMENSION == 1) {
            double L = vertices[1][0] - vertices[0][0];
            grad[0] = -1.0f / L;
        }
        else if constexpr (DIMENSION == 2) {
            // Double the signed area
            double det = (vertices[1][0] - vertices[0][0]) * (vertices[2][1] - vertices[0][1]) - 
                        (vertices[2][0] - vertices[0][0]) * (vertices[1][1] - vertices[0][1]);
            
            double invDet = 1.0f / det;
            grad[0] = (vertices[1][1] - vertices[2][1]) * invDet; // y1 - y2
            grad[1] = (vertices[2][0] - vertices[1][0]) * invDet; // x2 - x1
        }
        else if constexpr (DIMENSION == 3) {
            // Edge vectors of the face opposite to v0
            double ax = vertices[2][0] - vertices[1][0], ay = vertices[2][1] - vertices[1][1], az = vertices[2][2] - vertices[1][2];
            double bx = vertices[3][0] - vertices[1][0], by = vertices[3][1] - vertices[1][1], bz = vertices[3][2] - vertices[1][2];

            // Normal vector to the opposite face (cross product)
            double nx = ay * bz - az * by;
            double ny = az * bx - ax * bz;
            double nz = ax * by - ay * bx;

            // Triple product for 6x Volume (v1-v0) . normal
            double det = (vertices[1][0] - vertices[0][0]) * nx + 
                        (vertices[1][1] - vertices[0][1]) * ny + 
                        (vertices[1][2] - vertices[0][2]) * nz;

            double invDet = 1.0f / det;
            grad[0] = nx * invDet;
            grad[1] = ny * invDet;
            grad[2] = nz * invDet;
        }
        return grad;
    }
public:
    static VectorField<DIMENSION, DIMENSION, DEGREE - 1> apply(const ScalarField<1 ,DIMENSION, DEGREE>& scalarField) {
       Simplex<DIMENSION> simplex = scalarField.element().simplex;
       auto vertices = simplex.vertices;

       std::array<std::array<double, DIMENSION>, DIMENSION + 1> gradPerNode;

       for (int i = 0; i < DIMENSION + 1; ++i) {
           gradPerNode[i] = calculateGradForNode(vertices, i);
       }

        // underlying Element for the resulting field has degree (DEGREE - 1)
        Element<DIMENSION, DEGREE - 1> underlyingElement(scalarField.element().simplex);
        std::array<std::array<ScalarFunction<DIMENSION, DEGREE - 1>, DIMENSION>, DIMENSION + 1> gradPerNodeFunctions;
        std::transform(gradPerNode.begin(), gradPerNode.end(), gradPerNodeFunctions.begin(), [underlyingElement](const std::array<double, DIMENSION>& grad) {
            std::array<ScalarFunction<DIMENSION, DEGREE - 1>, DIMENSION> gradFunctions;
            std::transform(grad.begin(), grad.end(), gradFunctions.begin(), [underlyingElement](double value) {
                return ScalarFunction<DIMENSION, DEGREE - 1>(underlyingElement, std::array<double, 1>{value});
            });
            return gradFunctions;
        });
        return VectorField<DIMENSION, DIMENSION, DEGREE - 1>(gradPerNodeFunctions);
    }
    
};

#endif // GRADIENT_HPP