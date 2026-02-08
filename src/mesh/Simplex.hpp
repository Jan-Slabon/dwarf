#ifndef SIMPLEX_HPP
#define SIMPLEX_HPP

#include <array>
#include <vector>
#include <cmath>
#include <cstdint>
#include <cassert>
#include "Group.hpp"

template<const int DIMENSION>
class Simplex;
// Specialization for 0-dimensional simplex (a vertex) as a base of recursion
template<>
class Simplex<0> {
public:
    int vertex;
    std::array<double, 3> coords;
    Group group;
    bool valid = false;
    // Only used for initialisation of arrays
    Simplex(){}
    Simplex(const std::array<double, 3>& coords, int vertex, Group group = UNDEFINED)
        : coords(coords), vertex(vertex), group(group), valid(true) {}
    std::array<Simplex<0>, 1> getVertices() const
    {
        assert(valid);
        return { *this };
    }
};

template<const int DIMENSION>
class Simplex {
public:
    std::array<Simplex<DIMENSION-1>, DIMENSION + 1> children;
    // We asume that vectors always lay in 3 dimensions
    std::array<std::array<double, 3>, DIMENSION + 1> vertices;
    std::array<uint32_t, DIMENSION + 1> globalIndices;
    Group group;
    // Indicates whenever the simplex was created using the propper constructor
    bool valid = false;
    /*
        Used only to create a placeholder object when initialising the array of simplex.
    */
    Simplex() : valid(false) {}
    Simplex(const std::array<Simplex<DIMENSION-1>, DIMENSION + 1>& children,
            Group group,
            const std::array<uint32_t, DIMENSION + 1>& globalIndices
        )
        : group(group), children(children), globalIndices(globalIndices), valid(true) {
            auto verticesSimplex = getVertices();
            for(int i = 0; i < DIMENSION + 1; ++i)
            {
                vertices[i] = verticesSimplex[i].coords;
                //globalIndices[i] = verticesSimplex[i].vertex;
            }
            
        }
    double volume() const {
        assert(valid);
        if constexpr (DIMENSION == 1) {
            return std::abs(vertices[1][0] - vertices[0][0]);
        } else if constexpr (DIMENSION == 2) {
            return 0.5 * std::abs(
                (vertices[1][0] - vertices[0][0]) * (vertices[2][1] - vertices[0][1]) -
                (vertices[2][0] - vertices[0][0]) * (vertices[1][1] - vertices[0][1])
            );
        } else if constexpr (DIMENSION == 3) {
            return std::abs(
                (vertices[1][0] - vertices[0][0]) * ((vertices[2][1] - vertices[0][1]) * (vertices[3][2] - vertices[0][2]) - (vertices[3][1] - vertices[0][1]) * (vertices[2][2] - vertices[0][2])) -
                (vertices[1][1] - vertices[0][1]) * ((vertices[2][0] - vertices[0][0]) * (vertices[3][2] - vertices[0][2]) - (vertices[3][0] - vertices[0][0]) * (vertices[2][2] - vertices[0][2])) +
                (vertices[1][2] - vertices[0][2]) * ((vertices[2][0] - vertices[0][0]) * (vertices[3][1] - vertices[0][1]) - (vertices[3][0] - vertices[0][0]) * (vertices[2][1] - vertices[0][1]))
            ) / 6.0;
        } else {
            static_assert(DIMENSION <= 3 && DIMENSION >= 0, "Volume calculation is only implemented for dimensions up to 3.");
        }
        return 0.0;
    }
    std::array<Simplex<0>, DIMENSION + 1> getVertices() const
    {
        assert(valid);
        std::vector<Simplex<0>> allVertices;
        for(const auto& child : children)
        {
            auto childVerts = child.getVertices();
            for(const auto& v : childVerts) {
                allVertices.push_back(v);
            }
        }
        // Leave only unique vertices
        for(size_t i = 0; i < allVertices.size(); ++i)
        {
            for(size_t j = i + 1; j < allVertices.size(); ++j)
            {
                if(allVertices[i].vertex == allVertices[j].vertex)
                {
                    allVertices.erase(allVertices.begin() + j);
                    --j;
                }
            }
        }
        std::array<Simplex<0>, DIMENSION + 1> result;
        for(size_t i = 0; i < static_cast<size_t>(DIMENSION + 1) && i < allVertices.size(); ++i)
        {
            result[i] = allVertices[i];
        }
        return result;
    }
};

#endif // SIMPLEX_HPP