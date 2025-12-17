/*
** EPITECH PROJECT, 2025
** my_radar
** File description:
** Collision detection using manual AABB
*/

#include "my_radar.h"

static bool check_aabb(aircraft_t *a, aircraft_t *b)
{
    sfVector2f p1 = sfSprite_getPosition(a->sprite);
    sfVector2f p2 = sfSprite_getPosition(b->sprite);

    if (p1.x < p2.x + 20 && p1.x + 20 > p2.x &&
        p1.y < p2.y + 20 && p1.y + 20 > p2.y)
        return (true);
    return (false);
}

static bool is_protected(game_t *game, aircraft_t *plane)
{
    tower_t *tow = game->towers;
    sfVector2f p_pos = sfSprite_getPosition(plane->sprite);
    float dist;

    while (tow) {
        dist = sqrt(pow(p_pos.x - tow->pos.x, 2) + pow(p_pos.y - tow->pos.y, 2));
        if (dist <= tow->radius)
            return (true);
        tow = tow->next;
    }
    return (false);
}

void check_collisions(game_t *game)
{
    aircraft_t *a = game->planes;
    aircraft_t *b;

    for (; a; a = a->next) {
        for (b = a->next; b; b = b->next) {
            if (a->is_active && b->is_active && !is_protected(game, a)
                && !is_protected(game, b) && check_aabb(a, b)) {
                a->is_destroyed = true;
                b->is_destroyed = true;
            }
        }
    }
}