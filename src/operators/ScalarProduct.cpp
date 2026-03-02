#include "function/Image.hpp"
#include "ScalarProduct.hpp"
/*
Calculates a scalar product of a two elements of vector field type.
Takes into consideration the L^2 scalar produc for the function space.
At first we only define it for functions constant over the elements (degree 0).
*/
template<>
std::array<std::array<double, 2 + 1>, 2 + 1> scalarProduct(const VectorField<2, 2, 0>& v1, const VectorField<2, 2, 0>& v2) {
    std::array<std::array<double, 2 + 1>, 2 + 1> result;
    const auto& simplex = v1.element().simplex;
    for (int i = 0; i < 2 + 1; ++i) {
        for(int j = 0; j < 2 + 1; ++j)
        {
            result[i][j] = 0.0;
            for(int k = 0; k < 2; ++k)
            {
                result[i][j] += v1.value[i][k] * v2.value[j][k];
            }
            result[i][j] *= simplex.volume();
        }
    }
    return result;
}

//extern template std::array<std::array<double, 3>, 3> scalarProduct<2>(const VectorField<2, 2, 0>& v1, const VectorField<2, 2, 0>& v2);