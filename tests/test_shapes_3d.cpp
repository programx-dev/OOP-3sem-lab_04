#include "shapes_3d.h"
#include <gtest/gtest.h>
#include <sstream>

TEST(Shape3DTest, SphereVolumeAndRadius) {
    Sphere sphere(2.0);

    EXPECT_NEAR(sphere.metric(), 33.510322, 1e-6);
    EXPECT_DOUBLE_EQ(sphere.radius(), 2.0);
}

TEST(Shape3DTest, CubeVolumeAndEdge) {
    Cube cube(3.0);

    EXPECT_DOUBLE_EQ(cube.metric(), 27.0);
    EXPECT_DOUBLE_EQ(cube.edge(), 3.0);
}

TEST(Shape3DTest, ConeVolumeAndSlantHeight) {
    Cone cone(3.0, 4.0);

    EXPECT_NEAR(cone.metric(), 37.699112, 1e-6);
    EXPECT_DOUBLE_EQ(cone.slantHeight(), 5.0);
}

TEST(Shape3DTest, StreamOutput) {
    std::ostringstream out;
    out << Sphere(2.0) << '\n' << Cube(3.0) << '\n' << Cone(3.0, 4.0);

    EXPECT_EQ(out.str(), "Sphere: r=2\nCube: a=3\nCone: r=3 h=4");
}

TEST(Shape3DTest, StreamInput) {
    std::istringstream in("2 3 3 4");
    Sphere sphere;
    Cube cube;
    Cone cone;
    in >> sphere >> cube >> cone;

    EXPECT_NEAR(sphere.metric(), 33.510322, 1e-6);
    EXPECT_DOUBLE_EQ(cube.metric(), 27.0);
    EXPECT_NEAR(cone.metric(), 37.699112, 1e-6);
}

TEST(Shape3DTest, CompareByVolume) {
    EXPECT_TRUE(Sphere(0.0) == Cube(0.0));
    EXPECT_TRUE(Cube(1.0) == Cube(1.0000001));
    EXPECT_FALSE(Cube(1.0) == Cube(2.0));
}

TEST(Shape3DTest, ConvertToDouble) {
    Cube cube(2.0);
    EXPECT_DOUBLE_EQ(static_cast<double>(cube), 8.0);
}

TEST(Shape3DTest, ZeroAndNegativeDimensions) {
    EXPECT_DOUBLE_EQ(Sphere(0.0).metric(), 0.0);
    EXPECT_DOUBLE_EQ(Cube(0.0).metric(), 0.0);
    EXPECT_DOUBLE_EQ(Cone(2.0, 0.0).metric(), 0.0);
    EXPECT_DOUBLE_EQ(Sphere(-2.0).radius(), 0.0);
    EXPECT_DOUBLE_EQ(Cube(-3.0).edge(), 0.0);
    EXPECT_DOUBLE_EQ(Cone(-3.0, -4.0).slantHeight(), 0.0);

    std::istringstream in("-3 4");
    Cone cone;
    in >> cone;

    EXPECT_DOUBLE_EQ(cone.metric(), 0.0);
    EXPECT_DOUBLE_EQ(cone.slantHeight(), 4.0);
}
