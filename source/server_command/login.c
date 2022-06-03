/*
** EPITECH PROJECT, 2022
** MY_TEAMS
** File description:
** login
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include "../../include/server.h"


int check_if_user_exist(const char *username)
{
    FILE *file;
    if ((file = fopen(username, "r"))) {
        fclose(file);
        return 1;
    }
    return 0;
}

void login(serv_select_t *fonc, char **user_inputs)
{
    char *msg = "Logged in\n";

    printf("command login\n");

    /*if (error_handling(user_inputs) == -1) {
        send_failure_response_to_user(fonc);
    }*/

    /*if (check_if_user_exist(user_inputs) == -1) {
        create_new_user(user_inputs);
        login_user(user_inputs);
        send_success_response_to_user(fonc);
    } else {
        login_user(user_inputs);
        send_success_response_to_user(fonc);
    }*/


    // write(fonc->tab_sock[fonc->sock_pos], msg, strlen(msg));
    send(fonc->tab_sock[fonc->sock_pos], msg, strlen(msg), 0);
}