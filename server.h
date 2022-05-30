/*
** EPITECH PROJECT, 2022
** B-NWP-400-PAR-4-1-myteams-clement.mikula
** File description:
** server
*/

#include <sys/select.h>
#include <sys/socket.h>
#include <stddef.h>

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

void test();
int command(var_select_t *var);
// static const char *list_command[1] = {"HELP\0", NULL};

// static int (*function[1]) (char *) = {help};