#ifndef ELEMENTS_DB_HPP
#define ELEMENTS_DB_HPP
#include <vector>
#include "mesh/Simplex.hpp"
#include <optional>
/*
Stores elements parsed from Gmsh interface for later use.
Acts as a handy container for all types of gmsh geometric entities.
Could be extended later to add more entity types if necessary.
*/
class ElementsDB {
    std::optional<std::vector<Simplex<0>>> nodes;
    std::optional<std::vector<Simplex<1>>> edges;
    std::optional<std::vector<Simplex<2>>> faces;
    std::optional<std::vector<Simplex<3>>> volumes;
    public:
    ElementsDB() = default;
    ElementsDB(std::vector<Simplex<0>>&& nodes,
            std::vector<Simplex<1>>&& edges,
               std::vector<Simplex<2>>&& faces,
               std::vector<Simplex<3>>&& volumes)
        : nodes(std::move(nodes)), edges(std::move(edges)), faces(std::move(faces)), volumes(std::move(volumes)) {}

        const std::vector<Simplex<1>> getEdges() const {
            return edges.value_or(std::vector<Simplex<1>>{});
        }

        const std::vector<Simplex<2>> getFaces() const {
            return faces.value_or(std::vector<Simplex<2>>{});
        }

        const std::vector<Simplex<3>> getVolumes() const {
            return volumes.value_or(std::vector<Simplex<3>>{});
        }
        const std::vector<Simplex<0>> getNodes() const {
            return nodes.value_or(std::vector<Simplex<0>>{});
        }
};


#endif