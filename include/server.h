/*
** EPITECH PROJECT, 2022
** B-NWP-400-PAR-4-1-myteams-clement.mikula
** File description:
** server
*/

#include <sys/select.h>
#include <sys/socket.h>
// #include "test.c"

#pragma once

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