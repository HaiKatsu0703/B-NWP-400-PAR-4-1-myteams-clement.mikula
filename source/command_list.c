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
    char *alrd = "Can't connect alredy connected\n";
    int count = 0;
    char *tmp;

    //if (fonc->users[fonc->sock_pos] != NULL) {
    //     write(fonc->tab_sock[fonc->sock_pos], alrd, strlen(alrd));
    //    return;
    //}
    //for (int i = 0; i != 30; ++i)
    //    if ((strcmp(tmp, fonc->users[i])))
    //        count++;
    //if (count != 0) {
    //    fonc->users[fonc->sock_pos] = tmp;
    printf("command login\n");
    write(fonc->tab_sock[fonc->sock_pos], msg, strlen(msg));
    //}
    //else
    //    write(fonc->tab_sock[fonc->sock_pos], alrd, strlen(alrd));

}

int users(serv_select_t *fonc)
{
    char *msg = "User\n";

    printf("command users\n");
    write(fonc->tab_sock[fonc->sock_pos], msg, strlen(msg));
}

int logout(serv_select_t *fonc)
{
    char *msg = "Logout\n";
    char *no_user = "Can't logout no user logged in\n";
    
    //if (fonc->users[fonc->sock_pos] != NULL) {
    //    write(fonc->tab_sock[fonc->sock_pos], no_user, strlen(no_user));
    //    return;
    //}
    //for (int i = 0; i != 30; ++i)
    //    if ((strcmp(tmp, fonc->users[i])))
    //        count++;
    //if (count != 0) {
    //    fonc->users[fonc->sock_pos] = tmp;
    printf("command logout\n");
    write(fonc->tab_sock[fonc->sock_pos], msg, strlen(msg));
    //}
    //else
    //    write(fonc->tab_sock[fonc->sock_pos], no_user, strlen(no_user));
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