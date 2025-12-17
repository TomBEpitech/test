/*
** EPITECH PROJECT, 2025
** my_radar
** File description:
** Rendering logic for aircraft and towers
*/

#include "my_radar.h"

static void draw_towers(game_t *game)
{
    tower_t *curr = game->towers;

    while (curr) {
        if (game->show_hitbox) {
            sfRenderWindow_drawCircleShape(game->window, curr->area, NULL);
        }
        if (game->show_sprite) {
            sfRenderWindow_drawSprite(game->window, curr->sprite, NULL);
        }
        curr = curr->next;
    }
}

static void rotate_aircraft(aircraft_t *plane)
{
    float angle;
    float dx = plane->arrival.x - plane->departure.x;
    float dy = plane->arrival.y - plane->departure.y;

    angle = atan2(dy, dx) * 180 / 3.14;
    sfSprite_setRotation(plane->sprite, angle);
}

static void draw_aircraft(game_t *game, float elapsed_time)
{
    aircraft_t *curr = game->planes;

    while (curr) {
        if (elapsed_time >= curr->delay && !curr->is_destroyed && curr->is_active) {
            rotate_aircraft(curr);
            if (game->show_sprite)
                sfRenderWindow_drawSprite(game->window, curr->sprite, NULL);
            if (game->show_hitbox)
                sfRenderWindow_drawRectangleShape(game->window, curr->hitbox, NULL);
        }
        curr = curr->next;
    }
}

void draw_entities(game_t *game)
{
    sfTime time = sfClock_getElapsedTime(game->clock);
    float seconds = sfTime_asSeconds(time);

    draw_towers(game);
    draw_aircraft(game, seconds);
}