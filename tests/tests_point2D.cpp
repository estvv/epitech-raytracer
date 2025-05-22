#include <cstdint>
#include <criterion/criterion.h>
#include "Point2D.hpp"

using namespace RayTracer::Math;

Test(Point2D, constructors_and_getters) {
    Point2D p(4.5, -2.3);

    cr_assert_eq(p.getX(), 4.5);
    cr_assert_eq(p.getY(), -2.3);
}

Test(Point2D, equality) {
    Point2D p1(1.0, 2.0);
    Point2D p2(1.0, 2.0);
    Point2D p3(2.0, 1.0);

    cr_assert(p1 == p2);
    cr_assert(p1 != p3);
}

Test(Point2D, setters) {
    Point2D p;
    p.setX(3.3);
    p.setY(-1.1);

    cr_assert_eq(p.getX(), 3.3);
    cr_assert_eq(p.getY(), -1.1);
}
