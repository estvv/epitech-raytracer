#include <cstdint>
#include <criterion/criterion.h>
#include "Point3D.hpp"
#include "Vector3D.hpp"

using namespace RayTracer::Math;

Test(Point3D, constructors_and_getters) {
    Point3D p(1.0, 2.0, 3.0);

    cr_assert_eq(p.getX(), 1.0);
    cr_assert_eq(p.getY(), 2.0);
    cr_assert_eq(p.getZ(), 3.0);
}

Test(Point3D, equality) {
    Point3D p1(1.0, 2.0, 3.0);
    Point3D p2(1.0, 2.0, 3.0);
    Point3D p3(3.0, 2.0, 1.0);

    cr_assert(p1 == p2);
    cr_assert(p1 != p3);
}

Test(Point3D, add_vector) {
    Point3D p(1.0, 2.0, 3.0);
    Vector3D v(1.0, 0.0, -1.0);
    Point3D result = p + v;

    cr_assert_eq(result.getX(), 2.0);
    cr_assert_eq(result.getY(), 2.0);
    cr_assert_eq(result.getZ(), 2.0);
}

Test(Point3D, sub_vector) {
    Point3D p(1.0, 2.0, 3.0);
    Vector3D v(0.5, 1.0, 1.5);
    Point3D result = p - v;

    cr_assert_float_eq(result.getX(), 0.5, 0.0001);
    cr_assert_float_eq(result.getY(), 1.0, 0.0001);
    cr_assert_float_eq(result.getZ(), 1.5, 0.0001);
}

Test(Point3D, sub_point_returns_vector) {
    Point3D p1(2.0, 3.0, 5.0);
    Point3D p2(1.0, 1.0, 1.0);
    Vector3D result = p1 - p2;

    cr_assert_eq(result.getX(), 1.0);
    cr_assert_eq(result.getY(), 2.0);
    cr_assert_eq(result.getZ(), 4.0);
}
