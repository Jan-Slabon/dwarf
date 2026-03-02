#include "GeoProxy.hpp"
#include <gmsh.h>
#include <vector>
#include <string>
#include <algorithm>
#include <unordered_map>
#include "mesh/Simplex.hpp"

// Constructor / Destructor
GeoProxy::GeoProxy() {
    gmsh::initialize();
}

GeoProxy::~GeoProxy() {
    gmsh::finalize();
}

// Callback management
void GeoProxy::addCallback(ConditionalCallback* callback) {
    callbacks.push_back(std::unique_ptr<ConditionalCallback>(callback));
}

// Event loop
void GeoProxy::startEventLoop()
{
    gmsh::onelab::set(R"([{"type":"number", "name":"0Solver/Run Sim", "values":[0], "choices":[0, 1]}])");

    gmsh::fltk::initialize();
    std::vector<std::string> action;
    while (gmsh::fltk::isAvailable()) {

        gmsh::onelab::getString("ONELAB/Action", action);

        for (auto &callback : callbacks) {
            if (callback->checkCondition(action)) {
                callback->executeAction(*this);
            }
        }
        gmsh::onelab::setString("ONELAB/Action", {""});
        gmsh::model::geo::synchronize();
        gmsh::fltk::update();
        gmsh::fltk::wait(); // Process GUI events without blocking the loop
    }
}

// Nodes retrieval
std::pair<std::vector<double>, std::vector<std::size_t>> GeoProxy::getNodes() const {
    std::vector<std::size_t> nodeTags;
    std::vector<double> coords, parametricCoords;
    gmsh::model::mesh::getNodes(nodeTags, coords, parametricCoords);
    return {coords, nodeTags};
}

std::vector<Simplex<0>> ElementsToSimplex0(
    std::vector<int> elementTypes,
    std::vector<std::vector<std::size_t>> elementTags,
    std::vector<std::vector<std::size_t>> nodeTags,
    std::pair<std::vector<double>, std::vector<std::size_t>> nodes)
{
    std::vector<Simplex<0>> vertices;
    for(int i = 0; i < nodes.second.size(); i++)
    {
        double x = nodes.first[3*i];
        double y = nodes.first[3*i + 1];
        double z = nodes.first[3*i + 2];
        vertices.push_back(Simplex<0>({x, y, z}, nodes.second[i], UNDEFINED));
    }
    std::sort(vertices.begin(), vertices.end(), [](const Simplex<0>& a, const Simplex<0>& b) {
        return a.vertex < b.vertex;
    });
    return vertices;
}

