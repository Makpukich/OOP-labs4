#include <gtest/gtest.h>
#include <cmath>
#include "../include/pentagon.hpp"

TEST(PentagonTest, ConstructorAndVertices) {
    Pentagon<int> pentagon({{0, 0}, {2, 0}, {3, 2}, {1, 4}, {-1, 2}});
    
    auto vertices = pentagon.getVertices();
    EXPECT_EQ(vertices.size(), 5);
    
    EXPECT_EQ(vertices[0].getX(), 0);
    EXPECT_EQ(vertices[0].getY(), 0);
    EXPECT_EQ(vertices[4].getX(), -1);
    EXPECT_EQ(vertices[4].getY(), 2);
}

TEST(PentagonTest, CenterCalculation) {
    Pentagon<int> pentagon({{0, 0}, {10, 0}, {12, 6}, {5, 10}, {-2, 6}});
    
    auto center = pentagon.center();

    EXPECT_EQ(center.getX(), (0 + 10 + 12 + 5 + (-2)) / 5);
    EXPECT_EQ(center.getY(), (0 + 0 + 6 + 10 + 6) / 5);
}

TEST(PentagonTest, AreaCalculation) {
    Pentagon<double> pentagon({{0.0, 0.0}, {2.0, 0.0}, {3.0, 2.0}, {1.0, 4.0}, {-1.0, 2.0}});
    
    double area = pentagon.area();
    EXPECT_GT(area, 0.0);

    Pentagon<double> pentagon2({{0.0, 0.0}, {2.0, 0.0}, {2.0, 2.0}, {1.0, 3.0}, {0.0, 2.0}});
    EXPECT_NEAR(pentagon2.area(), 5.0, 0.1);
}

TEST(PentagonTest, DoubleConversion) {
    Pentagon<float> pentagon({{0.0f, 0.0f}, {2.0f, 0.0f}, {3.0f, 2.0f}, {1.0f, 4.0f}, {-1.0f, 2.0f}});
    
    double area1 = pentagon.area();
    double area2 = static_cast<double>(pentagon);
    
    EXPECT_DOUBLE_EQ(area1, area2);
}

TEST(PentagonTest, EqualityOperator) {
    Pentagon<int> pentagon1({{0, 0}, {2, 0}, {3, 2}, {1, 4}, {-1, 2}});
    Pentagon<int> pentagon2({{0, 0}, {2, 0}, {3, 2}, {1, 4}, {-1, 2}});
    Pentagon<int> pentagon3({{1, 1}, {3, 1}, {4, 3}, {2, 5}, {0, 3}});
    
    EXPECT_TRUE(pentagon1 == pentagon2);
    EXPECT_FALSE(pentagon1 == pentagon3);
    EXPECT_TRUE(pentagon1 != pentagon3);
}

TEST(PentagonTest, PrintMethod) {
    Pentagon<int> pentagon({{0, 0}, {2, 0}, {3, 2}, {1, 4}, {-1, 2}});
    
    std::stringstream ss;
    pentagon.print(ss);
    
    std::string output = ss.str();
    EXPECT_TRUE(output.find("Pentagon vertices") != std::string::npos);
    EXPECT_TRUE(output.find("(0, 0)") != std::string::npos);
}

TEST(PentagonTest, InvalidConstructor) {
    EXPECT_THROW({
        Pentagon<int> pentagon({{0, 0}, {2, 0}, {3, 2}}); 
    }, std::invalid_argument);
}

TEST(PentagonTest, MoveSemantics) {
    Pentagon<int> pentagon1({{0, 0}, {2, 0}, {3, 2}, {1, 4}, {-1, 2}});
    double area1 = pentagon1.area();

    Pentagon<int> pentagon2 = std::move(pentagon1);
    
    EXPECT_GT(pentagon2.area(), 0);
    EXPECT_NEAR(pentagon2.area(), area1, 0.001);
}

TEST(PentagonTest, DifferentScalarTypes) {
    Pentagon<int> pentagon_int({{0, 0}, {2, 0}, {3, 2}, {1, 4}, {-1, 2}});
    Pentagon<float> pentagon_float({{0.0f, 0.0f}, {2.0f, 0.0f}, {3.0f, 2.0f}, {1.0f, 4.0f}, {-1.0f, 2.0f}});
    Pentagon<double> pentagon_double({{0.0, 0.0}, {2.0, 0.0}, {3.0, 2.0}, {1.0, 4.0}, {-1.0, 2.0}});
    
    EXPECT_GT(pentagon_int.area(), 0);
    EXPECT_GT(pentagon_float.area(), 0.0f);
    EXPECT_GT(pentagon_double.area(), 0.0);
}