/*
** EPITECH PROJECT, 2022
** B-NWP-400-PAR-4-1-myteams-clement.mikula
** File description:
** command_list
*/

#include <stdio.h>
// #include <stdlib.h>
#include "../../include/server.h"
#include <unistd.h>

void help(serv_select_t *fonc, char **user_inputs)
{
    printf("command help\n");
}



void users(serv_select_t *fonc, char **user_inputs)
{
    char *msg = "User\n";

    printf("command users\n");
    //dprintf(fonc->tab_sock[fonc->sock_pos], msg, strlen(msg));
    // write(fonc->tab_sock[fonc->sock_pos], msg, strlen(msg));
    send(fonc->tab_sock[fonc->sock_pos], msg, strlen(msg),0);
}

void logout(serv_select_t *fonc, char **user_inputs)
{
    printf("command logout\n");
}

void user(serv_select_t *fonc, char **user_inputs)
{
    printf("command user\n");
}

void sendd(serv_select_t *fonc, char **user_inputs) //because send() already exist in the standard LIBC
{
    printf("command send\n");
}

void message(serv_select_t *fonc, char **user_inputs)
{
    printf("command message\n");
}

void subscribe(serv_select_t *fonc, char **user_inputs)
{
    printf("command subscribe\n");
}

void subscribed(serv_select_t *fonc, char **user_inputs)
{
    printf("command subscribed\n");
}

void unsubscribe(serv_select_t *fonc, char **user_inputs)
{
    printf("command unsubscribe\n");
}

void use(serv_select_t *fonc, char **user_inputs)
{
    printf("command use\n");
}

void create(serv_select_t *fonc, char **user_inputs)
{
    printf("command create\n");
}

void list(serv_select_t *fonc, char **user_inputs)
{
    printf("command list\n");
}

void info(serv_select_t *fonc, char **user_inputs)
{
    printf("command info\n");
}