#include "gmsh/ConditionalCallback.hpp"
#include "gmsh/Displacement.hpp"
#include "gmsh/GeoProxy.hpp"

class GmshTestCallback : public ConditionalCallback {
public:
    GmshTestCallback() {}
    bool checkCondition(std::vector<std::string> action) override {
        return !action.empty() && action[0] == "compute";
    }

    void executeAction(GeoProxy& geoProxy) override {
        printf("Computing...\n");
        Displacement displacement{geoProxy};
        auto [coords, nodeTags] = geoProxy.getNodes();
        std::vector<std::vector<double>> result{nodeTags.size()};
        for (std::size_t i = 0; i < nodeTags.size(); i++) {
            double x = coords[3*i];
            double y = coords[3*i + 1];
            double z = coords[3*i + 2];

            result[i] = {x*x, y, z};
        }

        std::vector<std::vector<double>> interated_result(result.size());
        for(int step = 0; step < 10; step++)
        {
            for(int j = 0; j < result.size(); j++)
            {
                interated_result[j] = {result[j][0]*(step+1)/10.0 - result[j][0], 0, 0};
            }
            displacement.drawDisplacement(interated_result, nodeTags);
        }
    }
};

int main()
{
    GeoProxy geoProxy{};
    Displacement displacement{geoProxy};
    Displacement dispRef{geoProxy};
    geoProxy.drawRectangle();

    GmshTestCallback callback{};

    geoProxy.addCallback(&callback);

    geoProxy.startEventLoop();
    return 0;
}