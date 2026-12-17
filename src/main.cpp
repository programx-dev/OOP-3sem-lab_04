#include "collection.h"
#include "shapes_3d.h"

#include <cstddef>
#include <iomanip>
#include <iostream>

int main() {
    Collection shapes;
    // shapes.add(Sphere(2.0));
    shapes.add(Cube(3.0));
    shapes.add(Cone(3.0, 4.0));
    shapes.add(Sphere(1.0));
    shapes.add(Cone(1.0, 3.0));
    shapes.add(Cube(2.0));
    shapes.add(Sphere(2.0));
    shapes.add(Cube(3.0));
    shapes.add(Cone(3.0, 4.0));
    shapes.add(Sphere(2.0));
    shapes.add(Cone(3.0, 4.0));

    std::cout << std::fixed << std::setprecision(6);

    for (std::size_t i = 0; i < shapes.size(); ++i) {
        Shape3D &shape = shapes[i];
        std::cout << shape << ", volume=" << shape.metric() << '\n';

        if (auto *item = dynamic_cast<Sphere *>(&shape)) {
            std::cout << "Radius: " << item->radius() << '\n';
        } else if (auto *item = dynamic_cast<Cube *>(&shape)) {
            std::cout << "Edge: " << item->edge() << '\n';
        } else if (auto *item = dynamic_cast<Cone *>(&shape)) {
            std::cout << "Slant height: " << item->slantHeight() << '\n';
        }
    }

    std::cout << "Total volume: " << shapes.totalMetric() << '\n';
    return 0;
}
