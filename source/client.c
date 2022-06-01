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

    while (1) {
        line_size = getline(&text, &len_size, stdin);
        nb_char_read = strlen(text);
        text[nb_char_read - 1] = '\0';
        send(sockfd, text, strlen(text), 0);
    }
}

int error_handle_client(int argc, char **argv)
{
    if (argc != 3)
        return -1;
}

int main(int argc, char ** argv)
{
    int sockfd = 0;
    int valread = 0;
    char buffer[1024];
    struct sockaddr_in addr;

    if (error_handle_client(argc, argv) == -1)
        return 84;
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