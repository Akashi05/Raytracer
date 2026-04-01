#include <cmath>
#include <ostream>

namespace Math {

    class Vector3D
    {
        public:
            Vector3D() {
                _x = 0;
                _y = 0;
                _z = 0;
            };
            Vector3D(double x, double y, double z) {
                _x = x; _y = y; _z = z;
            };
            ~Vector3D() = default;

            double length(void);
            double dot(const Vector3D& other) const;

            // Operators with another Vector3D
            Vector3D operator+(const Vector3D& other) const {
                return Vector3D(_x + other._x, _y + other._y, _z + other._z);
            }

            Vector3D& operator+=(const Vector3D& other) {
                _x += other._x;
                _y += other._y;
                _z += other._z;
                return *this;
            }

            Vector3D operator-(const Vector3D& other) const {
                return Vector3D(_x - other._x, _y - other._y, _z - other._z);
            }

            Vector3D& operator-=(const Vector3D& other) {
                _x -= other._x;
                _y -= other._y;
                _z -= other._z;
                return *this;
            }

            Vector3D operator*(const Vector3D& other) const {
                return Vector3D(_x * other._x, _y * other._y, _z * other._z);
            }

            Vector3D& operator*=(const Vector3D& other) {
                _x *= other._x;
                _y *= other._y;
                _z *= other._z;
                return *this;
            }

            Vector3D operator/(const Vector3D& other) const {
                return Vector3D(_x / other._x, _y / other._y, _z / other._z);
            }

            Vector3D& operator/=(const Vector3D& other) {
                _x /= other._x;
                _y /= other._y;
                _z /= other._z;
                return *this;
            }

            // Operators with a double
            Vector3D operator*(double scalar) const {
                return Vector3D(_x * scalar, _y * scalar, _z * scalar);
            }

            Vector3D& operator*=(double scalar) {
                _x *= scalar;
                _y *= scalar;
                _z *= scalar;
                return *this;
            }

            Vector3D operator/(double scalar) const {
                return Vector3D(_x / scalar, _y / scalar, _z / scalar);
            }

            Vector3D& operator/=(double scalar) {
                _x /= scalar;
                _y /= scalar;
                _z /= scalar;
                return *this;
            }
            double _x;
            double _y;
            double _z;

            private:
    };
    class Point3D
    {
        public:
            Point3D() {
                _x = 0;
                _y = 0;
                _z = 0;
            };
            Point3D(double x, double y, double z) {
                _x = x; _y = y; _z = z;
            };
            ~Point3D() = default;
            Point3D operator+(const Vector3D& vector) const {
                return Point3D(_x + vector._x, _y + vector._y, _z + vector._z);
            }
            // Overload += operator to add a Vector3D to a Point3D
            Point3D& operator+=(const Vector3D& vector) {
                _x += vector._x;
                _y += vector._y;
                _z += vector._z;
                return *this;
            }
            double _x;
            double _y;
            double _z;
    };
}