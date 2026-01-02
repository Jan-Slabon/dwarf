#include <stdio.h>
#include "src/hello_world.h"
#include <gmsh.h>
int main()
{
    gmsh::initialize();
    gmsh::model::add("Introduction");
    int p1 = gmsh::model::geo::addPoint(0, 0, 0, 1e-2);
    int p2 = gmsh::model::geo::addPoint(1, 0, 0, 1e-2);
    int p3 = gmsh::model::geo::addPoint(1, 1, 0, 1e-2);
    int p4 = gmsh::model::geo::addPoint(0, 1, 0, 1e-2);

    int l1 = gmsh::model::geo::addLine(p1, p2);
    int l2 = gmsh::model::geo::addLine(p2, p3);
    int l3 = gmsh::model::geo::addLine(p3, p4);
    int l4 = gmsh::model::geo::addLine(p4, p1);

    int loop = gmsh::model::geo::addCurveLoop({l1, l2, l3, l4});
    int sufrace = gmsh::model::geo::addPlaneSurface({loop});

    gmsh::model::geo::synchronize();

    gmsh::model::mesh::generate(2);

    gmsh::fltk::run();
    gmsh::finalize();


    return 0;
}