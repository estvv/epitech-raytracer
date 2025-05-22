#include <cstdint>
#include <criterion/criterion.h>
#include "Vector3D.hpp"

using namespace RayTracer::Math;

Test(Vector3D, constructors_and_getters) {
    Vector3D v(1.0, 2.0, 3.0);

    cr_assert_eq(v.getX(), 1.0);
    cr_assert_eq(v.getY(), 2.0);
    cr_assert_eq(v.getZ(), 3.0);
}

Test(Vector3D, equality) {
    Vector3D v1(1.0, 2.0, 3.0);
    Vector3D v2(1.0, 2.0, 3.0);
    Vector3D v3(3.0, 2.0, 1.0);

    cr_assert(v1 == v2);
    cr_assert(v1 != v3);
}

Test(Vector3D, addition) {
    Vector3D v1(1.0, 2.0, 3.0);
    Vector3D v2(3.0, 2.0, 1.0);
    Vector3D result = v1 + v2;

    cr_assert_eq(result.getX(), 4.0);
    cr_assert_eq(result.getY(), 4.0);
    cr_assert_eq(result.getZ(), 4.0);
}

Test(Vector3D, scalar_multiplication) {
    Vector3D v(1.0, 2.0, 3.0);
    Vector3D result = v * 2.0;

    cr_assert_eq(result.getX(), 2.0);
    cr_assert_eq(result.getY(), 4.0);
    cr_assert_eq(result.getZ(), 6.0);
}

Test(Vector3D, length) {
    Vector3D v(3.0, 4.0, 0.0);
    cr_assert_float_eq(v.length(), 5.0, 0.0001);
}

Test(Vector3D, dot_product) {
    Vector3D v1(1.0, 2.0, 3.0);
    Vector3D v2(4.0, -5.0, 6.0);
    cr_assert_float_eq(v1.dot(v2), 12.0, 0.0001);
}

Test(Vector3D, normalization) {
    Vector3D v(0.0, 3.0, 4.0);
    Vector3D norm = v.normalized();

    cr_assert_float_eq(norm.length(), 1.0, 0.0001);
    cr_assert_float_eq(norm.getX(), 0.0, 0.0001);
    cr_assert_float_eq(norm.getY(), 0.6, 0.0001);
    cr_assert_float_eq(norm.getZ(), 0.8, 0.0001);
}
