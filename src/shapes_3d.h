#pragma once

#include <iosfwd>

class Shape3D {
protected:
    virtual void print(std::ostream &out) const = 0;
    virtual void read(std::istream &in) = 0;

public:
    Shape3D() = default;
    virtual ~Shape3D() = default;
    virtual double metric() const = 0;
    virtual Shape3D *clone() const = 0;

    explicit operator double() const;
    bool operator==(const Shape3D &other) const;

    friend std::ostream &operator<<(std::ostream &out, const Shape3D &shape);
    friend std::istream &operator>>(std::istream &in, Shape3D &shape);
};

class Sphere : public Shape3D {
    double radius_ = 0.0;

protected:
    void print(std::ostream &out) const override;
    void read(std::istream &in) override;

public:
    Sphere() = default;
    Sphere(double radius);

    double metric() const override;
    Shape3D *clone() const override;
    double radius() const;
};

class Cube : public Shape3D {
    double edge_ = 0.0;

protected:
    void print(std::ostream &out) const override;
    void read(std::istream &in) override;

public:
    Cube() = default;
    Cube(double edge);

    double metric() const override;
    Shape3D *clone() const override;
    double edge() const;
};

class Cone : public Shape3D {
    double radius_ = 0.0;
    double height_ = 0.0;

protected:
    void print(std::ostream &out) const override;
    void read(std::istream &in) override;

public:
    Cone() = default;
    Cone(double radius, double height);

    double metric() const override;
    Shape3D *clone() const override;
    double slantHeight() const;
};
