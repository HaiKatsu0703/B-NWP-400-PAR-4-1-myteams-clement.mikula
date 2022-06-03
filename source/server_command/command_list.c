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

void help(serv_select_t *fonc)
{
    printf("command help\n");
}

void login(serv_select_t *fonc)
{
    char *msg = "Logged in\n";

    printf("command login\n");
    // write(fonc->tab_sock[fonc->sock_pos], msg, strlen(msg));
    send(fonc->tab_sock[fonc->sock_pos], msg, strlen(msg), 0);
}

void users(serv_select_t *fonc)
{
    char *msg = "User\n";

    printf("command users\n");
    //dprintf(fonc->tab_sock[fonc->sock_pos], msg, strlen(msg));
    // write(fonc->tab_sock[fonc->sock_pos], msg, strlen(msg));
    send(fonc->tab_sock[fonc->sock_pos], msg, strlen(msg),0);
}

void logout(serv_select_t *fonc)
{
    printf("command logout\n");
}

void user(serv_select_t *fonc)
{
    printf("command user\n");
}

void sendd(serv_select_t *fonc) //because send() already exist in the standard LIBC
{
    printf("command send\n");
}

void message(serv_select_t *fonc)
{
    printf("command message\n");
}

void subscribe(serv_select_t *fonc)
{
    printf("command subscribe\n");
}

void subscribed(serv_select_t *fonc)
{
    printf("command subscribed\n");
}

void unsubscribe(serv_select_t *fonc)
{
    printf("command unsubscribe\n");
}

void use(serv_select_t *fonc)
{
    printf("command use\n");
}

void create(serv_select_t *fonc)
{
    printf("command create\n");
}

void list(serv_select_t *fonc)
{
    printf("command list\n");
}

void info(serv_select_t *fonc)
{
    printf("command info\n");
}