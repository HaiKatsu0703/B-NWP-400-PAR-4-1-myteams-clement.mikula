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

typedef struct user_info_to_send_to_command_s{
    int nb_args;
    char **list_args;
} user_info_to_send_to_command_t;

int command(var_select_t *var, serv_select_t *fonc);
int my_select(int sockfd, struct sockaddr_in addr);

void help(serv_select_t *fonc, char **user_inputs);
void login(serv_select_t *fonc, char **user_inputs);
void users(serv_select_t *fonc, char **user_inputs);
void logout(serv_select_t *fonc, char **user_inputs);
void user(serv_select_t *fonc, char **user_inputs);
void sendd(serv_select_t *fonc, char **user_inputs);
void message(serv_select_t *fonc, char **user_inputs);
void subscribe(serv_select_t *fonc, char **user_inputs);
void subscribed(serv_select_t *fonc, char **user_inputs);
void unsubscribe(serv_select_t *fonc, char **user_inputs);
void use(serv_select_t *fonc, char **user_inputs);
void create(serv_select_t *fonc, char **user_inputs);
void list(serv_select_t *fonc, char **user_inputs);
void info(serv_select_t *fonc, char **user_inputs);

char **str_split(char const *str, char const *delim);

static const char *list_command[14] = {"/help", "/login", "/users",
                    "/logout", "/user", "/send", "/message",
                    "/subscribe", "/subscribed", "/unsubscribe",
                    "/use", "/create", "/list", NULL};