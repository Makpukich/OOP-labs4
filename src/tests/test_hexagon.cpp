#include <gtest/gtest.h>
#include <cmath>
#include "../include/hexagon.hpp"

TEST(HexagonTest, ConstructorAndVertices) {
    Hexagon<int> hexagon({{0, 0}, {2, 0}, {3, 1}, {2, 2}, {0, 2}, {-1, 1}});
    
    auto vertices = hexagon.getVertices();
    EXPECT_EQ(vertices.size(), 6);
    
    EXPECT_EQ(vertices[0].getX(), 0);
    EXPECT_EQ(vertices[0].getY(), 0);
    EXPECT_EQ(vertices[5].getX(), -1);
    EXPECT_EQ(vertices[5].getY(), 1);
}

TEST(HexagonTest, CenterCalculation) {
    Hexagon<double> hexagon({{0.0, 0.0}, {4.0, 0.0}, {6.0, 2.0}, {4.0, 4.0}, {0.0, 4.0}, {-2.0, 2.0}});
    
    auto center = hexagon.center();

    double expected_x = (0.0 + 4.0 + 6.0 + 4.0 + 0.0 + (-2.0)) / 6.0;
    double expected_y = (0.0 + 0.0 + 2.0 + 4.0 + 4.0 + 2.0) / 6.0;
    
    EXPECT_DOUBLE_EQ(center.getX(), expected_x);
    EXPECT_DOUBLE_EQ(center.getY(), expected_y);
}

TEST(HexagonTest, AreaCalculation) {
    Hexagon<double> hexagon({
        {2.0, 0.0},
        {1.0, std::sqrt(3.0)},
        {-1.0, std::sqrt(3.0)},
        {-2.0, 0.0},
        {-1.0, -std::sqrt(3.0)},
        {1.0, -std::sqrt(3.0)}
    });
    
    double area = hexagon.area();
    double expected_area = 6.0 * (std::sqrt(3.0) / 4.0) * 4.0; 
    
    EXPECT_NEAR(area, expected_area, 0.001);
}

TEST(HexagonTest, RegularHexagonArea) {
    Hexagon<double> hexagon({
        {2.0, 0.0},
        {1.0, 1.732},  
        {-1.0, 1.732},
        {-2.0, 0.0},
        {-1.0, -1.732},
        {1.0, -1.732}
    });
    
    double area = hexagon.area();
    EXPECT_NEAR(area, 10.392, 0.01); 
}

TEST(HexagonTest, ComparisonOperators) {
    Hexagon<int> hexagon1({{0, 0}, {2, 0}, {3, 1}, {2, 2}, {0, 2}, {-1, 1}});
    Hexagon<int> hexagon2({{0, 0}, {2, 0}, {3, 1}, {2, 2}, {0, 2}, {-1, 1}});
    Hexagon<int> hexagon3({{1, 1}, {3, 1}, {4, 2}, {3, 3}, {1, 3}, {0, 2}});
    
    EXPECT_TRUE(hexagon1 == hexagon2);
    EXPECT_FALSE(hexagon1 == hexagon3);
    EXPECT_TRUE(hexagon1 != hexagon3);
}

TEST(HexagonTest, CopyAndAssignment) {
    Hexagon<int> hexagon1({{0, 0}, {2, 0}, {3, 1}, {2, 2}, {0, 2}, {-1, 1}});
    
    Hexagon<int> hexagon2 = hexagon1;
    EXPECT_EQ(hexagon1.area(), hexagon2.area());
    
    Hexagon<int> hexagon3({{1, 1}, {2, 1}, {3, 2}, {2, 3}, {1, 3}, {0, 2}});
    hexagon3 = hexagon1;
    EXPECT_EQ(hexagon1.area(), hexagon3.area());
}

TEST(HexagonTest, InvalidConstructor) {
    EXPECT_THROW({
        Hexagon<int> hexagon({{0, 0}, {2, 0}, {3, 1}}); 
    }, std::invalid_argument);
}

TEST(HexagonTest, OutputStream) {
    Hexagon<int> hexagon({{0, 0}, {2, 0}, {3, 1}, {2, 2}, {0, 2}, {-1, 1}});
    
    std::stringstream ss;
    ss << "Hexagon: ";
    hexagon.print(ss);
    
    std::string output = ss.str();
    EXPECT_TRUE(output.find("Hexagon vertices") != std::string::npos);
    EXPECT_TRUE(output.find("(2, 0)") != std::string::npos);
}

TEST(HexagonTest, ZeroAreaHexagon) {
    Hexagon<int> hexagon({{0, 0}, {1, 0}, {2, 0}, {3, 0}, {4, 0}, {5, 0}});
    
    EXPECT_EQ(hexagon.area(), 0);
}

TEST(HexagonTest, BoundingBox) {
    Hexagon<int> hexagon({{0, 0}, {5, 0}, {7, 3}, {5, 6}, {0, 6}, {-2, 3}});
    
    auto vertices = hexagon.getVertices();
    int min_x = vertices[0].getX();
    int max_x = vertices[0].getX();
    int min_y = vertices[0].getY();
    int max_y = vertices[0].getY();
    
    for (const auto& v : vertices) {
        min_x = std::min(min_x, v.getX());
        max_x = std::max(max_x, v.getX());
        min_y = std::min(min_y, v.getY());
        max_y = std::max(max_y, v.getY());
    }
    
    EXPECT_EQ(min_x, -2);
    EXPECT_EQ(max_x, 7);
    EXPECT_EQ(min_y, 0);
    EXPECT_EQ(max_y, 6);
}