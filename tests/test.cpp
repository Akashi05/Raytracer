/*
** EPITECH PROJECT, 2024
** B-OOP-400-COT-4-1-tekspice-romaric.dega
** File description:
** test.cpp
*/

#include <criterion/criterion.h>
#include "../include/Math.hpp"

Test(Vector3D, LengthTest)
{
    Math::Vector3D v(3.0, 4.0, 0.0);
    double length = v.length();

    cr_assert_eq(length, 5.0);
    cr_assert_neq(length, 10.0);
}

Test(Vector3D, DotProductTest)
{
    Math::Vector3D v1(1.0, 2.0, 3.0);
    Math::Vector3D v2(4.0, -5.0, 6.0);
    int dotProduct = v1.dot(v2);

    cr_assert_eq(dotProduct, 12);
    cr_assert_neq(dotProduct, 15);
}

Test(Vector3D, CrossProductTest)
{
    Math::Vector3D v1(1.0, 0.0, 0.0);
    Math::Vector3D v2(0.0, 1.0, 0.0);
    Math::Vector3D crossProduct = v1.cross(v2);

    cr_assert_eq(crossProduct.x, 0.0);
    cr_assert_eq(crossProduct.y, 0.0);
    cr_assert_eq(crossProduct.z, 1.0);
    cr_assert_neq(crossProduct.z, 2.0);
}

Test(Matrix, RotationTest)
{
    Math::Vector3D axe(0.0, 0.0, 1.0);
    double angle = M_PI / 2.0;
    Math::Matrix rotationMatrix = Math::Matrix::rotate(axe, angle);

    Math::Vector3D vec(1.0, 0.0, 0.0);
    Math::Vector3D rotatedVec = rotationMatrix * vec;

    cr_assert_neq(rotatedVec.y, -1.0);
}

Test(Vector3D, AdditionTest)
{
    Math::Vector3D v1(1.0, 2.0, 3.0);
    Math::Vector3D v2(4.0, 5.0, 6.0);
    Math::Vector3D result = v1 + v2;

    cr_assert_eq(result.x, 5.0);
    cr_assert_eq(result.y, 7.0);
    cr_assert_eq(result.z, 9.0);
    cr_assert_neq(result.z, 8.0);
}

Test(Vector3D, ScalarMultiplicationTest)
{
    Math::Vector3D v(2.0, 3.0, 4.0);
    double scalar = 2.5;
    Math::Vector3D result = v * scalar;

    cr_assert_eq(result.x, 5.0);
    cr_assert_eq(result.y, 7.5);
    cr_assert_eq(result.z, 10.0);
    cr_assert_neq(result.y, 8.0);
}
