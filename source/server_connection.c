/*
** EPITECH PROJECT, 2022
** B-NWP-400-PAR-4-1-myteams-clement.mikula
** File description:
** server_connection
*/

#include <stdlib.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include "../include/server.h"

int error_handle_server(int argc, char **argv)
{
    if (argc != 2)
        return -1;
}

int my_listen(int sockfd, char **argv)
{
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(atoi(argv[1]));
    addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        return EXIT_FAILURE;
    }
    if (listen(sockfd, SOMAXCONN) == -1) {
        return EXIT_FAILURE;
    }
    my_select(sockfd, addr);
}

int main(int argc, char **argv)
{
    int sockfd;

    if (error_handle_server(argc, argv) == -1)
        return 84;
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        return EXIT_FAILURE;
    }
    my_listen(sockfd, argv);
}