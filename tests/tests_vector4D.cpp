#include <cstdint>
#include <criterion/criterion.h>
#include "Vector4D.hpp"

using namespace RayTracer::Math;

Test(Vector4D, constructors_and_getters) {
    Vector4D v(1.0, 2.0, 3.0, 4.0);

    cr_assert_eq(v.getX(), 1.0);
    cr_assert_eq(v.getY(), 2.0);
    cr_assert_eq(v.getZ(), 3.0);
    cr_assert_eq(v.getW(), 4.0);
}

Test(Vector4D, equality) {
    Vector4D v1(1.0, 2.0, 3.0, 4.0);
    Vector4D v2(1.0, 2.0, 3.0, 4.0);
    Vector4D v3(0.0, 0.0, 0.0, 0.0);

    cr_assert(v1 == v2);
    cr_assert(v1 != v3);
}

Test(Vector4D, addition_operator) {
    Vector4D v1(1.0, 1.0, 1.0, 1.0);
    Vector4D v2(2.0, 3.0, 4.0, 5.0);
    Vector4D result = v1 + v2;

    cr_assert_eq(result.getX(), 3.0);
    cr_assert_eq(result.getY(), 4.0);
    cr_assert_eq(result.getZ(), 5.0);
    cr_assert_eq(result.getW(), 6.0);
}

Test(Vector4D, scalar_multiplication) {
    Vector4D v(1.0, 2.0, 3.0, 4.0);
    Vector4D result = v * 2.0;

    cr_assert_eq(result.getX(), 2.0);
    cr_assert_eq(result.getY(), 4.0);
    cr_assert_eq(result.getZ(), 6.0);
    cr_assert_eq(result.getW(), 8.0);
}

Test(Vector4D, division_operator) {
    Vector4D v(2.0, 4.0, 6.0, 8.0);
    Vector4D result = v / 2.0;

    cr_assert_eq(result.getX(), 1.0);
    cr_assert_eq(result.getY(), 2.0);
    cr_assert_eq(result.getZ(), 3.0);
    cr_assert_eq(result.getW(), 4.0);
}

Test(Vector4D, setters) {
    Vector4D v;
    v.setX(7.0);
    v.setY(8.0);
    v.setZ(9.0);
    v.setW(10.0);

    cr_assert_eq(v.getX(), 7.0);
    cr_assert_eq(v.getY(), 8.0);
    cr_assert_eq(v.getZ(), 9.0);
    cr_assert_eq(v.getW(), 10.0);
}

Test(Vector4D, index_operator) {
    Vector4D v(1.0, 2.0, 3.0, 4.0);
    cr_assert_eq(v[0], 1.0);
    cr_assert_eq(v[1], 2.0);
    cr_assert_eq(v[2], 3.0);
    cr_assert_eq(v[3], 4.0);
}
