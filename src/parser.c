/*
** EPITECH PROJECT, 2025
** my_radar
** File description:
** parser.c
*/

#include "my_radar.h"
#include <stdio.h>

static char *skip_token(char *str)
{
    while (*str && *str != ' ' && *str != '\t')
        str++;
    while (*str && (*str == ' ' || *str == '\t'))
        str++;
    return (str);
}

static void add_plane(game_t *game, char *line)
{
    aircraft_t *n = malloc(sizeof(aircraft_t));
    char *p = skip_token(line);

    n->departure.x = atof(p); p = skip_token(p);
    n->departure.y = atof(p); p = skip_token(p);
    n->arrival.x = atof(p); p = skip_token(p);
    n->arrival.y = atof(p); p = skip_token(p);
    n->speed = atof(p); p = skip_token(p);
    n->delay = atoi(p);
    n->sprite = sfSprite_create();
    sfSprite_setTexture(n->sprite, game->p_tex, sfTrue);
    sfSprite_setOrigin(n->sprite, (sfVector2f){10, 10});
    sfSprite_setPosition(n->sprite, n->departure);
    n->hitbox = sfRectangleShape_create();
    sfRectangleShape_setSize(n->hitbox, (sfVector2f){20, 20});
    sfRectangleShape_setOrigin(n->hitbox, (sfVector2f){10, 10});
    sfRectangleShape_setFillColor(n->hitbox, sfTransparent);
    sfRectangleShape_setOutlineThickness(n->hitbox, 1);
    sfRectangleShape_setOutlineColor(n->hitbox, sfGreen);
    n->is_active = false; n->is_destroyed = false;
    n->next = game->planes; game->planes = n;
}

static void add_tower(game_t *game, char *line)
{
    tower_t *n = malloc(sizeof(tower_t));
    char *p = skip_token(line);

    n->pos.x = atof(p); p = skip_token(p);
    n->pos.y = atof(p); p = skip_token(p);
    n->radius = atof(p);
    n->sprite = sfSprite_create();
    sfSprite_setTexture(n->sprite, game->t_tex, sfTrue);
    sfSprite_setOrigin(n->sprite, (sfVector2f){25, 25});
    sfSprite_setPosition(n->sprite, n->pos);
    n->area = sfCircleShape_create();
    sfCircleShape_setRadius(n->area, n->radius);
    sfCircleShape_setOrigin(n->area, (sfVector2f){n->radius, n->radius});
    sfCircleShape_setPosition(n->area, n->pos);
    sfCircleShape_setFillColor(n->area, sfTransparent);
    sfCircleShape_setOutlineThickness(n->area, 1);
    sfCircleShape_setOutlineColor(n->area, sfBlue);
    n->next = game->towers; game->towers = n;
}

int parse_file(game_t *game, char const *path)
{
    FILE *f = fopen(path, "r");
    char *l = NULL;
    size_t len = 0;

    if (!f) return (84);
    while (getline(&l, &len, f) != -1) {
        if (l[0] == 'A') add_plane(game, l);
        if (l[0] == 'T') add_tower(game, l);
    }
    free(l);
    fclose(f);
    return (0);
}