#include <cmath>
#include <iostream>
#include "tasks.hpp"

namespace RayTracer {
    class Ray
    {
        public:
            // Default constructor
            Ray() = default;

            // Constructor taking a Point3D and a Vector3D
            Ray(const Math::Point3D& origin, const Math::Vector3D& direction)
                : _origin(origin), _direction(direction) {}

            // Default destructor
            ~Ray() = default;

            // Public attributes for origin and direction
            Math::Point3D _origin;
            Math::Vector3D _direction;
        private:
    };

}