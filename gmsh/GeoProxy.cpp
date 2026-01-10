#include "GeoProxy.hpp"
#include <gmsh.h>
#include <vector>
#include <string>
#include <algorithm>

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

// Elements retrieval (flatten node tag lists to vector<double> to match original signature)
std::vector<double> GeoProxy::getElements() const {
    std::vector<int> elementTypes;
    std::vector<std::vector<std::size_t>> elementTags;
    std::vector<std::vector<std::size_t>> nodeTags;
    gmsh::model::mesh::getElements(elementTypes, elementTags, nodeTags);

    std::vector<double> flat;
    for (const auto &vec : nodeTags) {
        flat.reserve(flat.size() + vec.size());
        for (auto v : vec) flat.push_back(static_cast<double>(v));
    }
    return flat;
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
    double discetisation_coef = 0.1;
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
