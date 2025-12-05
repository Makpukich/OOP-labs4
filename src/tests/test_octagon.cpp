#include <gtest/gtest.h>
#include <cmath>
#include "../include/octagon.hpp"

TEST(OctagonTest, ConstructorAndVertices) {
    Octagon<int> octagon({
        {0, 0}, {3, 0}, {5, 2}, {5, 5}, {3, 7}, {0, 7}, {-2, 5}, {-2, 2}
    });
    
    auto vertices = octagon.getVertices();
    EXPECT_EQ(vertices.size(), 8);
    
    EXPECT_EQ(vertices[0].getX(), 0);
    EXPECT_EQ(vertices[0].getY(), 0);
    EXPECT_EQ(vertices[7].getX(), -2);
    EXPECT_EQ(vertices[7].getY(), 2);
}

TEST(OctagonTest, CenterCalculation) {
    Octagon<double> octagon({
        {0.0, 0.0}, {4.0, 0.0}, {6.0, 2.0}, {6.0, 6.0},
        {4.0, 8.0}, {0.0, 8.0}, {-2.0, 6.0}, {-2.0, 2.0}
    });
    
    auto center = octagon.center();
    
    double expected_x = (0.0 + 4.0 + 6.0 + 6.0 + 4.0 + 0.0 + (-2.0) + (-2.0)) / 8.0;
    double expected_y = (0.0 + 0.0 + 2.0 + 6.0 + 8.0 + 8.0 + 6.0 + 2.0) / 8.0;
    
    EXPECT_DOUBLE_EQ(center.getX(), expected_x);
    EXPECT_DOUBLE_EQ(center.getY(), expected_y);
}

TEST(OctagonTest, AreaCalculation) {
    Octagon<double> octagon({
        {0.0, 0.0}, {4.0, 0.0}, {5.0, 1.0}, {5.0, 3.0},
        {4.0, 4.0}, {0.0, 4.0}, {-1.0, 3.0}, {-1.0, 1.0}
    });
    
    double area = octagon.area();

    double expected_area = 16.0 - 4 * 0.5;
    
    EXPECT_NEAR(area, expected_area, 0.001);
}

TEST(OctagonTest, RegularOctagonArea) {
    double side = 1.0;
    double r = side / (2 * sin(M_PI / 8)); 
    
    std::vector<std::pair<double, double>> points;
    for (int i = 0; i < 8; ++i) {
        double angle = i * M_PI / 4;
        points.push_back({r * cos(angle), r * sin(angle)});
    }
    
    Octagon<double> octagon(points);

    double expected_area = 2.0 * (1.0 + sqrt(2.0)) * side * side;
    
    EXPECT_NEAR(octagon.area(), expected_area, 0.001);
}

TEST(OctagonTest, DoubleConversionOperator) {
    Octagon<float> octagon({
        {0.0f, 0.0f}, {2.0f, 0.0f}, {3.0f, 1.0f}, {3.0f, 3.0f},
        {2.0f, 4.0f}, {0.0f, 4.0f}, {-1.0f, 3.0f}, {-1.0f, 1.0f}
    });
    
    double area_direct = octagon.area();
    double area_cast = static_cast<double>(octagon);
    
    EXPECT_FLOAT_EQ(area_direct, area_cast);
}

TEST(OctagonTest, EqualityAndInequality) {
    Octagon<int> octagon1({
        {0, 0}, {2, 0}, {3, 1}, {3, 3},
        {2, 4}, {0, 4}, {-1, 3}, {-1, 1}
    });
    
    Octagon<int> octagon2({
        {0, 0}, {2, 0}, {3, 1}, {3, 3},
        {2, 4}, {0, 4}, {-1, 3}, {-1, 1}
    });
    
    Octagon<int> octagon3({
        {1, 1}, {3, 1}, {4, 2}, {4, 4},
        {3, 5}, {1, 5}, {0, 4}, {0, 2}
    });
    
    EXPECT_TRUE(octagon1 == octagon2);
    EXPECT_FALSE(octagon1 == octagon3);
    EXPECT_TRUE(octagon1 != octagon3);
}

TEST(OctagonTest, PrintMethodOutput) {
    Octagon<int> octagon({
        {0, 0}, {1, 0}, {2, 1}, {2, 2},
        {1, 3}, {0, 3}, {-1, 2}, {-1, 1}
    });
    
    std::ostringstream oss;
    octagon.print(oss);
    std::string output = oss.str();
    
    EXPECT_TRUE(output.find("Octagon vertices") != std::string::npos);
    EXPECT_TRUE(output.find("(0, 0)") != std::string::npos);
    EXPECT_TRUE(output.find("(-1, 1)") != std::string::npos);
}

TEST(OctagonTest, InvalidConstructorThrows) {
    EXPECT_THROW({
        Octagon<int> octagon({{0, 0}, {1, 0}, {2, 1}}); 
    }, std::invalid_argument);
    
    EXPECT_THROW({
        Octagon<int> octagon({}); 
    }, std::invalid_argument);
}

TEST(OctagonTest, MoveConstructorAndAssignment) {
    Octagon<double> octagon1({
        {0.0, 0.0}, {2.0, 0.0}, {3.0, 1.0}, {3.0, 3.0},
        {2.0, 4.0}, {0.0, 4.0}, {-1.0, 3.0}, {-1.0, 1.0}
    });
    
    double original_area = octagon1.area();

    Octagon<double> octagon2 = std::move(octagon1);
    EXPECT_NEAR(octagon2.area(), original_area, 0.001);

    Octagon<double> octagon3({
        {1.0, 1.0}, {3.0, 1.0}, {4.0, 2.0}, {4.0, 4.0},
        {3.0, 5.0}, {1.0, 5.0}, {0.0, 4.0}, {0.0, 2.0}
    });
    
    octagon3 = std::move(octagon2);
    EXPECT_NEAR(octagon3.area(), original_area, 0.001);
}

TEST(OctagonTest, GetVerticesConsistency) {
    Octagon<int> octagon({
        {0, 0}, {4, 0}, {6, 2}, {6, 6},
        {4, 8}, {0, 8}, {-2, 6}, {-2, 2}
    });
    
    auto vertices1 = octagon.getVertices();
    auto vertices2 = octagon.getVertices();
    
    EXPECT_EQ(vertices1.size(), vertices2.size());
    
    for (size_t i = 0; i < vertices1.size(); ++i) {
        EXPECT_EQ(vertices1[i].getX(), vertices2[i].getX());
        EXPECT_EQ(vertices1[i].getY(), vertices2[i].getY());
    }
}

TEST(OctagonTest, SymmetricOctagon) {
    Octagon<int> octagon({
        {-3, -1}, {-1, -3}, {1, -3}, {3, -1},
        {3, 1}, {1, 3}, {-1, 3}, {-3, 1}
    });
    
    auto center = octagon.center();
    EXPECT_EQ(center.getX(), 0);
    EXPECT_EQ(center.getY(), 0);

    EXPECT_GT(octagon.area(), 0);
}