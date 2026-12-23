#ifndef GAME_SEQUENCE_H
#define GAME_SEQUENCE_H

#include "splashkit.h"
#include "splashkit-arrays.h"

#include "player_control.h"
#include "bullet_system.h"
#include "AI/ai_control.h"

#include "../entities/bullets.h"
#include "../entities/guns.h"
#include "../entities/character.h"

#include "../main/visual_utilities.h"

template <typename entityAttacker, typename entityOpponent>
void reset_players(entityAttacker &ai, entityOpponent &opponent)
{
    ai.x_coord = 100;
    ai.y_coord = 300;

    opponent.x_coord = 700;
    opponent.y_coord = 300;

    ai.health = 100;
    opponent.health = 100;

    ai.damage_dealt = 0;
    ai.damage_taken = 0;
    ai.kills = 0;

    opponent.damage_dealt = 0;
    opponent.damage_taken = 0;
    opponent.kills = 0;

    ai.death = false;
    opponent.death = false;

    ai.velocity_x = 0;
    ai.velocity_y = 0;

    opponent.velocity_x = 0;
    opponent.velocity_y = 0;

    ai.reward = 0;
    opponent.reward = 0;

    ai.guntype.ammo_left = ai.guntype.magazine_size;
    ai.guntype.reloading = false;

    opponent.guntype.ammo_left = opponent.guntype.magazine_size;
    opponent.guntype.reloading = false;
    ai.guntype.gun_delay = 10;
    opponent.guntype.gun_delay = 10;

    for (int i = 0; i < ai.guntype.magazine_size; i++)
    {
        ai.guntype.magazine[i].active = false;
    }

    for (int i = 0; i < opponent.guntype.magazine_size; i++)
    {
        opponent.guntype.magazine[i].active = false;
    }
}

namespace Sequence
{
    template <typename usertype, typename aitype, typename modeltype>
    void play_game(usertype &user, aitype &ai, modeltype &model)
    {
        for (int i = 0; i < user.guntype.magazine_size; i++)
            user.guntype.magazine[i].active = false;

        for (int i = 0; i < ai.guntype.magazine_size; i++)
            ai.guntype.magazine[i].active = false;

        open_window("player move task", 800, 600);
        reset_players(ai, user);

        while (!quit_requested())
        {

            process_events();
            Player_control::update_player(user, ai);

            auto inputs = get_inputs(ai, user);
            auto outputs = ai.model.forward_pass(inputs);

            float wx = outputs[0];
            float wy = outputs[1];
            float shoot_prob = outputs[2];

            AI_control::move_ai(ai, user, wx, wy);
            AI_control::check_shoot_conditional(ai, user, shoot_prob);

            Weapon_system::check_reload(user.guntype, "normal");
            Weapon_system::check_reload(ai.guntype, "normal");

            Bullet_system::update_states(user.guntype, user, ai, "normal");
            Bullet_system::update_states(ai.guntype, ai, user, "normal");

            clear_screen(COLOR_WHITE);

            Visuals::draw_bullet(user.guntype);
            Visuals::draw_bullet(ai.guntype);

            Visuals::draw_entity(user);
            Visuals::draw_entity(ai);

            Visuals::draw_health(user, ai);

            if (ai.death || user.death)
            {

                close_all_windows();
                break;
            }

            // every change at each frame is shown
            refresh_screen(60);
        }

        close_all_windows();
    }

    template <typename entity1, typename entity2>
    void run_headless_sim(entity1 &ai1, entity2 &ai2)
    {
        for (int frame = 0; frame < 300; frame++)
        {
            AI_control::update_ai(ai1, ai2, ai1.model);
            AI_control::update_ai(ai2, ai1, ai2.model);

            Weapon_system::check_reload(ai1.guntype, "training");
            Weapon_system::check_reload(ai2.guntype, "training");

            Bullet_system::update_states(ai1.guntype, ai1, ai2, "training");
            Bullet_system::update_states(ai2.guntype, ai2, ai1, "training");

            if (ai1.death || ai2.death)
            {
                break;
            }
        }
    }

    template <typename entity1, typename entity2>
    void run_nonheadless_sim(entity1 &ai1, entity2 &ai2, timer sim_timer)
    {
        reset_timer(sim_timer);
        start_timer(sim_timer);
        open_window("training", 800, 600);

        while (timer_ticks(sim_timer) < 15000 && !quit_requested())
        {

            process_events();

            AI_control::update_ai(ai1, ai2, ai1.model);
            AI_control::update_ai(ai2, ai1, ai2.model);

            Weapon_system::check_reload(ai1.guntype, "normal");
            Weapon_system::check_reload(ai2.guntype, "normal");

            Bullet_system::update_states(ai1.guntype, ai1, ai2, "normal");
            Bullet_system::update_states(ai2.guntype, ai2, ai1, "normal");

            clear_screen(COLOR_WHITE);

            Visuals::draw_entity(ai1);
            Visuals::draw_entity(ai2);

            Visuals::draw_bullet(ai1.guntype);
            Visuals::draw_bullet(ai2.guntype);

            Visuals::draw_health(ai1, ai2);

            if (ai1.death || ai2.death)
            {
                close_all_windows();
                break;
            }

            refresh_screen(60);
        }

        close_all_windows();
    }

    // template <typename aitype1, typename aitype2, typename modeltype1, typename modeltype2>
    // void periodic_training_view()
    // {
    // }
}

#endif