#include <gtest/gtest.h>
#include "../include/pentagon.hpp"
#include "../include/hexagon.hpp"
#include "../include/octagon.hpp"

TEST(FigureTest, PentagonCreation) {
    Pentagon<int> pentagon({{0, 0}, {2, 0}, {3, 2}, {1, 4}, {-1, 2}});
    
    auto center = pentagon.center();
    EXPECT_GE(center.getX(), -1);
    EXPECT_LE(center.getX(), 3);
    
    EXPECT_GT(pentagon.area(), 0);
}

TEST(FigureTest, HexagonArea) {
    Hexagon<double> hexagon({{0, 0}, {2, 0}, {3, 1}, {2, 2}, {0, 2}, {-1, 1}});
    
    double area = hexagon.area();
    EXPECT_GT(area, 0);
    EXPECT_LT(area, 100); 
}

TEST(FigureTest, ComparisonOperators) {
    Pentagon<int> p1({{0, 0}, {2, 0}, {3, 2}, {1, 4}, {-1, 2}});
    Pentagon<int> p2({{0, 0}, {2, 0}, {3, 2}, {1, 4}, {-1, 2}});
    
    EXPECT_DOUBLE_EQ(p1.area(), p2.area());
}