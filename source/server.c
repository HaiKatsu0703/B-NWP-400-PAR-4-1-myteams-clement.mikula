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
#include <sys/select.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <sys/types.h>
#include "../include/server.h"

int my_read(serv_select_t *fonc, var_select_t *var, int pos){
    var->text = malloc(sizeof(char) * 100);
    var->nb_char_read = read(fonc->tab_sock[pos], var->text, 1024);
    if ((var->nb_char_read) <= 0) {
        printf("exit\n");
        FD_CLR(fonc->tab_sock[pos], &fonc->read_fd);
        free(var->text);
        return 0;
    } else {
        var->text[var->nb_char_read] = '\0';
        printf("%s\n",var->text);
    }
}

serv_select_t my_accept(struct sockaddr_in addr, serv_select_t fonc, int sockfd, var_select_t var) {
    
    int ret_accept = 0;

    if (FD_ISSET(sockfd, &fonc.read_fd))
        ret_accept = accept(sockfd, (struct sockaddr *) &addr, &var.len_sock);

    if (ret_accept < 0)
        exit(84);
    
    if (ret_accept > 0)
        for (int i = 0; i != 10; i++)
            if (fonc.tab_sock[i] == 0) {
                fonc.tab_sock[i] = ret_accept;
                break;
            }
    return fonc;
}

//void add_client(serv_select_t *fonc, int ret_accept)
//{
//    if (ret_accept > 0)
//        for (int i = 0; i != 10; i++)
//            if (fonc->tab_sock[i] == 0) {
//                fonc->tab_sock[i] = ret_accept;
//                break;
//            }
//}

void set_client(serv_select_t *fonc, var_select_t *var)
{
    int curr_client = 0;

    for (int i = 0; i != 10; i++) {
        curr_client = fonc->tab_sock[i];

        if (curr_client > 0)
            FD_SET(curr_client, &fonc->read_fd);
        
        if (curr_client > var->hight_sock)
            var->hight_sock = curr_client;
    }
}

void read_client(serv_select_t *fonc, var_select_t *var)
{
    int curr_client = 0;

    for (int i = 0; i != 10; i++) {
        curr_client = fonc->tab_sock[i];
        if (FD_ISSET(curr_client, &fonc->read_fd))
            my_read(fonc, var, i);
    }
}

int my_select(int sockfd, struct sockaddr_in addr) {
    serv_select_t fonc;
    var_select_t var;
    fonc.tab_sock = malloc(sizeof(int) * 10);
    fonc.sock_pos = 0;
    fonc.nb_sock = 1;
    var.hight_sock = sockfd;
    var.len_sock = sizeof(addr);

    for (int i = 0; i != 10; i++)
        fonc.tab_sock[i] = 0;

    while(1) {
        FD_ZERO(&fonc.read_fd);
        FD_SET(sockfd, &fonc.read_fd);
        var.hight_sock = sockfd;

        set_client(&fonc, &var);

        fonc.retval = select(var.hight_sock + 1, &fonc.read_fd, NULL, NULL, NULL);

        if (fonc.retval == -1) {
            //perror("select()");
            return EXIT_FAILURE;
        }

        my_accept(addr, fonc, sockfd, var);

        read_client(&fonc, &var);
    }
}

int my_listen(int sockfd, char **argv)
{
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(atoi(argv[1]));
    addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) == -1) 
    {
        perror("bind");
        return EXIT_FAILURE;
    }
    if (listen(sockfd, SOMAXCONN) == -1) 
    {
        perror("listen");
        return EXIT_FAILURE;
    }
    my_select(sockfd, addr);
}

int main(int argc, char **argv) 
{
    int sockfd;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }
    my_listen(sockfd, argv);
}
