#include <vector>
#include "Simplex.hpp"
template<int DIMENTION>
class Mesh {
    std::vector<Simplex<DIMENTION>> simplices;
    Mesh(std::iterator<Simplex<DIMENTION>> begin, std::iterator<Simplex<DIMENTION>> end)
        : simplices(begin, end) {}
    Mesh() = delete;
};