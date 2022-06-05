SRC_CLIENT	=	source/client.c  \
				source/server_command/my_str_to_word_array.c \

SRC_SERVER	=	source/server.c \
				source/command_server.c	\
				source/server_command/command_list.c	\
				source/server_command/login.c	\
				source/server_command/my_str_to_word_array.c \
				source/server_connection.c	\
				source/list_command_client.c	\

OBJ_CLIENT	=	$(SRC_CLIENT:.c=.o)

OBJ_SERVER	=	$(SRC_SERVER:.c=.o)

NAME_SERVER	=	myteams_server

NAME_CLIENT	=	myteams_cli

all:	compile

compile: $(OBJ_CLIENT) $(OBJ_SERVER)
		gcc -o $(NAME_CLIENT) $(OBJ_CLIENT) -Wall -Wextra -L ./libs/myteams -l myteams
		gcc -o $(NAME_SERVER) $(OBJ_SERVER) -Wall -Wextra -L ./libs/myteams -l myteams -l uuid

clean:
		rm -f $(OBJ_SERVER)
		rm -f $(OBJ_CLIENT)


fclean: clean
		rm -f $(NAME_SERVER)
		rm -f $(NAME_CLIENT)

re:	fclean all
