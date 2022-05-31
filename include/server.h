/*
** EPITECH PROJECT, 2022
** B-NWP-400-PAR-4-1-myteams-clement.mikula
** File description:
** server
*/

#include <sys/select.h>
#include <sys/socket.h>
// #include "test.c"
#include <stddef.h>
#include <string.h>

#pragma once

// enum command {
//     help,
//     login,
//     users,
//     logout,
//     user,
//     send,
//     messages,
//     subscribe,
//     subscribed,
//     unsubscribe,
//     use,
//     create,
//     list,
//     info
// };

typedef struct serv_select_s{
    fd_set master_fd;
    fd_set read_fd;
    int retval;
    int retaccept;
    int nb_sock;
    int *tab_sock;
    int sock_pos;
} serv_select_t;

typedef struct var_select_s{
    int hight_sock;
    char *text;
    int nb_char_read;
    socklen_t len_sock;
} var_select_t;

int command(var_select_t *var);

int help(char *x);
int login(char *x);
int users(char *x);
int logout(char *x);
int user(char *x);
int sendd(char *x);
int message(char *x);
int subscribe(char *x);
int subscribed(char *x);
int unsubscribe(char *x);
int use(char *x);
int create(char *x);
int list(char *x);
int info(char *x);

static const char *list_command[14] = {"/help", "/login", "/users",
                    "/logout", "/user", "/send", "/message"
                    ,"/subscribe", "/subscribed", "/unsubscribe",
                     "/use", "/create", "/list", NULL};

//int (*function[1])(char *) = {help};