template<uint16_t N, uint16_t K>
constexpr int N_choose_K()
{
    if constexpr (K == 0 || K == N) return 1;
    else return N_choose_K<N - 1, K - 1>() + N_choose_K<N - 1, K>();
}
template<std::size_t N>
std::array<Simplex<1>, N*(N-1)/2> makeEdges(
    const std::array<Simplex<0>, N>& vertices,
    const std::array<uint32_t, N>& globalIndices
)
{
    std::array<Simplex<1>, N*(N-1)/2> edges;
    size_t edgeIndex = 0;
    for(size_t i = 0; i < N; ++i)
    {
        for(size_t j = i + 1; j < N; ++j)
        {
            std::array<Simplex<0>, 2> edgeVertices = {vertices[i], vertices[j]};
            std::array<uint32_t, 2> edgeGlobalIndices = {globalIndices[i], globalIndices[j]};
            edges[edgeIndex++] = Simplex<1>(edgeVertices, UNDEFINED, edgeGlobalIndices);
        }
    }
    return edges;
}
template<std::size_t N>
std::array<Simplex<2>, N_choose_K<N, 3>()> makeFaces(
    const std::array<Simplex<1>, N_choose_K<N, 2>()>& edges,
    const std::array<uint32_t, N>& globalIndices
)
{
    std::array<Simplex<2>, N_choose_K<N, 3>()> faces;
    size_t faceIndex = 0;
    for(size_t i = 0; i < N; ++i)
    {
        for(size_t j = i + 1; j < N; ++j)
        {
            for(size_t k = j + 1; k < N; ++k)
            {
                std::array<Simplex<1>, 3> faceEdges = {edges[i], edges[j], edges[k]};
                std::array<uint32_t, 3> faceGlobalIndices = {globalIndices[i], globalIndices[j], globalIndices[k]};
                faces[faceIndex++] = Simplex<2>(faceEdges, UNDEFINED, faceGlobalIndices);
            }
        }
    }
    return faces;
}
template<std::size_t N>
std::array<Simplex<2>, N_choose_K<N, 4>()> makeVolumes(
    const std::array<Simplex<2>, N_choose_K<N, 3>()>& faces,
    const std::array<uint32_t, N>& globalIndices
)
{
    std::array<Simplex<3>, N_choose_K<N, 4>()> volumes;
    size_t volumeIndex = 0;
    for(size_t i = 0; i < N; ++i)
    {
        for(size_t j = i + 1; j < N; ++j)
        {
            for(size_t k = j + 1; k < N; ++k)
            {
                for(size_t l = k + 1; l < N; ++l)
                {
                    std::array<Simplex<2>, 4> volumeFaces = {faces[i], faces[j], faces[k], faces[l]};
                    std::array<uint32_t, 4> volumeGlobalIndices = {globalIndices[i], globalIndices[j], globalIndices[k], globalIndices[l]};
                    volumes[volumeIndex++] = Simplex<3>(volumeFaces, UNDEFINED, volumeGlobalIndices);
                }
            }
        }
    }
    return volumes;
}
template<int DIM>
std::array<Simplex<DIM - 1>, DIM + 1> findChildren(
    const std::array<Simplex<0>, DIM + 1>& nodes,
    const std::array<uint32_t, DIM + 1>& globalIndices
)
{
    if constexpr (DIM == 1)
    {
        return nodes;
    }
    else if constexpr (DIM == 2)
    {
        return makeEdges(nodes, globalIndices);
    }
    else if constexpr (DIM == 3)
    {
        auto edges = makeEdges(nodes, globalIndices);
        return makeFaces( edges, globalIndices);
    }
    else
    {
        static_assert(DIM <= 3 && DIM >= 1, "findChildren is only implemented for dimensions 1 to 3.");
    }
}
// Retrieve boundary element tags for a specific dimension
std::unordered_map<std::size_t, Group> getBoundaryElementTags(int dimension) {
    std::unordered_map<std::size_t, Group> boundaryMap;
    
    // Get all physical groups
    std::vector<std::pair<int, int>> physicalGroups;
    gmsh::model::getPhysicalGroups(physicalGroups);
    
    for (const auto& [dim, tag] : physicalGroups) {
        if (dim == dimension) {
            // Get the entities for this physical group
            std::vector<int> entityTags;
            gmsh::model::getEntitiesForPhysicalGroup(dim, tag, entityTags);
            
            // Determine the boundary condition type based on physical group properties
            Group boundaryType = BOUNDARY_DIRICHLET; // Default to Dirichlet for now
            
            // Get elements on this entity
            for (int entityTag : entityTags) {
                std::vector<int> elemTypes;
                std::vector<std::vector<size_t>> elemTags, nodeTags;
                gmsh::model::mesh::getElements(elemTypes, elemTags, nodeTags, dim, entityTag);
                
                // Add all element tags to the boundary map
                for (const auto& elemTagList : elemTags) {
                    for (size_t elemTag : elemTagList) {
                        boundaryMap[elemTag] = boundaryType;
                    }
                }
            }
        }
    }
    
    return boundaryMap;
}

template<int DIM>
void buildSimplexFromElement(
    const std::vector<std::size_t>& elementNodeTags,
    const std::vector<std::size_t>& elementTagList,
    const std::vector<Simplex<0>>& nodes,
    std::vector<Simplex<DIM>>& simplices,
    size_t numElements,
    size_t numNodesPerElement,
    const std::unordered_map<std::size_t, Group>& boundaryMap)
{
    for (size_t j = 0; j < numElements; ++j) {
        // Get global indices of vertices making up the simplex
        std::array<uint32_t, DIM + 1> globalIndices;
        std::array<Simplex<0>, DIM + 1> simplexNodes;
        for (size_t k = 0; k < DIM + 1; ++k) {
            size_t nodeTag = elementNodeTags[j * numNodesPerElement + k];
            globalIndices[k] = static_cast<uint32_t>(nodeTag);
            assert(nodes[nodeTag - 1].valid);
            simplexNodes[k] = nodes[nodeTag - 1];
        }
        // Find children simplices
        std::array<Simplex<DIM - 1>, DIM + 1> childArray = findChildren<DIM>(simplexNodes, globalIndices);
        
        // Determine the boundary group for this element
        size_t elemTag = elementTagList[j];
        Group boundaryGroup = UNDEFINED;
        auto it = boundaryMap.find(elemTag);
        if (it != boundaryMap.end()) {
            boundaryGroup = it->second;
        }
        
        simplices.push_back(Simplex<DIM>(childArray, boundaryGroup, globalIndices));
    }
}

