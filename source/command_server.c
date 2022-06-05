/*
** EPITECH PROJECT, 2022
** B-NWP-400-PAR-4-1-myteams-clement.mikula
** File description:
** command_server
*/

#include <stdio.h>
#include <stdlib.h>
#include "../include/server.h"

char **parse_client_input_to_tab(char *user_input)
{
    char **list_args = NULL;

    list_args = str_split(user_input," ");

    printf("\nparsing of the user inputs\n");
    for (size_t i = 0; list_args[i] != NULL; i++) {
        printf("%ld\t%s\n",i,list_args[i]);
    }
    printf("\n");
    /*int nb_args = 0;

    char *strToken = strtok (user_input, " ");
    while ( strToken != NULL ) {
        nb_args++;
        strToken = strtok (NULL, " ");
    }

    list_args = malloc(sizeof(void) * nb_args);
    reallocarray(list_args,);

    char *strToken = strtok (user_input, " ");
    while ( strToken != NULL ) {
        printf ( "%s\n", strToken );
        list_args[nb_args] = strToken;
        nb_args++;
        // On demande le token suivant.
        strToken = strtok (NULL, " ");
    

    for (size_t i = 0; user_input[i] < '\0'; i++)
    {
        list_args[nb_args] = strtok(user_input, " ");
    }*/
    return list_args;
}

int command(var_select_t *var, serv_select_t *fonc) {
    char **user_inputs = NULL;
    void (*function[14])(serv_select_t *, char **) = {help, login, users, logout, user, sendd,
                                message, subscribe, subscribed, unsubscribe,
                                use, create, list, info};

    user_inputs = parse_client_input_to_tab(var->text);

    for (int i = 0; list_command[i] != NULL; i += 1) {
        if (strcmp(list_command[i], user_inputs[0]) == 0) {
            (*function[i])(fonc,user_inputs);
            return 0;
        }
    }
}
