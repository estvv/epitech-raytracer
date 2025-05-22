#include <cstdint>
#include <criterion/criterion.h>
#include "Rectangle3D.hpp"

using namespace RayTracer::Math;

Test(Rectangle3D, default_constructor)
{
    Rectangle3D rect;
    cr_assert_eq(rect.getOrigin().getX(), 0.0);
    cr_assert_eq(rect.getOrigin().getY(), 0.0);
    cr_assert_eq(rect.getOrigin().getZ(), 0.0);
}

Test(Rectangle3D, parameterized_constructor_and_getters)
{
    Point3D origin(1.0, 2.0, 3.0);
    Vector3D bottom(1.0, 0.0, 0.0);
    Vector3D left(0.0, 1.0, 0.0);

    Rectangle3D rect(origin, bottom, left);

    cr_assert_eq(rect.getOrigin().getX(), 1.0);
    cr_assert_eq(rect.getOrigin().getY(), 2.0);
    cr_assert_eq(rect.getOrigin().getZ(), 3.0);

    cr_assert_eq(rect.getBottom().getX(), 1.0);
    cr_assert_eq(rect.getBottom().getY(), 0.0);
    cr_assert_eq(rect.getBottom().getZ(), 0.0);

    cr_assert_eq(rect.getLeft().getX(), 0.0);
    cr_assert_eq(rect.getLeft().getY(), 1.0);
    cr_assert_eq(rect.getLeft().getZ(), 0.0);
}

Test(Rectangle3D, setters)
{
    Rectangle3D rect;
    rect.setOrigin(Point3D(1.0, 1.0, 1.0));
    rect.setBottom(Vector3D(2.0, 0.0, 0.0));
    rect.setLeft(Vector3D(0.0, 3.0, 0.0));

    cr_assert_eq(rect.getOrigin().getX(), 1.0);
    cr_assert_eq(rect.getBottom().getX(), 2.0);
    cr_assert_eq(rect.getLeft().getY(), 3.0);
}

Test(Rectangle3D, pointAt)
{
    Point3D origin(0.0, 0.0, 0.0);
    Vector3D bottom(1.0, 0.0, 0.0); // u-axis
    Vector3D left(0.0, 1.0, 0.0);   // v-axis

    Rectangle3D rect(origin, bottom, left);

    Point3D result = rect.pointAt(0.5, 0.5);
    cr_assert_eq(result.getX(), 0.5);
    cr_assert_eq(result.getY(), 0.5);
    cr_assert_eq(result.getZ(), 0.0);
}
