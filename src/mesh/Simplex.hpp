#include <array>
#include "Group.hpp"
template<const int DIMENTION>
class Simplex{
    std::array<Simplex<DIMENTION-1>, DIMENTION + 1> children;
    std::array<std::array<float, DIMENTION>, DIMENTION + 1> vertices;
    Group group;

public:
    Simplex(const std::array<std::array<float, DIMENTION>, DIMENTION + 1>& vertices,
            const std::array<Simplex<DIMENTION-1>, DIMENTION + 1>& children,
            Group group = UNDEFINED,
         )
        : vertices(vertices), group(group), children(children) {}
};