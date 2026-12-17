#include "collection.h"
#include <gtest/gtest.h>
#include <utility>

TEST(CollectionTest, TotalMetric) {
    Collection shapes;
    shapes.add(Sphere(2.0));
    shapes.add(Cube(3.0));
    shapes.add(Cone(3.0, 4.0));

    EXPECT_EQ(shapes.size(), 3);
    EXPECT_NEAR(shapes.totalMetric(), 98.209433, 10e-6);
}

TEST(CollectionTest, DynamicCast) {
    Collection shapes;
    shapes.add(Sphere(2.0));
    shapes.add(Cube(3.0));
    shapes.add(Cone(3.0, 4.0));

    ASSERT_EQ(shapes.size(), 3);
    EXPECT_NE(dynamic_cast<const Sphere *>(&shapes[0]), nullptr);
    EXPECT_NE(dynamic_cast<const Cube *>(&shapes[1]), nullptr);
    EXPECT_NE(dynamic_cast<const Cone *>(&shapes[2]), nullptr);
    EXPECT_EQ(dynamic_cast<const Cone *>(&shapes[0]), nullptr);
}

TEST(CollectionTest, EmptyCollection) {
    Collection shapes;

    EXPECT_EQ(shapes.size(), 0);
    EXPECT_DOUBLE_EQ(shapes.totalMetric(), 0.0);
}

TEST(CollectionTest, CopyCollection) {
    Collection original;
    original.add(Cube(2.0));
    Collection copy(original);

    EXPECT_EQ(copy.size(), 1);
    EXPECT_DOUBLE_EQ(copy.totalMetric(), 8.0);

    copy.add(Cube(3.0));
    ASSERT_TRUE(copy.remove(0));

    EXPECT_EQ(copy.size(), 1);
    EXPECT_DOUBLE_EQ(copy.totalMetric(), 27.0);
    EXPECT_EQ(original.size(), 1);
    EXPECT_DOUBLE_EQ(original.totalMetric(), 8.0);
}

TEST(CollectionTest, MoveCollection) {
    Collection original;
    original.add(Cube(2.0));
    const Shape3D *cube = &original[0];

    Collection moved(std::move(original));

    EXPECT_EQ(original.size(), 0);
    ASSERT_EQ(moved.size(), 1);
    EXPECT_EQ(&moved[0], cube);
}
