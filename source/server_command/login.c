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
    strcpy(database_path,"./database/users/");
    strcat(database_path,username);
    // printf("res result %s\n",database_path);

    FILE *file;
    if ((file = fopen(database_path, "r"))) {
        fclose(file);
        return 1;
    }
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

void send_success_response_to_user(serv_select_t *fonc, char *user)
{
    // char *login_message = "LOGIN OK";
    char *message = malloc(10 + strlen(user) + 1);
    strcpy(message, "LOGIN OK ");
    strcat(message, user);
    strcat(message, "\n");

    if (send(fonc->tab_sock[fonc->sock_pos], message, 100, 0) == -1) {
        printf("error: can't send response to login request\n");
    }
}

char *generate_uuid()
{
    uuid_t uuid;
    char *uuid_str = malloc(sizeof(char) * 37);

    uuid_generate_time_safe(uuid);
    uuid_unparse_lower(uuid, uuid_str);
    // printf("generate uuid=%s\n", uuid_str);
    return uuid_str;
}

char *create_new_user(char *username)
{
    char *uuid = NULL;
    char *database_path = malloc(sizeof(char) * 100);
    char *info_user = malloc(sizeof(char) * 100);

    strcpy(database_path,"./database/users/");
    strcat(database_path,username);

    FILE *file;
    file = fopen(database_path, "w");
    printf("username wanted for creation %s\n",database_path);
    if (file == NULL) {
        printf("ERROR: can't open file\n");
        return NULL;
    }
    uuid = generate_uuid();
    printf("%s\n",uuid);
    strcat(info_user, uuid);
    strcat(info_user, " ");
    strcat(info_user, username);
    // printf("info_user = %s\n", info_user);
    fputs(uuid,file);

    fclose(file);
    return info_user;
}

void login(serv_select_t *fonc, char **user_inputs)
{
    char *msg = "Logged in\n";
    char *user = malloc(100);

    printf("command login\n");

    if (error_handling_login(user_inputs) != 0) {
        send_failure_response_to_user(fonc);
        return;
    }

    if (check_if_user_exist(user_inputs[1]) == 0) {
        user = create_new_user(user_inputs[1]);
        // login_user(user_inputs);
        send_success_response_to_user(fonc, user);
        // logging success lib server
    } else {
        // login_user(user_inputs);
        send_success_response_to_user(fonc, user);
        // logging success lib server
    }
}