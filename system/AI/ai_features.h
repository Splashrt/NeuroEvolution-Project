#ifndef BOUNDRY_MATH_H
#define BOUNDRY_MATH_H

#include "splashkit.h"

const int WINDOW_HEIGHT = 600;
const int WINDOW_WIDTH = 800;

namespace Boundry_math
{
    template <typename entitytype>
    float boundry_weight(entitytype entity)
    {
        float left = entity.x_coord - entity.radius;
        float right = WINDOW_WIDTH - entity.radius - entity.x_coord;
        float top = entity.y_coord - entity.radius;
        float bottom = WINDOW_HEIGHT - entity.radius - entity.y_coord;

        float min_dist = std::min(std::min(left, right), std::min(top, bottom));

        return min_dist;
    }

    template <typename entitytype>
    float min_x_distance_to_wall(entitytype &entity)
    {
        if ((800 - entity.x_coord) >= 400)
        {
            return entity.x_coord - entity.radius;
        }

        return 800 - (entity.x_coord + entity.radius);
    }

    template <typename entitytype>
    float min_y_distance_to_wall(entitytype &entity)
    {
        if ((600 - entity.y_coord) >= 300)
        {
            return entity.y_coord - entity.radius;
        }

        return 600 - (entity.y_coord + entity.radius);
    }

    template <typename entitytype1, typename entitytype2>
    float distance_to_opponent(entitytype1 &entity1, entitytype2 &entity2)
    {
        return std::sqrt(((entity2.x_coord - entity1.x_coord) * (entity2.x_coord - entity1.x_coord)) + ((entity2.y_coord - entity1.y_coord) * (entity2.y_coord - entity1.y_coord)));
    }

    template <typename entitytype1, typename entitytype2>
    bool touching_entity(entitytype1 &entity1, entitytype2 &entity2)
    {
        // dx and dy is relative distances from each circle centre
        float dx = entity1.x_coord - entity2.x_coord;
        float dy = entity1.y_coord - entity2.y_coord;

        // as im using two circles for the time being
        float total_radius = entity1.radius + entity2.radius;

        // then squared euclidean distance is applied to check if the distance is smaller than the combined radius length
        return (dx * dx + dy * dy) <= (total_radius * total_radius);
    }

    template <typename entitytype>
    bool touching_boundry(const entitytype &entity)
    {
        int x = entity.x_coord;
        int y = entity.y_coord;

        int x_lower = entity.radius;
        int x_upper = WINDOW_WIDTH - entity.radius;

        int y_lower = entity.radius;
        int y_upper = WINDOW_HEIGHT - entity.radius;

        // write_line("x value: " + to_string(x));
        // write_line("y value: " + to_string(y));

        if (x <= x_lower || x >= x_upper || y <= y_lower || y >= y_upper)
        {
            return true;
        }

        return false;
    }
}

#endif