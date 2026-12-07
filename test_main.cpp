#include <gtest/gtest.h>
#include "lib/Integration.h"
#include "lib/Grid.h"
#include <cmath>


Grid g1d{{0, 1}, {100}};


Grid g2d{{0, 1, 0, 1}, {100, 100}};

Grid g3d{{0, 1, 0, 1, 0, 1}, {50, 50, 50}};

TEST(IntegrationTest, Midpoint_1D_Constant) {
    Functions f([](const Point &) { return Point{3.0}; });
    Midpoint m(g1d, f);
    Point r = m.Integrate();
    EXPECT_NEAR(r[0], 3.0, 1e-12);
}

TEST(IntegrationTest, Midpoint_1D_Linear) {
    Functions f([](const Point &p) { return Point{p[0]}; });
    Midpoint m(g1d, f);
    EXPECT_NEAR(m.Integrate()[0], 0.5, 1e-4);
}

TEST(IntegrationTest, Midpoint_1D_Quadratic) {
    Functions f([](const Point &p) { return Point{p[0] * p[0]}; });
    Midpoint m(g1d, f);
    EXPECT_NEAR(m.Integrate()[0], 1.0 / 3.0, 1e-4);
}

TEST(IntegrationTest, Trapezoidal_1D_Linear) {
    Functions f([](const Point &p) { return Point{p[0]}; });
    Trapezoidal t(g1d, f);
    EXPECT_NEAR(t.Integrate()[0], 0.5, 1e-12);
}

TEST(IntegrationTest, Trapezoidal_1D_Quadratic) {
    Functions f([](const Point &p) { return Point{p[0] * p[0]}; });
    Trapezoidal t(g1d, f);
    EXPECT_NEAR(t.Integrate()[0], 1.0 / 3.0, 1e-4);
}

TEST(IntegrationTest, Simpson_1D_Quadratic) {
    Functions f([](const Point &p) { return Point{p[0] * p[0]}; });
    Simpson s(g1d, f);
    EXPECT_NEAR(s.Integrate()[0], 1.0 / 3.0, 1e-12);
}

TEST(IntegrationTest, Simpson_1D_Cubic) {
    Functions f([](const Point &p) { return Point{p[0] * p[0] * p[0]}; });
    Simpson s(g1d, f);
    EXPECT_NEAR(s.Integrate()[0], 0.25, 1e-12);
}

TEST(IntegrationTest, Simpson_1D_RejectsOddCells) {
    Grid oddGrid{{0.0, 1.0}, {5}};
    Functions f([](const Point &p) { return Point{p[0]}; });
    Simpson s(oddGrid, f);
    EXPECT_THROW(s.Integrate(), std::invalid_argument);
}


// 2D TESTS

TEST(IntegrationTest, Midpoint_2D_Constant) {
    Functions f([](const Point &) { return Point{2.0}; });
    Midpoint m(g2d, f);
    EXPECT_NEAR(m.Integrate()[0], 2.0, 1e-12);
}

TEST(IntegrationTest, Midpoint_2D_Linear) {
    Functions f([](const Point &p) { return Point{p[0] + p[1]}; });
    Midpoint m(g2d, f);
    EXPECT_NEAR(m.Integrate()[0], 1.0, 1e-6);
}

TEST(IntegrationTest, Trapezoidal_2D_Linear) {
    Functions f([](const Point &p) { return Point{p[0] + p[1]}; });
    Trapezoidal t(g2d, f);
    EXPECT_NEAR(t.Integrate()[0], 1.0, 1e-10);
}

TEST(IntegrationTest, Trapezoidal_2D_Bilinear) {
    Functions f([](const Point &p) { return Point{p[0] * p[1]}; });
    Trapezoidal t(g2d, f);
    EXPECT_NEAR(t.Integrate()[0], 0.25, 1e-10);
}

