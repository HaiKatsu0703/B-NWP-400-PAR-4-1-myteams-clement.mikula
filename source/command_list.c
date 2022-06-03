/*
** EPITECH PROJECT, 2022
** B-NWP-400-PAR-4-1-myteams-clement.mikula
** File description:
** command_list
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "../include/server.h"

int help(serv_select_t *fonc)
{
    printf("command help\n");
}

int login(serv_select_t *fonc)
{
    char *msg = "Logged in\n";

    printf("command login\n");
    //dprintf(fonc->tab_sock[fonc->sock_pos], msg, strlen(msg));
    write(fonc->tab_sock[fonc->sock_pos], msg, strlen(msg));
    //send(fonc->tab_sock[fonc->sock_pos], msg, strlen(msg), 0);
}

int users(serv_select_t *fonc)
{
    char *msg = "User\n";

    printf("command users\n");
    //dprintf(fonc->tab_sock[fonc->sock_pos], msg, strlen(msg));
    write(fonc->tab_sock[fonc->sock_pos], msg, strlen(msg));
}

int logout(serv_select_t *fonc)
{
    printf("command logout\n");
}

int user(serv_select_t *fonc)
{
    printf("command user\n");
}

int sendd(serv_select_t *fonc) //because send() already exist in the standard LIBC
{
    printf("command send\n");
}

int message(serv_select_t *fonc)
{
    printf("command message\n");
}

int subscribe(serv_select_t *fonc)
{
    printf("command subscribe\n");
}

int subscribed(serv_select_t *fonc)
{
    printf("command subscribed\n");
}

int unsubscribe(serv_select_t *fonc)
{
    printf("command unsubscribe\n");
}

int use(serv_select_t *fonc)
{
    printf("command use\n");
}

int create(serv_select_t *fonc)
{
    printf("command create\n");
}

int list(serv_select_t *fonc)
{
    printf("command list\n");
}

int info(serv_select_t *fonc)
{
    printf("command info\n");
}