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
    EXPECT_NEAR(r[0], 3.0, 0);
}

TEST(IntegrationTest, Midpoint_1D_Linear) {
    Functions f([](const Point &p) { return Point{p[0]}; });
    Midpoint m(g1d, f);
    EXPECT_NEAR(m.Integrate()[0], 0.5, 0);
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

TEST(SphereJabobianTest, Jacobian_3D_IsRadius) {
    Circle sphere({0, 0, 0}, {10, 10, 10}, 1.0);
    Point p{0.5, 0, 0};
    EXPECT_NEAR(sphere.Jacobian(p), 0.25, 1e-10);
}


TEST(CircleIntegrationTest, Simpson_2D_NonUnitRadiusDisk) {
    double R = 2.5;
    Circle disk({0.0, 0.0}, {100, 100}, R);
    Functions one([](const Point &) { return Point{1.0}; });
    Simpson s(disk, one);
    // Area = pi * R^2 = 6.25 * pi
    EXPECT_NEAR(s.Integrate()[0], M_PI * R * R, 1e-7);
}

TEST(CircleIntegrationTest, Simpson_2D_ShiftedCenterDisk) {
    double R = 1.5;
    Circle disk({3.0, -4.0}, {100, 100}, R);
    Functions one([](const Point &) { return Point{1.0}; });
    Simpson s(disk, one);
    // Translation should not change the area: pi * R^2
    EXPECT_NEAR(s.Integrate()[0], M_PI * R * R, 1e-7);
}

TEST(CircleIntegrationTest, Simpson_2D_RadialSquared_PolarMomentOfInertia) {
    double R = 2.0;
    Circle disk({0.0, 0.0}, {100, 100}, R);
    // \iint_D r^2 dA = \int_0^{2\pi} \int_0^R r^3 dr d\theta = \frac{\pi}{2} R^4 = 8\pi
    Functions f([](const Point &p) {
        double x = p[0];
        double y = p[1];
        return Point{x * x + y * y};
    });
    Simpson s(disk, f);
    EXPECT_NEAR(s.Integrate()[0], 0.5 * M_PI * std::pow(R, 4), 1e-7);
}

TEST(CircleIntegrationTest, Simpson_2D_GaussianOverDisk) {
    double R = 2.0;
    Circle disk({0.0, 0.0}, {100, 100}, R);
    // \iint_D e^{-r^2} dA = \int_0^{2\pi} \int_0^R e^{-r^2} r dr d\theta = \pi (1 - e^{-R^2})
    Functions f([](const Point &p) {
        double x = p[0];
        double y = p[1];
        return Point{std::exp(-x * x - y * y)};
    });
    Simpson s(disk, f);
    EXPECT_NEAR(s.Integrate()[0], M_PI * (1.0 - std::exp(-R * R)), 1e-7);
}

TEST(CircleIntegrationTest, Simpson_2D_AngularOscillationZeroMean) {
    Circle disk({0.0, 0.0}, {100, 100}, 1.0);
    // \iint_D r \cos(\theta) dA = 0 by symmetry
    Functions f([](const Point &p) {
        return Point{p[0] * std::cos(p[1])};
    });
    Simpson s(disk, f);
    EXPECT_NEAR(s.Integrate()[0], 0.0, 1e-10);
}

TEST(CircleIntegrationTest, Simpson_2D_VectorValuedMoments) {
    double R = 1.0;
    Circle disk({0.0, 0.0}, {100, 100}, R);
    // Component 0: 1 -> \pi
    // Component 1: r -> 2\pi / 3
    // Component 2: r^2 -> \pi / 2
    Functions f([](const Point &p) {
        double x = p[0];
        double y = p[1];
        double r = std::sqrt(x * x + y * y);
        return Point{1.0, r, r * r};
    });
    Simpson s(disk, f);
    Point res = s.Integrate();
    EXPECT_NEAR(res[0], M_PI, 1e-8);
    EXPECT_NEAR(res[1], 2.0 * M_PI / 3.0, 1e-8);
    EXPECT_NEAR(res[2], M_PI / 2.0, 1e-8);
}

TEST(CircleIntegrationTest, Simpson_2D_RejectsOddCells) {
    Circle disk({0.0, 0.0}, {51, 50}, 1.0);
    Functions one([](const Point &) { return Point{1.0}; });
    Simpson s(disk, one);
    EXPECT_THROW(s.Integrate(), std::invalid_argument);
}


// 3D SPHERICAL DOMAIN TESTS

TEST(SphereIntegrationTest, Midpoint_3D_VolumeOfBall) {
    Circle sphere({0.0, 0.0, 0.0}, {40, 40, 40}, 1.0);
    Functions one([](const Point &) { return Point{1.0}; });
    Midpoint m(sphere, one);
    EXPECT_NEAR(m.Integrate()[0], 4.0 / 3.0 * M_PI, 1e-2);
}

TEST(SphereIntegrationTest, Trapezoidal_3D_VolumeOfBall) {
    Circle sphere({0.0, 0.0, 0.0}, {40, 40, 40}, 1.0);
    Functions one([](const Point &) { return Point{1.0}; });
    Trapezoidal t(sphere, one);
    EXPECT_NEAR(t.Integrate()[0], 4.0 / 3.0 * M_PI, 1e-2);
}

TEST(SphereIntegrationTest, Simpson_3D_VolumeOfBall) {
    Circle sphere({0.0, 0.0, 0.0}, {40, 40, 40}, 1.0);
    Functions one([](const Point &) { return Point{1.0}; });
    Simpson s(sphere, one);
    EXPECT_NEAR(s.Integrate()[0], 4.0 / 3.0 * M_PI, 1e-6);
}

TEST(SphereIntegrationTest, Simpson_3D_NonUnitRadiusBall) {
    double R = 2.0;
    Circle sphere({0.0, 0.0, 0.0}, {40, 40, 40}, R);
    Functions one([](const Point &) { return Point{1.0}; });
    Simpson s(sphere, one);
    // Volume = 4/3 * pi * R^3 = 32/3 * pi
    EXPECT_NEAR(s.Integrate()[0], (4.0 / 3.0) * M_PI * std::pow(R, 3), 1e-5);
}

TEST(SphereIntegrationTest, Simpson_3D_ShiftedCenterBall) {
    double R = 1.5;
    Circle sphere({-2.0, 5.0, 1.0}, {40, 40, 40}, R);
    Functions one([](const Point &) { return Point{1.0}; });
    Simpson s(sphere, one);
    EXPECT_NEAR(s.Integrate()[0], (4.0 / 3.0) * M_PI * std::pow(R, 3), 1e-5);
}

TEST(SphereIntegrationTest, Simpson_3D_RadialSquared) {
    double R = 1.5;
    Circle sphere({0.0, 0.0, 0.0}, {40, 40, 40}, R);
    // \iiint_B r^2 dV = 4\pi \int_0^R r^4 dr = \frac{4\pi}{5} R^5
    Functions f([](const Point &p) {
        double x = p[0];
        double y = p[1];
        double z = p[2];
        return Point{x * x + y * y + z * z};
    });
    Simpson s(sphere, f);
    EXPECT_NEAR(s.Integrate()[0], (4.0 / 5.0) * M_PI * std::pow(R, 5), 1e-5);
}

TEST(SphereIntegrationTest, Simpson_3D_LinearZCoordinateZeroMean) {
    Circle sphere({0.0, 0.0, 0.0}, {40, 40, 40}, 1.0);
    // \iiint_B z dV = \iiint_B r \cos(\theta) dV = 0 by symmetry
    Functions f([](const Point &p) {
        return Point{p[0] * std::cos(p[1])};
    });
    Simpson s(sphere, f);
    EXPECT_NEAR(s.Integrate()[0], 0.0, 1e-8);
}


TEST(SphereIntegrationTest, Simpson_3D_VectorValuedMoments) {
    Circle sphere({0.0, 0.0, 0.0}, {80, 80, 80}, 1.0);
    // Component 0: 1 -> 4\pi / 3
    // Component 1: r -> \pi
    // Component 2: r^2 -> 4\pi / 5
    Functions f([](const Point &p) {
        double r = std::sqrt(p[0]*p[0]+p[1]*p[1]+p[2]*p[2]);
        return Point{1.0, r, r * r};
    });
    Simpson s(sphere, f);
    Point res = s.Integrate();
    EXPECT_NEAR(res[0], 4.0 * M_PI / 3.0, 1e-6);
    EXPECT_NEAR(res[1], M_PI, 1e-6);
    EXPECT_NEAR(res[2], 4.0 * M_PI / 5.0, 1e-6);
}

TEST(SphereIntegrationTest, Simpson_3D_RejectsOddCells) {
    Circle sphere({0.0, 0.0, 0.0}, {20, 21, 20}, 1.0);
    Functions one([](const Point &) { return Point{1.0}; });
    Simpson s(sphere, one);
    EXPECT_THROW(s.Integrate(), std::invalid_argument);
}
