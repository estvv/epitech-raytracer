/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** Equation.cpp
*/

#include "Equation.hpp"

// Functions
std::vector<double> RayTracer::Math::Equation::solveQuadratic(double a, double b, double c)
{
    std::vector<double> roots;
    if (RayTracer::Math::Equation::isZero(a)) {
        if (!RayTracer::Math::Equation::isZero(b)) {
            roots.push_back(-c / b);
        }
        return roots;
    }

    double discriminant = b * b - 4 * a * c;
    if (discriminant < 0)
        return roots;
    double sqrtD = std::sqrt(discriminant);
    double t1 = (-b - sqrtD) / (2 * a);
    double t2 = (-b + sqrtD) / (2 * a);

    roots.push_back(t1);
    if (!RayTracer::Math::Equation::isZero(t1 - t2))
        roots.push_back(t2);
    return roots;
}

std::vector<double> RayTracer::Math::Equation::solveCubic(double a, double b, double c, double d)
{
    std::vector<double> roots;

    // If a == 0, it's a quadratic
    if (RayTracer::Math::Equation::isZero(a)) {
        return RayTracer::Math::Equation::solveQuadratic(b, c, d);
    }

    // Normalize the equation: x^3 + px^2 + qx + r = 0
    const double A = b / a;
    const double B = c / a;
    const double C = d / a;

    const double p = (3 * B - A * A) / 3.0;
    const double q = (2 * A * A * A - 9 * A * B + 27 * C) / 27.0;
    const double discriminant = (q * q) / 4 + (p * p * p) / 27;

    const double A_div_3 = A / 3.0;

    if (discriminant > EPSILON) {
        // One real root
        const double sqrtD = std::sqrt(discriminant);
        const double u = Equation::cbrt_safe(-q / 2 + sqrtD);
        const double v = Equation::cbrt_safe(-q / 2 - sqrtD);
        roots.push_back(u + v - A_div_3);
    } else if (discriminant < -EPSILON) {
        // Three real roots (trigonometric solution)
        const double phi = std::acos(-q / (2 * std::sqrt(-p * p * p / 27)));
        const double t = 2 * std::sqrt(-p / 3);

        roots.push_back(t * std::cos(phi / 3) - A_div_3);
        roots.push_back(t * std::cos((phi + 2 * M_PI) / 3) - A_div_3);
        roots.push_back(t * std::cos((phi + 4 * M_PI) / 3) - A_div_3);
    } else {
        // Discriminant ~ 0 (multiple roots)
        const double u = Equation::cbrt_safe(-q / 2);
        roots.push_back(2 * u - A_div_3);
        roots.push_back(-u - A_div_3);
        // The third root is the same as the second one (double root)
    }

    return roots;
}

std::vector<double> RayTracer::Math::Equation::solveQuartic(double a, double b, double c, double d, double e)
{
    std::vector<double> roots;

    if (RayTracer::Math::Equation::isZero(a)) {
        // Reduce to cubic
        return Equation::solveCubic(b, c, d, e);
    }

    // Normalize coefficients
    b /= a;
    c /= a;
    d /= a;
    e /= a;

    double bb = std::pow(b, 2);
    double p = (8.0f * c - 3.0f * bb) / 8.0f;
    double q = (8.0f * d - 4.0f * c * b + bb * b) / 8.0f;
    double r = (256.0f * e - 64.0f * d * b + 16.0f * c * bb - 3.0f * bb * bb) / 256.0f;

    double ra = 2.0f * p;
    double rb = p * p - 4.0f * r;
    double rc = -q * q;

    double ru = ra / 3.0f;
    double rp = rb - ra * ru;
    double rq = rc - (rb - 2.0f * ra * ra / 9.0f) * ru;

    double lambda;
    double rh = 0.25f * rq * rq + rp * rp * rp / 27.0f;

    if (rh > 0.0f) {
        rh = std::sqrt(rh);
        double ro = -0.5f * rq;
        lambda = cbrt_safe(ro - rh) + cbrt_safe(ro + rh) - ru;
    } else {
        double rm = std::sqrt(-rp / 3.0f);
        lambda = -2.0f * rm * std::sin(std::asin(1.5f * rq / (rp * rm)) / 3.0f) - ru;
    }

    // Newton-Raphson refinement with convergence check
    const double tolerance = 1e-6;
    for (int i = 0; i < 2; ++i) {
        double a_2 = ra + lambda;
        double a_1 = rb + lambda * a_2;
        double b_2 = a_2 + lambda;

        double f = rc + lambda * a_1;
        double f1 = a_1 + lambda * b_2;

        double delta = f / f1;
        lambda -= delta;

        if (std::fabs(delta) < tolerance) {
            break; // Terminate early if the solution stabilizes
        }
    }

    if (lambda < 0.0f)
        return roots;

    double t = std::sqrt(lambda);
    double alpha = 2.0f * q / t;
    double beta = lambda + ra;

    double u = 0.25f * b;
    double half_t = 0.5f * t;

    double z = -alpha - beta;
    if (z > 0.0f) {
        double sqrt_z = 0.5f * std::sqrt(z);
        double h = +half_t - u;
        roots.push_back(h + sqrt_z);
        roots.push_back(h - sqrt_z);
    }

    double w = +alpha - beta;
    if (w > 0.0f) {
        double sqrt_w = 0.5f * std::sqrt(w);
        double h = -half_t - u;
        roots.push_back(h + sqrt_w);
        roots.push_back(h - sqrt_w);
    }

    return roots;
}

bool RayTracer::Math::Equation::isZero(double a)
{
    return std::fabs(a) < EPSILON;
}

double RayTracer::Math::Equation::cbrt_safe(double x)
{
    return (x >= 0) ? std::cbrt(x) : -std::cbrt(-x);
}