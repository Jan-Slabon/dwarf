#include "gmsh/ConditionalCallback.hpp"
#include "gmsh/Displacement.hpp"
#include "gmsh/GeoProxy.hpp"
#include "gmsh/ElementsDB.hpp"
#include <vector>
#include "function/Image.hpp"
#include "function/Element.hpp"
#include "function/Function.hpp"
#include "operators/ScalarProduct.hpp"
#include "operators/Gradient.hpp"
#include "forms/BilinearForm.hpp"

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
        ElementsDB& elements = geoProxy.getElements();
        std::vector<Simplex<2>> faces = elements.getFaces();
        std::vector<ScalarField<1,2,1>> scalarFieldsOverFaces;
        for(auto face : faces)
        {
            Element<2,1> el(face);
            scalarFieldsOverFaces.push_back(ScalarField({ScalarFunction{el, {1.0}}, ScalarFunction{el, {1.0}},
                                            ScalarFunction{el, {1.0}}}));
        }
        printf("Functions constructed.\n");
        Function scalarFunction(scalarFieldsOverFaces, elements.getNodes().size(), 1);
        Function testFunction(scalarFieldsOverFaces, elements.getNodes().size(), 1);

        auto transformedScalarFunction = scalarFunction(Gradient<2,1>::apply);
        printf("Transformed scalar function computed.\n");
        auto transformedTestFunction = testFunction(Gradient<2,1>::apply);
        auto bilinearForm = BilinearForm(transformedScalarFunction, transformedTestFunction);
        bilinearForm.multiply();
        auto& assembledMatrix = bilinearForm.assembledMatrix;
        for(int i = 0; i < assembledMatrix.size(); i++)
        {
            for(int j = i; j < assembledMatrix[i].size(); j++)
            {
                if(assembledMatrix[i][j] != 0.0)
                    printf("(%f, %f) ", assembledMatrix[i][j], assembledMatrix[j][i]);
            }
            printf("\n");
        }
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