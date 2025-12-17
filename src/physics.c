/*
** EPITECH PROJECT, 2025
** my_radar
** File description:
** physics.c
*/

#include "my_radar.h"

static void move_plane(aircraft_t *p, float dt)
{
    sfVector2f pos = sfSprite_getPosition(p->sprite);
    float angle = atan2(p->arrival.y - p->departure.y, p->arrival.x - p->departure.x);

    pos.x += cos(angle) * p->speed * dt;
    pos.y += sin(angle) * p->speed * dt;
    sfSprite_setPosition(p->sprite, pos);
    sfRectangleShape_setPosition(p->hitbox, pos);
    sfSprite_setRotation(p->sprite, angle * 180 / 3.1415);
    if (fabs(pos.x - p->arrival.x) < 5 && fabs(pos.y - p->arrival.y) < 5)
        p->is_active = false;
}

void update_physics(game_t *game, float dt)
{
    aircraft_t *curr = game->planes;
    float time = sfTime_asSeconds(sfClock_getElapsedTime(game->clock));

    while (curr) {
        if (!curr->is_active && !curr->is_destroyed && time >= curr->delay)
            curr->is_active = true;
        if (curr->is_active && !curr->is_destroyed)
            move_plane(curr, dt);
        curr = curr->next;
    }
}

static bool is_safe(game_t *game, aircraft_t *p)
{
    tower_t *t = game->towers;
    sfVector2f p_pos = sfSprite_getPosition(p->sprite);
    float d;

    while (t) {
        d = sqrt(pow(p_pos.x - t->pos.x, 2) + pow(p_pos.y - t->pos.y, 2));
        if (d <= t->radius)
            return (true);
        t = t->next;
    }
    return (false);
}

void check_collisions(game_t *game)
{
    aircraft_t *a = game->planes;
    aircraft_t *b;
    sfVector2f p1, p2;

    for (; a; a = a->next) {
        if (!a->is_active || a->is_destroyed || is_safe(game, a)) continue;
        for (b = a->next; b; b = b->next) {
            if (!b->is_active || b->is_destroyed || is_safe(game, b)) continue;
            p1 = sfSprite_getPosition(a->sprite);
            p2 = sfSprite_getPosition(b->sprite);
            if (fabs(p1.x - p2.x) < 20 && fabs(p1.y - p2.y) < 20) {
                a->is_destroyed = true;
                b->is_destroyed = true;
            }
        }
    }
}