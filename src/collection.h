#pragma once

#include "shapes_3d.h"

#include <cstddef>

class Collection {
    Shape3D **data_ = nullptr;
    std::size_t size_ = 0;
    std::size_t capacity_ = 0;

public:
    Collection() = default;
    ~Collection();
    Collection(const Collection &other);
    Collection(Collection &&other) noexcept;
    Collection &operator=(const Collection &other);
    Collection &operator=(Collection &&other) noexcept;
    void swap(Collection &other) noexcept;

    void add(const Shape3D &shape);
    bool remove(std::size_t index);
    void clear();
    std::size_t size() const;
    Shape3D &operator[](std::size_t index);
    const Shape3D &operator[](std::size_t index) const;
    double totalMetric() const;
};
