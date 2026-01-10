#ifndef GMSH_DISPLACEMENT_HPP
#define GMSH_DISPLACEMENT_HPP

#include "GeoProxy.hpp"

class Displacement {
    GeoProxy& geoProxy;
    std::shared_ptr<GeoProxy::PostView> view{};
public:
    Displacement(GeoProxy& geoProxy) : geoProxy(geoProxy) {}

    std::pair<std::vector<double>,std::vector<std::size_t>> getGeometry() {
        return geoProxy.getNodes();
    }
    void drawDisplacement(const std::vector<std::vector<double>>& displacements,
                          const std::vector<std::size_t>& nodeTags){
        if(view == nullptr)
            view = std::make_shared<GeoProxy::PostView>(geoProxy.addView("Deformation"));
        view->drawFieldAsDeformation(nodeTags, displacements);
    }
};

#endif // GMSH_DISPLACEMENT_HPP