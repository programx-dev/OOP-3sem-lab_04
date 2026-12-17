#include "collection.h"

#include <utility>

Collection::~Collection() {
    clear();
}

Collection::Collection(const Collection &other) {
    for (std::size_t i = 0; i < other.size_; ++i) {
        add(*other.data_[i]);
    }
}

Collection::Collection(Collection &&other) noexcept {
    swap(other);
    other.clear();
}

Collection &Collection::operator=(const Collection &other) {
    if (this != &other) {
        Collection copy(other);
        swap(copy);
    }
    return *this;
}

Collection &Collection::operator=(Collection &&other) noexcept {
    if (this != &other) {
        swap(other);
        other.clear();
    }
    return *this;
}

void Collection::swap(Collection &other) noexcept {
    std::swap(data_, other.data_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
}

void Collection::clear() {
    for (std::size_t i = 0; i < size_; ++i) {
        delete data_[i];
    }
    delete[] data_;
    data_ = nullptr;
    size_ = 0;
    capacity_ = 0;
}

void Collection::add(const Shape3D &shape) {
    if (size_ == capacity_) {
        std::size_t new_capacity = capacity_ == 0 ? 4 : capacity_ * 2;

        Shape3D **new_data = new Shape3D *[new_capacity];
        for (std::size_t i = 0; i < size_; ++i) {
            new_data[i] = data_[i];
        }
        delete[] data_;
        data_ = new_data;
        capacity_ = new_capacity;
    }

    data_[size_] = shape.clone();
    ++size_;
}

bool Collection::remove(std::size_t index) {
    if (index >= size_) {
        return false;
    }

    delete data_[index];
    --size_;
    for (std::size_t i = index; i < size_; ++i) {
        data_[i] = data_[i + 1];
    }
    return true;
}

std::size_t Collection::size() const {
    return size_;
}

Shape3D &Collection::operator[](std::size_t index) {
    return *data_[index];
}

const Shape3D &Collection::operator[](std::size_t index) const {
    return *data_[index];
}

double Collection::totalMetric() const {
    double total = 0.0;
    for (std::size_t i = 0; i < size_; ++i) {
        total += data_[i]->metric();
    }
    return total;
}
