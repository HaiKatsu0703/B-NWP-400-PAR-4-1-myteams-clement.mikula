/*
** EPITECH PROJECT, 2022
** B-NWP-400-PAR-4-1-myteams-clement.mikula
** File description:
** server
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <sys/select.h>
#include <sys/socket.h>
#include <sys/types.h>
#include "../include/server.h"

int my_read(serv_select_t *fonc, var_select_t *var){
    var->text = malloc(sizeof(char) * 100);
    var->nb_char_read = read(fonc->tab_sock[fonc->sock_pos], var->text, 1024);
    if ((var->nb_char_read) <= 0) {
        printf("Client %d exit\n", fonc->sock_pos);
        FD_CLR(fonc->tab_sock[fonc->sock_pos], &fonc->read_fd);
        free(var->text);
        fonc->tab_sock[fonc->sock_pos] = 0;
        return 0;
    } else {
        var->text[var->nb_char_read] = '\0';
        if (command(var, fonc) == -1)
            return -1;
    }
}

serv_select_t my_accept(struct sockaddr_in addr, serv_select_t fonc, int sockfd, var_select_t var)
{
    int ret_accept = 0;

    if (FD_ISSET(sockfd, &fonc.read_fd))
        ret_accept = accept(sockfd, (struct sockaddr *) &addr, &var.len_sock);

    if (ret_accept < 0)
        exit(84);
    if (ret_accept > 0)
        for (int i = 0; i != fonc.nb_simultaneous_client; i++) {
            if (fonc.tab_sock[i] == 0) { //prevent other users than the first to 
                fonc.tab_sock[i] = ret_accept;
                //dprintf(ret_accept, "Client %d successfully connected ACCEPT\n", i);
                printf("Client %d successfully connected ACCEPT\n", i);
                break;
            }
        }
    return fonc;
}

void set_client(serv_select_t *fonc, var_select_t *var)
{
    int curr_client = 0;

    for (int i = 0; i != fonc->nb_simultaneous_client; i++) {
        curr_client = fonc->tab_sock[i];
        if (curr_client > 0) {
            FD_SET(curr_client, &fonc->read_fd);
            // dprintf(curr_client, "Client %d successfully connected CLI 1\n", i);
            // printf("Client %d successfully connected CLI 1\n", i);
        }
        if (curr_client > var->hight_sock) {
            var->hight_sock = curr_client;
            // dprintf(curr_client, "Client %d successfully connected CLI 2\n", i);
            // printf("Client %d successfully connected CLI 2\n", i);
        }
    }
}

void read_client(serv_select_t *fonc, var_select_t *var)
{
    int curr_client = 0;

    for (int i = 0; i != fonc->nb_simultaneous_client; i++) {
        curr_client = fonc->tab_sock[i];
        fonc->sock_pos = i;
        if (FD_ISSET(curr_client, &fonc->read_fd)) {
            my_read(fonc, var);
        }
    }
}

int my_select(int sockfd, struct sockaddr_in addr)
{
    serv_select_t fonc;
    var_select_t var;
    fonc.nb_simultaneous_client = 30;
    fonc.tab_sock = malloc(sizeof(int) * fonc.nb_simultaneous_client);
    fonc.sock_pos = 0;
    fonc.users = malloc(sizeof(char *) * 30);
    var.hight_sock = sockfd;
    var.len_sock = sizeof(addr);

    for (int i = 0; i != fonc.nb_simultaneous_client; i++)
        fonc.tab_sock[i] = 0;
    while (1) {
        FD_ZERO(&fonc.read_fd);
        FD_ZERO(&fonc.write_fd);

        FD_SET(sockfd, &fonc.read_fd);
        FD_SET(sockfd,&fonc.write_fd);

        var.hight_sock = sockfd;
        set_client(&fonc, &var);
        fonc.retval = select(var.hight_sock + 1, &fonc.read_fd, &fonc.write_fd, NULL, NULL);
        if (fonc.retval == -1)
            return EXIT_FAILURE;
        my_accept(addr, fonc, sockfd, var);
        read_client(&fonc, &var);
    }
}
