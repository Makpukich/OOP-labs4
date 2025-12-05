#pragma once

#include "figure.hpp"
#include <cmath>
#include <memory>

template <Scalar T>
class Pentagon : public Figure<T> {
private:
    static constexpr size_t NUM_VERTICES = 5;

public:
    Pentagon() {
        this->size_ = NUM_VERTICES;
        this->points_ = std::make_unique<Point<T>[]>(NUM_VERTICES);
    }

    Pentagon(const Point<T>& p1, const Point<T>& p2, const Point<T>& p3,
             const Point<T>& p4, const Point<T>& p5) : Pentagon() {
        this->points_[0] = p1;
        this->points_[1] = p2;
        this->points_[2] = p3;
        this->points_[3] = p4;
        this->points_[4] = p5;
    }

    Pentagon(std::initializer_list<Point<T>> points) : Pentagon() {
        if (points.size() != NUM_VERTICES) {
            throw std::invalid_argument("Pentagon requires exactly 5 points");
        }
        size_t i = 0;
        for (const auto& point : points) {
            this->points_[i++] = point;
        }
    }

    Pentagon(const Pentagon& other) : Pentagon() {
        *this = other;
    }

    Pentagon(Pentagon&& other) noexcept : Pentagon() {
        *this = std::move(other);
    }

    Pentagon& operator=(const Pentagon& other) {
        if (this != &other) {
            for (size_t i = 0; i < NUM_VERTICES; ++i) {
                this->points_[i] = other.points_[i];
            }
        }
        return *this;
    }

    Pentagon& operator=(Pentagon&& other) noexcept {
        if (this != &other) {
            this->points_ = std::move(other.points_);
            other.size_ = 0;
        }
        return *this;
    }

    double getArea() const override {
        // Shoelace formula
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
        os << "Pentagon [";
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
        if (auto pentagon = dynamic_cast<const Pentagon<T>*>(&other)) {
            for (size_t i = 0; i < NUM_VERTICES; ++i) {
                if (!(this->points_[i] == pentagon->points_[i])) {
                    return false;
                }
            }
            return true;
        }
        return false;
    }

    std::unique_ptr<Figure<T>> clone() const override {
        return std::make_unique<Pentagon<T>>(*this);
    }
};