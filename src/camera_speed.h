#pragma once
#include <algorithm>
#include <cmath>

namespace camera_speed {
inline float Adjust(float speed,float steps) {
    return std::clamp(speed*std::pow(1.25f,steps),1.f,5000.f);
}
inline float Fraction(float speed) {
    return std::log(std::clamp(speed,1.f,5000.f))/std::log(5000.f);
}
}