template<int DIM>
std::vector<Simplex<DIM>> ElementsToSimplex(
    const std::vector<int>& elementTypes,
    const std::vector<std::vector<std::size_t>>& elementTags,
    const std::vector<std::vector<std::size_t>>& nodeTags,
    const std::vector<Simplex<0>>& nodes,
    const std::unordered_map<std::size_t, Group>& boundaryMap
)
{
    std::vector<Simplex<DIM>> simplices;
    for(size_t i = 0; i < elementTypes.size(); ++i) {
        size_t numElements = elementTags[i].size();
        size_t numNodesPerElement = nodeTags[i].size() / numElements;
        assert(numNodesPerElement == DIM + 1); // Ensure that the element type matches the expected dimension
        buildSimplexFromElement<DIM>(nodeTags[i], elementTags[i], nodes, simplices, numElements, numNodesPerElement, boundaryMap);
    }
    return simplices;
}


// Elements retrieval (flatten node tag lists to vector<double> to match original signature)
ElementsDB& GeoProxy::getElements() const {
    std::vector<int> elementTypes;
    std::vector<std::vector<std::size_t>> elementTags;
    std::vector<std::vector<std::size_t>> nodeTags;

    const auto nodes = getNodes();

    gmsh::model::mesh::getElements(elementTypes, elementTags, nodeTags, 0);
    auto vertices = ElementsToSimplex0(elementTypes, elementTags, nodeTags, nodes);

    // Retrieve boundary information for each dimension
    auto boundaryMap1D = getBoundaryElementTags(1);
    auto boundaryMap2D = getBoundaryElementTags(2);
    auto boundaryMap3D = getBoundaryElementTags(3);

    gmsh::model::mesh::getElements(elementTypes, elementTags, nodeTags, 1);
    auto edges = ElementsToSimplex<1>(elementTypes, elementTags, nodeTags, vertices, boundaryMap1D);

    gmsh::model::mesh::getElements(elementTypes, elementTags, nodeTags, 2);
    auto faces = ElementsToSimplex<2>(elementTypes, elementTags, nodeTags, vertices, boundaryMap2D);

    gmsh::model::mesh::getElements(elementTypes, elementTags, nodeTags, 3);
    auto volumes = ElementsToSimplex<3>(elementTypes, elementTags, nodeTags, vertices, boundaryMap3D);

    elementsDB = ElementsDB(
        std::move(vertices),
        std::move(edges),
        std::move(faces),
        std::move(volumes)
    );
    return elementsDB;
}

// View management
GeoProxy::PostView& GeoProxy::addView(const std::string &name) {
    views.emplace_back(name);
    return views.back();
}

// Simple geometry builder
void GeoProxy::drawRectangle() const
{
    gmsh::model::add("Rectangle");
    double discetisation_coef = 0.5;
    int p1 = gmsh::model::geo::addPoint(0, 0, 0, discetisation_coef);
    int p2 = gmsh::model::geo::addPoint(1, 0, 0, discetisation_coef);
    int p3 = gmsh::model::geo::addPoint(1, 1, 0, discetisation_coef);
    int p4 = gmsh::model::geo::addPoint(0, 1, 0, discetisation_coef);

    int l1 = gmsh::model::geo::addLine(p1, p2);
    int l2 = gmsh::model::geo::addLine(p2, p3);
    int l3 = gmsh::model::geo::addLine(p3, p4);
    int l4 = gmsh::model::geo::addLine(p4, p1);

    int loop = gmsh::model::geo::addCurveLoop({l1, l2, l3, l4});
    int surface = gmsh::model::geo::addPlaneSurface({loop});

    // 1. Identify your boundary tags (e.g., Curve tags 1 and 2)
    std::vector<int> dirichletBoundaryTags = {l1, l2};

    // 2. Add the physical group
    // Syntax: addPhysicalGroup(dimension, tags, optional_tag_id, "name")
    int dirichletID = gmsh::model::addPhysicalGroup(1, dirichletBoundaryTags, -1, "Dirichlet2D");

    gmsh::model::geo::synchronize();
    gmsh::model::mesh::generate(2);
}

GeoProxy::PostView::PostView(std::string name) {
    viewTag = gmsh::view::add(name);
}

void GeoProxy::PostView::drawFieldAsDeformation(
        const std::vector<std::size_t>& nodeTags,
        const std::vector<std::vector<double>>& displacements){
        gmsh::view::option::setNumber(viewTag, "VectorType", 5); // interprets data as displacements
        //gmsh::option::setNumber("Mesh.SurfaceFaces", 1);
        gmsh::view::addModelData(
            viewTag,
            step,
            "",
            "NodeData",
            nodeTags,
            displacements
        );
        step++;
}
