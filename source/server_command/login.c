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
#include <sys/stat.h>
#include <sys/types.h>
#include <uuid/uuid.h>
#include "../../include/server.h"
#include "../../libs/myteams/logging_server.h"

int check_if_user_exist(const char *username)
{
    // server_event_user_logged_in("test");
    // char database_path[100] = "./database/users/";
    char *database_path = malloc(sizeof(char) * 100);
    database_path = "./database/users/";
    strcat(database_path,username);
    // printf("res result %s\n",database_path);

    /*FILE *file;
    if ((file = fopen(res, "r"))) {
        fclose(file);
        return 1;
    }*/
    return 0;
}

int error_handling_login(char **user_inputs)
{
    size_t counter = 0;

    for (; user_inputs[counter] != NULL; counter++);

    if (counter != 2) {
        return -1;
    }
    return 0;
    
}

void send_failure_response_to_user(serv_select_t *fonc)
{
    if (send(fonc->tab_sock[fonc->sock_pos],"LOGIN KO\n",10,0) == -1) {
        printf("error: can't send response to login request\n");
    }
}

void send_success_response_to_user(serv_select_t *fonc)
{
    if (send(fonc->tab_sock[fonc->sock_pos],"LOGIN OK\n",10,0) == -1) {
        printf("error: can't send response to login request\n");
    }
}

char *generate_uuid()
{
    uuid_t uuid;
    char *uuid_str = malloc(sizeof(char) * 37);

    uuid_generate_time_safe(uuid);
    uuid_unparse_lower(uuid, uuid_str);
    printf("generate uuid=%s\n", uuid_str);
    return uuid_str;
}

void create_new_user(char *username)
{
    char *database_path = malloc(sizeof(char) * 100);
    char *res = strcat(database_path,username);

    FILE *file;
    if ((file = fopen(res, "rw"))) {
        printf("%s\n",generate_uuid());
        // fprintf("%s",);
        fclose(file);
    }
}

void login(serv_select_t *fonc, char **user_inputs)
{
    char *msg = "Logged in\n";

    printf("command login\n");

    if (error_handling_login(user_inputs) != 0) {
        send_failure_response_to_user(fonc);
        return;
    }

    // printf("result of the user exist function ?%d\n",check_if_user_exist(user_inputs[1]));
    // if (check_if_user_exist(user_inputs[1]) == -1) {
        // printf(" ");
    // }
        /*create_new_user(user_inputs[1]);
        login_user(user_inputs);
        send_success_response_to_user(fonc);
    } else {
        login_user(user_inputs);
        send_success_response_to_user(fonc);
    }*/


    // write(fonc->tab_sock[fonc->sock_pos], msg, strlen(msg));
    // send(fonc->tab_sock[fonc->sock_pos], msg, strlen(msg), 0);
}