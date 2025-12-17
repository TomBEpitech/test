/*
** EPITECH PROJECT, 2025
** my_radar
** File description:
** Main header
*/

#ifndef MY_RADAR_H_
    #define MY_RADAR_H_

    #include <SFML/Graphics.h>
    #include <SFML/System.h>
    #include <stdlib.h>
    #include <stdbool.h>
    #include <math.h>

typedef struct aircraft_s {
    sfSprite *sprite;
    sfRectangleShape *hitbox;
    sfVector2f departure;
    sfVector2f arrival;
    float speed;
    int delay;
    bool is_active;
    bool is_destroyed;
    struct aircraft_s *next;
} aircraft_t;

typedef struct tower_s {
    sfSprite *sprite;
    sfCircleShape *area;
    sfVector2f pos;
    float radius;
    struct tower_s *next;
} tower_t;

typedef struct game_s {
    sfRenderWindow *window;
    sfClock *clock;
    sfTexture *p_tex;
    sfTexture *t_tex;
    aircraft_t *planes;
    tower_t *towers;
    bool show_hitbox;
    bool show_sprite;
} game_t;

int my_radar(char const *path);
int parse_file(game_t *game, char const *path);
void update_physics(game_t *game, float dt);
void check_collisions(game_t *game);
void draw_entities(game_t *game);
void cleanup_all(game_t *game);

#endif