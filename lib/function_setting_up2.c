/*
** EPITECH PROJECT, 2025
** function_setting_up_2
** File description:
** More functions for setting_up.
*/

#include "my.h"

int check_header(char *map, int col)
{
    int check = 0;

    for (int j = 0; map[j] != '\n'; j++){
        if (map[j] < '0' || map[j] > '9')
            return 84;
        check = check * 10 + (map[j] - '0');
    }
    if (check != col)
        return 84;
    return 0;
}
