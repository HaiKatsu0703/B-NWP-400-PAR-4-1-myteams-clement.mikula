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
#include "server.h"

// int handle_client(int clifd)
// {
//     char buff[256];
//     int len;

//     while ((len = read(clifd, buff, sizeof(buff))) > 0) {
//         write(1, buff, len);
//     }
//     if(len == -1) {
//         perror("read");
//         return EXIT_FAILURE;
//     }
//     return EXIT_SUCCESS;
// }

int my_read(serv_select_t fonc, var_select_t var){
    var.text = malloc(sizeof(char) * 100);
    var.nb_char_read = read(fonc.retaccept, var.text, 1024);
    printf("%s\n", var.text);
    if ((var.nb_char_read) <= 0) {
        printf("exit\n");
        FD_CLR(fonc.retaccept, &fonc.read_fd);
        free(var.text);
        return 0;
    } else {
        var.text[var.nb_char_read] = '\0';
        printf(var.text);
    }
}

serv_select_t my_accept(struct sockaddr_in addr, serv_select_t fonc, int sockfd, var_select_t var) {
    printf("Des données sont disponibles maintenant\n");
    fonc.retaccept = accept(sockfd, (struct sockaddr *) &addr, &var.len_sock);
    if (fonc.retaccept == -1)
        perror("accept");
    FD_SET(fonc.retaccept, &fonc.read_fd);
    return fonc;
}

int my_select(int sockfd, struct sockaddr_in addr) {
    serv_select_t fonc;
    var_select_t var;
    var.hight_sock = sockfd;
    var.len_sock = sizeof(addr);

    FD_ZERO(&fonc.read_fd);
    FD_SET(var.hight_sock, &fonc.read_fd);
    while(1) {
        fonc.retval = select(var.hight_sock + 1, &fonc.read_fd, NULL, NULL, NULL);
        if (fonc.retval == -1) {
            perror("select()");
            return EXIT_FAILURE;
        } else if (FD_ISSET(sockfd, &fonc.read_fd)) {
            fonc = my_accept(addr, fonc, sockfd, var);
            if (fonc.retaccept > var.hight_sock)
                var.hight_sock = fonc.retaccept;
        } else if (FD_ISSET(fonc.retaccept, &fonc.read_fd)) {
            if (my_read(fonc, var) == 0)
                return 0;
        }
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
