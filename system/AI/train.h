#ifndef AI_FEATURES_H
#define AI_FEATURES_H

#include <cmath>

namespace AI_features
{
    template <typename entityConcerned, typename attackerGun>
    void closest_bullet(entityConcerned &entity, attackerGun &gun)
    {
        float closest_distance = 100000;
        int closest_bullet_index = -1;

        for (int i = 0; i < gun.magazine_size; i++)
        {
            auto &bullet = gun.magazine[i];

            if (bullet.active)
            {
                float dx = bullet.x_coord - entity.x_coord;
                float dy = bullet.y_coord - entity.y_coord;
                float hypotenuse = std::sqrt(dx * dx + dy * dy);

                if (hypotenuse < closest_distance)
                {
                    closest_distance = hypotenuse;
                    closest_bullet_index = i;
                }
            }
        }

        if (closest_bullet_index != -1)
        {
            entity.closest_bullet_x = gun.magazine[closest_bullet_index].x_coord - entity.x_coord;
            entity.closest_bullet_y = gun.magazine[closest_bullet_index].y_coord - entity.y_coord;

            entity.closest_bullet_velocity_x = gun.magazine[closest_bullet_index].velocity_x;
            entity.closest_bullet_velocity_y = gun.magazine[closest_bullet_index].velocity_y;

            entity.closest_bullet_distance = closest_distance;
        }

        else
        {
            entity.closest_bullet_x = 0;
            entity.closest_bullet_y = 0;

            entity.closest_bullet_velocity_x = 0;
            entity.closest_bullet_velocity_y = 0;

            entity.closest_bullet_distance = 1000;
        }
    }
};

#endif