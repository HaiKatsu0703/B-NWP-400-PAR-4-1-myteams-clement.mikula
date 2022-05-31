/*
** EPITECH PROJECT, 2022
** B-NWP-400-PAR-4-1-myteams-clement.mikula
** File description:
** client
*/

#include <arpa/inet.h>
#include <stdio.h>
#include <string.h>
#include <sys/select.h>
#include <sys/socket.h>
#include <unistd.h>
#include <stdlib.h>
#include "../include/server.h"

int my_select(int sockfd, struct sockaddr_in addr)
{
    ssize_t line_size;
    ssize_t len_size = 100;
    fd_set read_fd;
    char *text = NULL;
    int retval = 0;
    int hight_sock = sockfd;
    int nb_char_read;

    // FD_ZERO(&read_fd);
    // FD_SET(hight_sock, &read_fd);
    while (1) {
        line_size = getline(&text, &len_size, stdin);
        nb_char_read = strlen(text);
        text[nb_char_read - 1] = '\0';
        // printf("[%s]\n", text);
        send(sockfd, text, strlen(text), 0);
        // retval = select(sockfd + 1, &read_fd, NULL, NULL, NULL);
        // printf("b\n");
        // if (retval == -1) {
        //     perror("select()");
        //     return EXIT_FAILURE;
        // }
        // } else if (FD_ISSET(sockfd, &read_fd)) {

            // send(sockfd, val,sizeof(val_t));
        // }
    }
}

int main(int argc, char ** argv)
{
    int sockfd = 0;
    int valread = 0;
    char buffer[1024];
    struct sockaddr_in addr;

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        printf("Socket creation error \n");
        return -1;
    }
    addr.sin_family = AF_INET;
    addr.sin_port = htons(atoi(argv[2]));
    addr.sin_addr.s_addr = inet_addr(argv[1]);
    if (connect(sockfd, (struct sockaddr *) &addr, sizeof(addr)) < 0) {
        printf("Error connect\n");
        return -1;
    }
    my_select(sockfd, addr);
}