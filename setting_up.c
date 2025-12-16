/*
** EPITECH PROJECT, 2025
** setting_up.c
** File description:
** Setting_up main file.
*/

#include "lib/my.h"

int setting_up_3(char *map, int col, int len, setting_up_t *var)
{
    if (var->best)
        mark_square(map, col, var);
    my_putstr(map);
    for (int i = 0; i < len; i++)
        free(var->dp[i]);
    return 0;
}

setting_up_t *setting_up_2(int r, int c, setting_up_t *var)
{
    square_t square = {0, 0, 0, 0};

    if (var->ch == 'o'){
        var->dp[r][c] = 0;
    } else if (r == 0 || c == 0){
        var->dp[r][c] = 1;
    } else {
        square.a = var->dp[r - 1][c];
        square.b = var->dp[r][c - 1];
        square.d = var->dp[r - 1][c - 1];
        square.m = square.a < square.b ? square.a : square.b;
        var->dp[r][c] = 1 + (square.m < square.d ? square.m : square.d);
    }
    if (var->dp[r][c] > var->best){
        var->best = var->dp[r][c];
        var->br = r;
        var->bc = c;
    }
    return var;
}

int setting_up_gen(int len, char *pattern)
{
    char *map = generator(len, pattern);
    setting_up_t *var = malloc(sizeof(setting_up_t));

    var->dp = alloc_tab(len);
    for (int r = 0; r < len; r++){
        for (int c = 0; c < len; c++){
            var->ch = map[r * (len + 1) + c];
            var = setting_up_2(r, c, var);
        }
    }
    if (var->best)
        mark_square(map, len, var);
    write(1, map, my_strlen(map));
    free(var->dp);
    free(map);
    return 0;
}

int setting_up_file(char *map)
{
    setting_up_t *var = malloc(sizeof(setting_up_t));
    int len = 0;
    int col = 0;

    for (int i = 0; map[i] != '\0'; i++){
        if (map[i] == '\n')
            len++;
        if (col == 0 && map[i] == '\n')
            col = i;
    }
    var->dp = alloc_tab(len);
    for (int r = 0; r < len; r++){
        for (int c = 0; c < col; c++){
            var->ch = map[r * (col + 1) + c];
            setting_up_2(r, c, var);
        }
    }
    setting_up_3(map, col, len, var);
    return 0;
}

int main(int ac, char **av)
{
    main_t var = {str_to_int(av[1]), av[2], 0, 0};

    if (str_to_int(av[1]) == -1){
        var.fd = open(av[1], O_RDONLY);
        var.size = my_filelen(av[1]);
        var.map = malloc(var.size + 1);
        var.bytes_read = read(var.fd, var.map, var.size);
        if (var.bytes_read != var.size || var.fd == -1 || !var.map){
            free(var.map);
            close(var.fd);
            return 84;
        }
        var.map[var.bytes_read] = '\0';
        setting_up_file(var.map);
        free(var.map);
        close(var.fd);
    } else if (ac == 3 || var.lenght > 0 || var.pattern)
        setting_up_gen(var.lenght, var.pattern);
    return 0;
}
