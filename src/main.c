/*
** EPITECH PROJECT, 2025
** my_radar
** File description:
** main.c
*/

#include "my_radar.h"
#include <unistd.h>

static void handle_events(game_t *game)
{
    sfEvent event;

    while (sfRenderWindow_pollEvent(game->window, &event)) {
        if (event.type == sfEvtClosed)
            sfRenderWindow_close(game->window);
        if (event.type == sfEvtKeyPressed && event.key.code == sfKeyL)
            game->show_hitbox = !game->show_hitbox;
        if (event.type == sfEvtKeyPressed && event.key.code == sfKeyS)
            game->show_sprite = !game->show_sprite;
    }
}

static int init_game(game_t *game)
{
    sfVideoMode mode = {1920, 1080, 32};

    game->p_tex = sfTexture_createFromFile("assets/plane.png", NULL);
    game->t_tex = sfTexture_createFromFile("assets/tower.png", NULL);
    if (!game->p_tex || !game->t_tex)
        return (84);
    game->window = sfRenderWindow_create(mode, "My Radar", sfClose, NULL);
    game->clock = sfClock_create();
    game->show_hitbox = true;
    game->show_sprite = true;
    sfRenderWindow_setFramerateLimit(game->window, 60);
    return (0);
}

int my_radar(char const *path)
{
    game_t game = {0};

    if (init_game(&game) == 84 || parse_file(&game, path) == 84)
        return (84);
    while (sfRenderWindow_isOpen(game.window)) {
        handle_events(&game);
        update_physics(&game, sfTime_asSeconds(sfClock_restart(game.clock)));
        check_collisions(&game);
        sfRenderWindow_clear(game.window, sfBlack);
        draw_entities(&game);
        sfRenderWindow_display(game.window);
    }
    cleanup_all(&game);
    return (0);
}

int main(int ac, char **av)
{
    if (ac != 2)
        return (84);
    if (av[1][0] == '-' && av[1][1] == 'h') {
        write(1, "./my_radar [script]\n", 20);
        return (0);
    }
    return (my_radar(av[1]));
}
