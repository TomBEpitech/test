#include "my_radar.h"

void draw_entities(game_t *game)
{
    tower_t *t = game->towers;
    aircraft_t *a = game->planes;

    while (t) {
        if (game->show_hitbox) sfRenderWindow_drawCircleShape(game->window, t->area, NULL);
        if (game->show_sprite) sfRenderWindow_drawSprite(game->window, t->sprite, NULL);
        t = t->next;
    }
    while (a) {
        if (a->is_active && !a->is_destroyed) {
            if (game->show_sprite) sfRenderWindow_drawSprite(game->window, a->sprite, NULL);
            if (game->show_hitbox) sfRenderWindow_drawRectangleShape(game->window, a->hitbox, NULL);
        }
        a = a->next;
    }
}

void cleanup_all(game_t *game)
{
    aircraft_t *tmp_a;
    tower_t *tmp_t;

    while (game->planes) {
        tmp_a = game->planes;
        game->planes = game->planes->next;
        sfSprite_destroy(tmp_a->sprite);
        sfRectangleShape_destroy(tmp_a->hitbox);
        free(tmp_a);
    }
    while (game->towers) {
        tmp_t = game->towers;
        game->towers = game->towers->next;
        sfSprite_destroy(tmp_t->sprite);
        sfCircleShape_destroy(tmp_t->area);
        free(tmp_t);
    }
    sfTexture_destroy(game->p_tex);
    sfTexture_destroy(game->t_tex);
    sfClock_destroy(game->clock);
    sfRenderWindow_destroy(game->window);
}