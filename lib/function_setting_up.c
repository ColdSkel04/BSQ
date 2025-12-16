/*
** EPITECH PROJECT, 2025
** function_settingup.c
** File description:
** Functions for settingup.
*/

#include "my.h"

int my_filelen(const char *filename)
{
    int lenght = 0;
    int fd = open(filename, O_RDONLY);
    char str[1];

    if (fd == -1)
        return 84;
    while (read(fd, str, 1) > 0)
        lenght++;
    close(fd);
    return lenght;
}

int str_to_int(char *str)
{
    int nb = 0;

    for (int i = 0; str[i] != '\0'; i++){
        if (str[i] < '0' || str[i] > '9')
            return -1;
        nb = nb * 10 + (str[i] - '0');
    }
    return nb;
}

char *generator(int lenght, char *pattern)
{
    generator_t var = {lenght, malloc(lenght * (lenght + 1) + 1), 0, 0};

    for (int i = lenght; var.lines != 0; i--){
        if (i == 0){
            i = lenght + 1;
            var.lines--;
            var.str[var.k] = '\n';
            var.k++;
            continue;
        }
        if (pattern[var.j] == '\0')
            var.j = 0;
        if (pattern[var.j] != '.' && pattern[var.j] != 'o')
            return NULL;
        var.str[var.k] = pattern[var.j];
        var.j++;
        var.k++;
    }
    var.str[var.k] = '\0';
    return var.str;
}

int **alloc_tab(int n)
{
    int **tab = malloc(sizeof(int *) * n);

    if (!tab)
        return NULL;
    for (int i = 0; i < n; i++) {
        tab[i] = malloc(sizeof(int) * n);
        if (!tab[i])
            return NULL;
    }
    return tab;
}

void mark_square(char *map, int n, setting_up_t *var)
{
    for (int i = var->br - var->best + 1; i <= var->br; i++){
        for (int j = var->bc - var->best + 1; j <= var->bc; j++)
            map[i * (n + 1) + j] = 'x';
    }
}
