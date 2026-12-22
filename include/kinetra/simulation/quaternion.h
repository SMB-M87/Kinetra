#pragma once

#include <kinetra/simulation/math3.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <stdexcept>

namespace kinetra {

struct Quaternion {
    float w{1}, x{}, y{}, z{};
    constexpr Quaternion() = default;
    constexpr Quaternion(float w_, float x_, float y_, float z_) : w(w_), x(x_), y(y_), z(z_) {}
    constexpr Quaternion operator*(Quaternion q) const {
        return {w * q.w - x * q.x - y * q.y - z * q.z, w * q.x + x * q.w + y * q.z - z * q.y,
                w * q.y - x * q.z + y * q.w + z * q.x, w * q.z + x * q.y - y * q.x + z * q.w};
    }
    constexpr Quaternion operator-() const { return {-w, -x, -y, -z}; }
    constexpr Vec3 vector() const { return {x, y, z}; }
    constexpr bool operator==(const Quaternion &) const = default;
};

constexpr float dot(Quaternion a, Quaternion b) {
    return a.w * b.w + a.x * b.x + a.y * b.y + a.z * b.z;
}
constexpr Quaternion conjugate(Quaternion q) {
    return {q.w, -q.x, -q.y, -q.z};
}
inline bool finite(Quaternion q) {
    return std::isfinite(q.w) && finite(q.vector());
}
inline Quaternion normalized(Quaternion q) {
    const float n = std::sqrt(dot(q, q));
    return n > 0 ? Quaternion{q.w / n, q.x / n, q.y / n, q.z / n} : Quaternion{};
}
constexpr Vec3 rotated(Vec3 v, Quaternion q) {
    const Vec3 twice = cross(q.vector(), v) * 2;
    return v + twice * q.w + cross(q.vector(), twice);
}

inline Vec3 any_perpendicular(Vec3 v) {
    const float x = std::abs(v.x), y = std::abs(v.y), z = std::abs(v.z);
    const Vec3 axis = x <= y && x <= z ? Vec3{1, 0, 0} : y <= z ? Vec3{0, 1, 0} : Vec3{0, 0, 1};
    return normalized(cross(normalized(v), axis));
}

inline Quaternion rotation_about(Vec3 axis, float angle) {
    const Vec3 unit = normalized(axis);
    if (unit == Vec3{} || angle == 0)
        return {};
    const Vec3 part = unit * kinetra::sin(angle / 2);
    return normalized(Quaternion{kinetra::cos(angle / 2), part.x, part.y, part.z});
}

inline Quaternion rotation_between(Vec3 from, Vec3 to) {
    const auto unit = [](Vec3 v) {
        const double x = v.x, y = v.y, z = v.z, n = std::sqrt(x * x + y * y + z * z);
        return n > 0 ? std::array{x / n, y / n, z / n} : std::array{0., 0., 0.};
    };
    const auto start = unit(from), end = unit(to);
    const std::array sum{start[0] + end[0], start[1] + end[1], start[2] + end[2]};
    const double squared = sum[0] * sum[0] + sum[1] * sum[1] + sum[2] * sum[2];
    if (from == Vec3{} || to == Vec3{})
        return {};
    if (squared < 1e-12) {
        const Vec3 axis = any_perpendicular(
            {static_cast<float>(start[0]), static_cast<float>(start[1]), static_cast<float>(start[2])});
        return {0, axis.x, axis.y, axis.z};
    }
    const double scale = 1 / std::sqrt(squared);
    return normalized(Quaternion{static_cast<float>(squared * scale / 2),
                                 static_cast<float>((start[1] * end[2] - start[2] * end[1]) * scale),
                                 static_cast<float>((start[2] * end[0] - start[0] * end[2]) * scale),
                                 static_cast<float>((start[0] * end[1] - start[1] * end[0]) * scale)});
}

inline Quaternion slerp(Quaternion a, Quaternion b, float t) {
    if (dot(a, b) < 0)
        b = -b;
    const auto mixed = [&](float first, float second) {
        return normalized(Quaternion{a.w * first + b.w * second, a.x * first + b.x * second,
                                     a.y * first + b.y * second, a.z * first + b.z * second});
    };
    const Quaternion apart{b.w - a.w, b.x - a.x, b.y - a.y, b.z - a.z};
    const Quaternion together{b.w + a.w, b.x + a.x, b.y + a.y, b.z + a.z};
    const float angle = 2 * kinetra::atan2(std::sqrt(dot(apart, apart)), std::sqrt(dot(together, together)));
    if (angle < 1e-3f)
        return mixed(1 - t, t);
    return mixed(kinetra::sin((1 - t) * angle), kinetra::sin(t * angle));
}

inline Quaternion advanced(Quaternion rotation, Vec3 angular_velocity, float seconds) {
    return normalized(rotation_about(angular_velocity, length(angular_velocity) * seconds) * rotation);
}

struct Pose {
    Vec3 position{};
    Quaternion rotation{};
    constexpr bool operator==(const Pose &) const = default;
};

constexpr Vec3 to_world(const Pose &pose, Vec3 local) {
    return pose.position + rotated(local, pose.rotation);
}
constexpr Vec3 to_local(const Pose &pose, Vec3 world) {
    return rotated(world - pose.position, conjugate(pose.rotation));
}
constexpr Mat4 to_matrix(const Pose &pose) {
    const Vec3 x = rotated({1, 0, 0}, pose.rotation), y = rotated({0, 1, 0}, pose.rotation),
               z = rotated({0, 0, 1}, pose.rotation), at = pose.position;
    return Mat4::from_rows({x.x, y.x, z.x, at.x}, {x.y, y.y, z.y, at.y}, {x.z, y.z, z.z, at.z}, {0, 0, 0, 1});
}

struct JointReach {
    Vec3 joint, end;
    bool reached;
};

inline JointReach two_joint_reach(Vec3 root, Vec3 target, float upper, float lower, Vec3 bend_toward) {
    if (!(std::isfinite(upper) && std::isfinite(lower) && upper >= 0 && lower >= 0))
        throw std::invalid_argument("A reach needs finite lengths that are not negative");
    const Vec3 offset = target - root;
    const float wanted = length(offset);
    const float nearest = std::abs(upper - lower), farthest = upper + lower;
    const float reach = std::clamp(wanted, nearest, farthest);
    const Vec3 hint = normalized(bend_toward);
    const Vec3 forward = wanted > 1e-18f  ? offset / wanted
                         : hint == Vec3{} ? Vec3{1, 0, 0}
                                          : any_perpendicular(hint);
    Vec3 side = hint - forward * dot(hint, forward);
    side = dot(side, side) > 1e-8f ? normalized(side) : any_perpendicular(forward);
    const bool reached = reach == wanted;
    const float limit = wanted > farthest || upper >= lower ? upper : -upper;
    const float bent =
        reach > 0 ? std::clamp((reach + (upper - lower) * (farthest / reach)) / 2, -upper, upper) : 0;
    const float along = reached ? bent : limit;
    const float aside = std::sqrt(std::max(0.f, (upper - along) * (upper + along)));
    return {root + forward * along + side * aside, root + forward * reach, reached};
}

}
