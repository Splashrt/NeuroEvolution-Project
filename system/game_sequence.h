#ifndef PURE_MATH_H
#define PURE_MATH_H

#include "splashkit.h"

namespace Pure_math
{

    float hypotenuse(float x, float y)
    {
        return std::sqrt(x * x + y * y);
    }

    void diagonal_padding(float &x, float &y)
    {
        float scaling_factor = hypotenuse(x, y);
        if (scaling_factor > 1e-6)
        {
            x /= scaling_factor;
            y /= scaling_factor;
        }
    }
}

#endif