TEST(IntegrationTest, Simpson_2D_Bilinear) {
    Functions f([](const Point &p) { return Point{p[0] * p[1]}; });
    Simpson s(g2d, f);
    EXPECT_NEAR(s.Integrate()[0], 0.25, 1e-12);
}

TEST(IntegrationTest, Midpoint_3D_Constant) {
    Functions f([](const Point &) { return Point{1.0}; });
    Midpoint m(g3d, f);
    EXPECT_NEAR(m.Integrate()[0], 1.0, 1e-12);
}

TEST(IntegrationTest, Midpoint_3D_Linear) {
    Functions f([](const Point &p) { return Point{p[0] + p[1] + p[2]}; });
    Midpoint m(g3d, f);
    EXPECT_NEAR(m.Integrate()[0], 1.5, 1e-4);
}

TEST(IntegrationTest, Trapezoidal_3D_Trilinear) {
    Functions f([](const Point &p) { return Point{p[0] * p[1] * p[2]}; });
    Trapezoidal t(g3d, f);
    EXPECT_NEAR(t.Integrate()[0], 0.125, 1e-8);
}

TEST(IntegrationTest, Simpson_3D_Trilinear) {
    Functions f([](const Point &p) { return Point{p[0] * p[1] * p[2]}; });
    Simpson s(g3d, f);
    EXPECT_NEAR(s.Integrate()[0], 0.125, 1e-12);
}

TEST(IntegrationTest, Midpoint_1D_VectorValued) {
    Functions f([](const Point &p) {
        double x = p[0];
        return Point{x, x * x, x * x * x};
    });
    Midpoint m(g1d, f);
    Point r = m.Integrate();
    EXPECT_NEAR(r[0], 0.5, 1e-4);
    EXPECT_NEAR(r[1], 1.0/3.0, 1e-4);
    EXPECT_NEAR(r[2], 0.25, 1e-4);
}

TEST(IntegrationTest, Simpson_1D_VectorValued) {
    Functions f([](const Point &p) {
        double x = p[0];
        return Point{x, x * x, x * x * x};
    });
    Simpson s(g1d, f);
    Point r = s.Integrate();
    EXPECT_NEAR(r[0], 0.5, 1e-12);
    EXPECT_NEAR(r[1], 1.0/3.0, 1e-12);
    EXPECT_NEAR(r[2], 0.25, 1e-12);
}


// CIRCLE / JACOBIAN TESTS


TEST(CircleIntegrationTest, Midpoint_2D_AreaOfDisk) {
    Circle disk({0.0, 0.0}, {100, 100}, 1.0);
    Functions one([](const Point &) { return Point{1.0}; });
    Midpoint m(disk, one);
    EXPECT_NEAR(m.Integrate()[0], M_PI, 1e-4);
}

TEST(CircleIntegrationTest, Trapezoidal_2D_AreaOfDisk) {
    Circle disk({0.0, 0.0}, {100, 100}, 1.0);
    Functions one([](const Point &) { return Point{1.0}; });
    Trapezoidal t(disk, one);
    EXPECT_NEAR(t.Integrate()[0], M_PI, 1e-4);
}

TEST(CircleIntegrationTest, Simpson_2D_AreaOfDisk) {
    Circle disk({0.0, 0.0}, {100, 100}, 1.0);
    Functions one([](const Point &) { return Point{1.0}; });
    Simpson s(disk, one);
    EXPECT_NEAR(s.Integrate()[0], M_PI, 1e-8);
}


TEST(CircleIntegrationTest, Jacobian_2D_IsRadius) {
    Circle disk({0.0, 0.0}, {10, 10}, 1.0);
    Point p{0.5, 0.0};
    EXPECT_NEAR(disk.Jacobian(p), 0.5, 1e-12);
}

TEST(GridJacobianTest, Cartesian_IsOne) {
    Grid g{{0.0, 1.0}, {10}};
    EXPECT_DOUBLE_EQ(g.Jacobian(Point{0.42}), 1.0);
}
