#ifndef WEAPON_SYSTEM_H
#define WEAPON_SYSTEM_H

#include "splashkit.h"
#include "../math/pure_math.h"
#include "../entities/guns.h"

namespace Weapon_system
{
    template <typename guntype, typename entityAttacker>
    void shoot(guntype &gun, entityAttacker &attacker, float aim_pos_x, float aim_pos_y)
    {

        if (gun.reloading || gun.ammo_left <= 0)
        {
            return;
        }

        gun.ammo_left -= 1;

        // i decided to use a new index value (slot) to change the order the arry is accessed
        int slot = gun.magazine_size - gun.ammo_left - 1;
        auto &bullet = gun.magazine[slot];

        // the relative distance in x and y from the mouse to the player (m_dx and m_dy)
        float m_dx = aim_pos_x - attacker.x_coord;
        float m_dy = aim_pos_y - attacker.y_coord;

        // the euclidean distance (this case - hypotenuse) is found
        float hypotenuse = Pure_math::hypotenuse(m_dx, m_dy);

        // then the initial properties of the bullet are established and updated (coord, velocity, state)
        bullet.x_coord = attacker.x_coord;
        bullet.y_coord = attacker.y_coord;
        bullet.velocity_x = (m_dx / hypotenuse) * gun.bullet_speed;
        bullet.velocity_y = (m_dy / hypotenuse) * gun.bullet_speed;
        bullet.active = true;
    }

    template <typename guntype>
    void check_reload(guntype &gun, string mode)
    {
        // if there are no bullets left to shoot, the player automatically reloads
        if (gun.ammo_left == 0 && !gun.reloading)
        {
            gun.reload_start = current_ticks();
            // write_line("Reloading...");
            gun.reloading = true;

            if (mode == "training")
                gun.frames_remaining = 40;
        }

        // when the 2 second timer is complete, the player can shoot again with 10 new bullets
        if (gun.reloading && (current_ticks() - gun.reload_start >= gun.reload_delay) && mode == "normal")
        {
            gun.ammo_left = gun.magazine_size;
            gun.reloading = false;
        }

        if (gun.reloading && mode == "training")
        {
            gun.frames_remaining -= 1;

            if (gun.frames_remaining == 0)
            {
                gun.ammo_left = gun.magazine_size;
                gun.reloading = false;
            }
        }
    }
};

#endif