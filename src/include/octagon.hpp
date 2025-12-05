#pragma once

#include "figure.hpp"
#include <cmath>
#include <memory>

template <Scalar T>
class Octagon : public Figure<T> {
private:
    static constexpr size_t NUM_VERTICES = 8;

public:
    Octagon() {
        this->size_ = NUM_VERTICES;
        this->points_ = std::make_unique<Point<T>[]>(NUM_VERTICES);
    }

    Octagon(const Point<T>& p1, const Point<T>& p2, const Point<T>& p3,
            const Point<T>& p4, const Point<T>& p5, const Point<T>& p6,
            const Point<T>& p7, const Point<T>& p8) : Octagon() {
        this->points_[0] = p1;
        this->points_[1] = p2;
        this->points_[2] = p3;
        this->points_[3] = p4;
        this->points_[4] = p5;
        this->points_[5] = p6;
        this->points_[6] = p7;
        this->points_[7] = p8;
    }

    Octagon(std::initializer_list<Point<T>> points) : Octagon() {
        if (points.size() != NUM_VERTICES) {
            throw std::invalid_argument("Octagon requires exactly 8 points");
        }
        size_t i = 0;
        for (const auto& point : points) {
            this->points_[i++] = point;
        }
    }

    Octagon(const Octagon& other) : Octagon() {
        *this = other;
    }

    Octagon(Octagon&& other) noexcept : Octagon() {
        *this = std::move(other);
    }

    Octagon& operator=(const Octagon& other) {
        if (this != &other) {
            for (size_t i = 0; i < NUM_VERTICES; ++i) {
                this->points_[i] = other.points_[i];
            }
        }
        return *this;
    }

    Octagon& operator=(Octagon&& other) noexcept {
        if (this != &other) {
            this->points_ = std::move(other.points_);
            other.size_ = 0;
        }
        return *this;
    }

    double getArea() const override {
        double area = 0;
        for (size_t i = 0; i < NUM_VERTICES; ++i) {
            const Point<T>& p1 = this->points_[i];
            const Point<T>& p2 = this->points_[(i + 1) % NUM_VERTICES];
            area += static_cast<double>(p1.x * p2.y - p2.x * p1.y);
        }
        return std::abs(area) / 2.0;
    }

    Point<T> getCenter() const override {
        T sum_x = 0, sum_y = 0;
        for (size_t i = 0; i < NUM_VERTICES; ++i) {
            sum_x += this->points_[i].x;
            sum_y += this->points_[i].y;
        }
        return Point<T>(sum_x / NUM_VERTICES, sum_y / NUM_VERTICES);
    }

    void print(std::ostream& os) const override {
        os << "Octagon [";
        for (size_t i = 0; i < NUM_VERTICES; ++i) {
            os << this->points_[i];
            if (i < NUM_VERTICES - 1) os << ", ";
        }
        os << "]";
    }

    void read(std::istream& is) override {
        for (size_t i = 0; i < NUM_VERTICES; ++i) {
            is >> this->points_[i];
        }
    }

    bool operator==(const Figure<T>& other) const override {
        if (auto octagon = dynamic_cast<const Octagon<T>*>(&other)) {
            for (size_t i = 0; i < NUM_VERTICES; ++i) {
                if (!(this->points_[i] == octagon->points_[i])) {
                    return false;
                }
            }
            return true;
        }
        return false;
    }

    std::unique_ptr<Figure<T>> clone() const override {
        return std::make_unique<Octagon<T>>(*this);
    }
};