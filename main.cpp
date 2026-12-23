#ifndef BULLET_SYSTEM_H
#define BULLET_SYSTEM_H

#include "splashkit.h"
#include "../math/boundry_math.h"
#include "../entities/bullets.h"

namespace Bullet_system
{
    template <typename guntype, typename entityAttacker, typename entityOpponent, typename modetype>
    void update_states(guntype &gun, entityAttacker &attacker, entityOpponent &opponent, modetype mode)
    {
        for (int i = 0; i < gun.magazine_size; i++)
        {
            auto &bullet = gun.magazine[i];

            if (!bullet.active)
            {
                continue;
            }

            bullet.x_coord += bullet.velocity_x;
            bullet.y_coord += bullet.velocity_y;

            if (Boundry_math::touching_boundry(bullet))
            {
                bullet.active = false;
            }

            else if (Boundry_math::touching_entity(bullet, opponent))
            {
                bullet.active = false;
                opponent.health -= bullet.damage;

                opponent.damage_taken += bullet.damage;
                attacker.damage_dealt += bullet.damage;

                opponent.damage_taken_frame += bullet.damage;
                opponent.damage_dealt_frame += bullet.damage;

                if (opponent.health <= 0)
                {
                    attacker.kills += 1;
                    opponent.death = true;
                }
            }
        }
    }
}

#endif