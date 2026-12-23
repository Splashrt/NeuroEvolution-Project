#ifndef AI_STATE_H
#define AI_STATE_H

#include "splashkit.h"

#include "../../math/boundry_math.h"
#include "../../math/pure_math.h"

#include "../../entities/character.h"

#include "neural_network.h"
#include "ai_features.h"

template <typename typeAttacker, typename typeOpposition>
fixed_array<float, INPUT_LAYER_SIZE> get_inputs(typeAttacker &self, typeOpposition &enemy)
{
    fixed_array<float, INPUT_LAYER_SIZE> input;

    input[0] = ((self.x_coord / 800.0) * 2) - 1;
    input[1] = ((self.y_coord / 600.0) * 2) - 1;

    input[2] = ((enemy.x_coord / 800.0) * 2) - 1;
    input[3] = ((enemy.y_coord / 600.0) * 2) - 1;

    input[4] = self.velocity_x / 5.0;
    input[5] = self.velocity_y / 5.0;

    input[6] = enemy.velocity_x / 5.0;
    input[7] = enemy.velocity_y / 5.0;

    AI_features::closest_bullet(self, enemy.guntype);

    input[8] = self.closest_bullet_x / 800.0;
    input[9] = self.closest_bullet_y / 600.0;
    input[10] = 1 - (2 * (self.closest_bullet_distance / 1000.0));

    input[11] = self.closest_bullet_velocity_x / enemy.guntype.bullet_speed;
    input[12] = self.closest_bullet_velocity_y / enemy.guntype.bullet_speed;

    float x = Boundry_math::min_x_distance_to_wall(self);
    float y = Boundry_math::min_y_distance_to_wall(self);

    input[13] = ((x / 400.0) * 2) - 1;
    input[14] = ((y / 300.0) * 2) - 1;

    input[15] = (self.health / 50.0) - 1;
    input[16] = (enemy.health / 50.0) - 1;

    input[17] = (float)self.guntype.ammo_left / self.guntype.magazine_size;
    input[18] = (float)enemy.guntype.ammo_left / enemy.guntype.magazine_size;

    input[19] = self.guntype.reloading ? 1 : 0;
    input[20] = enemy.guntype.reloading ? 1 : 0;

    bool wall_self = Boundry_math::touching_boundry(self);
    bool wall_enemy = Boundry_math::touching_boundry(enemy);
    bool entity = Boundry_math::touching_entity(self, enemy);

    input[21] = wall_self ? 1 : 0;
    input[22] = wall_enemy ? 1 : 0;
    input[23] = entity ? 1 : 0;

    return input;
}

#endif