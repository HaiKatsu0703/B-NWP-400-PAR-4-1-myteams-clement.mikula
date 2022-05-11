/*
** EPITECH PROJECT, 2022
** B-NWP-400-PAR-4-1-myteams-clement.mikula
** File description:
** server
*/

#include <sys/select.h>
#include <sys/socket.h>

#pragma once

typedef struct serv_select_s{
    fd_set read_fd;
    int retval;
    int retaccept;
} serv_select_t;

typedef struct var_select_s{
    int hight_sock;
    char *text;
    int nb_char_read;
    socklen_t len_sock;
} var_select_t;

typedef struct val_s {
    char buffer[1024];
} val_t;