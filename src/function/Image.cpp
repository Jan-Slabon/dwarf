#include "Image.hpp"
#include <stdexcept>

template<>
template<>
double ScalarFunction<2, 0>::operator*(const ScalarFunction<2, 0>& rhs) const {
    return values.at(0) * rhs.values.at(0) * element.simplex.volume();
}

template<>
template<>
double ScalarFunction<2, 1>::operator*(const ScalarFunction<2, 1>& rhs) const {
    /**
     * Implements a L^2 scalar product of two linear scalar functions over a 2D simplex.
     */
    throw std::logic_error("Not implemented yet");
    return 0.0;
}