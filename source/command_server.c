/*
** EPITECH PROJECT, 2022
** B-NWP-400-PAR-4-1-myteams-clement.mikula
** File description:
** command_server
*/

#include <stdio.h>
#include "../include/server.h"

int command(var_select_t *var, serv_select_t *fonc) {
    void (*function[14])(serv_select_t *) = {help, login, users, logout, user, sendd,
                                message, subscribe, subscribed, unsubscribe,
                                use, create, list, info};

    for (int i = 0; list_command[i] != NULL; i += 1) {
        if (strcmp(list_command[i], var->text) == 0) {
            (*function[i])(fonc);
            return 0;
        }
    }
}
