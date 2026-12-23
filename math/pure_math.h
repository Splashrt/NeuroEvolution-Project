#ifndef VISUAL_UTILITIES_H
#define VISUAL_UTILITIES_H

#include "splashkit.h"

int healthbar_length = 100;
int healthbar_height = 20;

namespace Visuals
{
    template <typename guntype>
    void draw_bullet(guntype &gun)
    {
        for (int i = 0; i < gun.magazine_size; i++)
        {
            auto &bullet = gun.magazine[i];
            if (bullet.active)
            {
                fill_circle(bullet.color, bullet.x_coord, bullet.y_coord, bullet.radius);
            }
        }
    }

    template <typename entitytype>
    void draw_entity(entitytype &entity)
    {
        fill_circle(entity.color, entity.x_coord, entity.y_coord, entity.radius);
    }

    template <typename entitytype1, typename entitytype2>
    void draw_health(entitytype1 &entity1, entitytype2 &entity2)
    {
        float entity1_start_x = entity1.x_coord - (healthbar_length / 2);
        float entity1_start_y = entity1.y_coord - ((2 * entity1.radius) + 10);

        float entity2_start_x = entity2.x_coord - (healthbar_length / 2);
        float entity2_start_y = entity2.y_coord - ((2 * entity2.radius) + 10);

        float entity1_health_length = healthbar_length * (entity1.health / 100);
        float entity2_health_length = healthbar_length * (entity2.health / 100);

        draw_rectangle(COLOR_BLACK, entity1_start_x, entity1_start_y, healthbar_length, healthbar_height);
        draw_rectangle(COLOR_BLACK, entity2_start_x, entity2_start_y, healthbar_length, healthbar_height);

        fill_rectangle(COLOR_RED, entity1_start_x, entity1_start_y, entity1_health_length, healthbar_height);
        fill_rectangle(COLOR_RED, entity2_start_x, entity2_start_y, entity2_health_length, healthbar_height);
    }

    template <typename entitytype>
    void draw_entity_death(entitytype &entity)
    {

        float entity_start_x = entity.x_coord - (healthbar_length / 2);
        float entity_start_y = entity.y_coord - ((2 * entity.radius) + 10);

        fill_circle(COLOR_WHITE, entity.x_coord, entity.y_coord, entity.radius);
        draw_rectangle(COLOR_WHITE, entity_start_x, entity_start_y, healthbar_length, healthbar_height);
    }
};

#endif