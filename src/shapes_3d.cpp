#include "shapes_3d.h"

#include <cmath>
#include <istream>
#include <numbers>
#include <ostream>

bool Shape3D::operator==(const Shape3D &other) const {
    constexpr double EPSILON = 1e-6;
    return std::abs(metric() - other.metric()) <= EPSILON;
}

Shape3D::operator double() const {
    return metric();
}

std::ostream &operator<<(std::ostream &out, const Shape3D &shape) {
    shape.print(out);
    return out;
}

std::istream &operator>>(std::istream &in, Shape3D &shape) {
    shape.read(in);
    return in;
}

Sphere::Sphere(double radius) : radius_(radius >= 0.0 ? radius : 0.0) {
}

double Sphere::metric() const {
    return (4.0 / 3.0) * std::numbers::pi * radius_ * radius_ * radius_;
}

Shape3D *Sphere::clone() const {
    return new Sphere(*this);
}

double Sphere::radius() const {
    return radius_;
}

void Sphere::print(std::ostream &out) const {
    out << "Sphere: r=" << radius_;
}

void Sphere::read(std::istream &in) {
    in >> radius_;
    radius_ = radius_ >= 0.0 ? radius_ : 0.0;
}

Cube::Cube(double edge) : edge_(edge >= 0.0 ? edge : 0.0) {
}

double Cube::metric() const {
    return edge_ * edge_ * edge_;
}

Shape3D *Cube::clone() const {
    return new Cube(*this);
}

double Cube::edge() const {
    return edge_;
}

void Cube::print(std::ostream &out) const {
    out << "Cube: a=" << edge_;
}

void Cube::read(std::istream &in) {
    in >> edge_;
    edge_ = edge_ >= 0.0 ? edge_ : 0.0;
}

Cone::Cone(double radius, double height)
    : radius_(radius >= 0.0 ? radius : 0.0), height_(height >= 0.0 ? height : 0.0) {
}

double Cone::metric() const {
    return (radius_ * (radius_ * height_)) * (std::numbers::pi / 3.0);
}

Shape3D *Cone::clone() const {
    return new Cone(*this);
}

double Cone::slantHeight() const {
    return std::hypot(radius_, height_);
}

void Cone::print(std::ostream &out) const {
    out << "Cone: r=" << radius_ << " h=" << height_;
}

void Cone::read(std::istream &in) {
    in >> radius_ >> height_;
    radius_ = radius_ >= 0.0 ? radius_ : 0.0;
    height_ = height_ >= 0.0 ? height_ : 0.0;
}
