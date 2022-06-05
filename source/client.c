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
#include "../include/client.h"
#include "../libs/myteams/logging_client.h"

void login_cli(char **buff)
{
    client_event_logged_in(buff[2], buff[3]);
}

void help_cli(char **buff)
{
    printf("HELP\n");
}

int call_lib_fonc(char *buff)
{
    void (*function[2])(char **) = {help_cli, login_cli};
    char **parsed_buff = str_split(buff, " ");

    for (int i = 0; list_command_cli[i] != NULL; i += 1) {
        if (strcmp(list_command_cli [i], parsed_buff[0]) == 0) {
            (*function[i])(parsed_buff);
            return 0;
        }
    }
}

void receive_message_from_server(int sockfd)
{
    char buff[1024];
    //char *str;
    //int i = 0;

    //read(sockfd, &buff, 100);
    memset(buff, 0, 1024);
    recv(sockfd,&buff,sizeof(buff),0); //FLAG NON BLOQUANT OU RECV
    //for (; buff[i] != '\0'; i++);
//
    //str = malloc(sizeof(char) * i);
    //for (int j = 0; j != i ; j++)
    //    str[j] = buff[j];
    //memcpy(str, buff[0], 12);
    //printf("%s\n", "yo");
    call_lib_fonc(buff);
    write(0, buff, strlen(buff));
}

void send_message_to_server(int sockfd, char *text)
{
    // char text[1024];

    // recv(0,&text,len_size,0);
    // printf("YOU JUST SEND ME [%s]\n",text);
    int nb_char_read;
    nb_char_read = strlen(text);
    text[nb_char_read - 1] = '\0';
    send(sockfd, text, strlen(text), 0);
}

//!!! SEGFAULT IF USER INPUT IS SUPERIOR
void receive_input_from_user(char *buff)
{
    // char *text = NULL;
    ssize_t len_size = 150;
    int len_message_read = getline(&buff, &len_size, stdin);
    if (len_message_read > len_size) {
        printf("message is too long !\n");
        memset(buff,0,1024);
    }
    // return ;
}

int my_select(int sockfd, struct sockaddr_in addr)
{
    ssize_t line_size;
    fd_set read_fd;
    fd_set write_fd;
    int retval = 0;
    int hight_sock = sockfd;
    char *buff = malloc(0);
    // char *text;

    while (1) {
        FD_ZERO(&read_fd);
        FD_ZERO(&write_fd);

        FD_SET(sockfd, &read_fd);
        FD_SET(sockfd, &write_fd);
        FD_SET(STDIN_FILENO,&read_fd);

        if (select(sockfd + 1, &read_fd, &write_fd, NULL, NULL) == -1)
            return EXIT_FAILURE;
        if (FD_ISSET(sockfd, &read_fd)) {
            receive_message_from_server(sockfd);
        }
        //POLL ?
        //SIGNAL COTE CLIENT
        if (FD_ISSET(STDIN_FILENO,&read_fd)) {
            receive_input_from_user(buff);
            if (FD_ISSET(sockfd, &write_fd)) { //is it even useful ?
                send_message_to_server(sockfd,buff);
            }
        }
    }
}

int error_handle_client(int argc, char **argv)
{
    if (argc != 3) {
        return -1;
    }
    return 0;
}

int main(int argc, char ** argv)
{
    int sockfd = 0;
    int valread = 0;
    char buffer[1024];
    struct sockaddr_in addr;
    int count = 0;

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