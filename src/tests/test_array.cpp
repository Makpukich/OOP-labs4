#include <gtest/gtest.h>
#include "../include/array.hpp"
#include "../include/pentagon.hpp"
#include "../include/hexagon.hpp"

TEST(ArrayTest, BasicOperations) {
    Array<int> arr(2);
    EXPECT_EQ(arr.getSize(), 0);
    EXPECT_EQ(arr.getCapacity(), 2);

    auto pentagon = std::make_shared<Pentagon<int>>(
        std::vector<Point<int>>{{0, 0}, {2, 0}, {3, 2}, {1, 4}, {-1, 2}}
    );
    
    arr.addFigure(pentagon);
    EXPECT_EQ(arr.getSize(), 1);
    
    arr.removeFigure(0);
    EXPECT_EQ(arr.getSize(), 0);
}

TEST(ArrayTest, AreaCalculation) {
    Array<double> arr;
    
    auto hexagon = std::make_shared<Hexagon<double>>(
        std::vector<Point<double>>{{0, 0}, {2, 0}, {3, 1}, {2, 2}, {0, 2}, {-1, 1}}
    );
    
    arr.addFigure(hexagon);
    EXPECT_GT(arr.getAllArea(), 0);
}