#pragma once

#include <glm/ext/vector_double3.hpp>
#include <glm/ext/vector_float3.hpp>


using vec3 = glm::vec3;
using dvec3 = glm::dvec3;

// --- universal constants --- //
constexpr double G  = 6.6743e-11; // gravitational constant
constexpr double LY = 9.46073e15; // 1 light year
constexpr double AU = 1.49597e11; // 1 astronomical unit
constexpr double M  = 1.98892e30; // 1 solar mass

constexpr int DAY = 86400; // seconds in a day
constexpr int HOUR = 3600; // seconds in an hour
constexpr int MINUTE = 60; // seconds in one minute
