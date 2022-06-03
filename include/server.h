/*
** EPITECH PROJECT, 2022
** B-NWP-400-PAR-4-1-myteams-clement.mikula
** File description:
** server
*/

#include <sys/select.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <stddef.h>
#include <string.h>

#pragma once

typedef struct serv_select_s{
    fd_set master_fd;
    fd_set read_fd;
    fd_set write_fd;
    int retval;
    int retaccept;
    int nb_sock;
    int *tab_sock;
    int sock_pos;
    int nb_simultaneous_client;
    char **users;
} serv_select_t;

typedef struct var_select_s{
    int hight_sock;
    char *text;
    int nb_char_read;
    socklen_t len_sock;
} var_select_t;

int command(var_select_t *var, serv_select_t *fonc);
int my_select(int sockfd, struct sockaddr_in addr);

int help(serv_select_t *fonc);
int login(serv_select_t *fonc);
int users(serv_select_t *fonc);
int logout(serv_select_t *fonc);
int user(serv_select_t *fonc);
int sendd(serv_select_t *fonc);
int message(serv_select_t *fonc);
int subscribe(serv_select_t *fonc);
int subscribed(serv_select_t *fonc);
int unsubscribe(serv_select_t *fonc);
int use(serv_select_t *fonc);
int create(serv_select_t *fonc);
int list(serv_select_t *fonc);
int info(serv_select_t *fonc);

static const char *list_command[14] = {"/help", "/login", "/users",
                    "/logout", "/user", "/send", "/message",
                    "/subscribe", "/subscribed", "/unsubscribe",
                    "/use", "/create", "/list", NULL};