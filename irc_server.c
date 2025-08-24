#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
#include "stb_ds.h"

#include "uthash.h"
#include "sds.h"

#include "irc_server.h"
#include "irc_replies.h"
#include "parser.h"

// commands
void nick_command(IrcServer* server, User* user, IrcMessage* message)
{
    if (message->params_count != 1) {
            const char* msg = "431 :No nickname given\r\n";
            send(user->client_fd, msg, strlen(msg), 0);
            return;
        }

        char* nickname = strdup(message->params[0]);
        user->nickname = nickname;
        user->received_nickname = true;

        HASH_ADD_KEYPTR(hh_nick, server->nick_to_users, user->nickname, strlen(user->nickname), user);
}

void user_command(User* user, IrcMessage* message)
{
    if (message->params_count != 4) {
        const char* msg = "461 :Not enough parameters";
        send(user->client_fd, msg, strlen(msg), 0);
        return;
    }
    char* username = message->params[0];
    char* hostname = message->params[1];
    char* servername = message->params[2];
    char* realname = message->params[2];

    user->username = strdup(username);
    user->hostname = strdup(hostname);
    user->servername = strdup(servername);
    user->realname = strdup(realname);
    user->received_user = true;

    // if (user->received_nickname && user->received_nickname) {
    //     char buf[512];
    //     snprintf(buf, sizeof(buf),
    //              ":%s 001 %s :Welcome to the Internet Relay Network %s!%s@%s\r\n",
    //              "myserver", user->nickname, user->nickname, user->username, user->hostname);
    //     send(user->client_fd, buf, strlen(buf), 0);
    // }
}

void ping_command(User* user, IrcMessage* message)
{
    if (!user->registered) {
        irc_send_error(user, 461, "", ":You have not registered");
        return;
    }

    if (message->params_count != 1) {
        irc_send_error(user, 409, "", ":No origin specified");
        return;
    }
    char* server1 = message->params[0];

    char* response = sdsnew("PONG ");
    response = sdscat(response, server1);
    response = sdscat(response, "\r\n");
    send(user->client_fd, response, sdslen(response), 0);

    sdsfree(response);
}

// move to irc_utils.c
bool is_channel(char* name)
{
    if (name == NULL || name[0] == '\0') {
        return false;
    }

    return (name[0] == '#' ||
            name[0] == '&' ||
            name[0] == '!' ||
            name[0] == '+');
}

void privmsg_command(IrcServer* server, User* user, IrcMessage* message)
{
    if (message->params_count < 2) {
        // send_numeric(sender->client_fd, "461", "PRIVMSG", "Not enough parameters");
        return;
    }
    char* target = message->params[0];
    char* text = message->params[1];

    if (is_channel(target)) {
        // handle channel stuff
    } else {
        // TODO: I need to loopkup using the nickname, no socket fd
        // HASH_FIND_STR()
        User* receiver = find_user(server->users, user->client_fd);
        if (receiver == NULL) {
            char* msg = ":No such nick/channel";
            send(user->client_fd, msg, strlen(msg), 0);
            return;
        }
        // reformat the text to have the sender. example: :bob

        send(receiver->client_fd, text, strlen(text), 0);
    }
    // TODO: handle if target is a server
}

void join_command(IrcServer* server, User* user, IrcMessage* message)
{
    if (message->params_count < 1) {
        char* buf = "JOIN :Not enough parameters";
        send(user->client_fd, buf, strlen(buf), 0);
        return;
    }
    char* name = message->params[0];

    Channel* channel;

    HASH_FIND_PTR(server->channels, name, channel);

    if (channel == NULL) {
        channel = channel_new(name);
        channel_set_owner(channel, user->nickname);

        irc_server_add_channel(server, channel);
    }
    channel_add_user(channel, user);

    // notify all users
    char buffer[512];
        snprintf(buffer, sizeof(buffer), ":%s!%s@%s JOIN :%s\r\n", user->nickname, user->username, user->hostname, channel->name);

    channel_broadcast(channel, buffer);
}

void part_command(IrcServer* server, User* user, IrcMessage* message)
{
    if (message->params_count < 1) {
        irc_send_error(user, ERR_NEEDMOREPARAMS, "PART", "Not enough parameters");
        return;
    }
    char* name = message->params[0];

    Channel* chan = channel_find(server, name);
    if (!chan) {
        irc_send_error(user, ERR_NOSUCHCHANNEL, name, "No such channel");
        return;
    }

    if (!channel_has_user(chan, user)) {
        irc_send_error(user, ERR_NOTONCHANNEL, name, "You're not on that channel");
        return;
    }
    channel_remove_user(chan, user);

    sds buffer = sdsempty();
    buffer = sdscatfmt(buffer, ":%s!%s@%s PART %s\r\n",
                        user->nickname, user->username, user->hostname, chan->name);
    channel_broadcast(chan, buffer);
    sdsfree(buffer);
}

void kick_command(IrcServer* server, User* user, IrcMessage* message)
{
    if (message->params_count < 2) {
        // send_error();
        return;
    }
    char* channel_name = message->params[0];
    char* user_name = message->params[1];
    char* reason = user_name;
    if (message->params[2]) {
        reason = message->params[2];
    }
    // get channel by name

}

void quit_command(IrcServer* server, User* user, IrcMessage* message)
{
    if (!user->registered) {
        // send_error(user->client_fd, "User not registered");
        return;
    }

    // if you don't send a reason, the nickname becomes the reason
    char* reason = "Client Quit";
    if (message->params_count > 0 && message->params[0] != NULL) {
        reason = message->params[0];
    }

    // notify channels user is leaving

    // remove_user_from_all_channels();

    // TODO: send message to all channels that the user is part
    // remove_user_from_server();
    HASH_DELETE(hh_fd, server->users, user);
    // HASH_DEL(server->users, user);
    HASH_DELETE(hh_fd, server->nick_to_users, user);
    // HASH_DEL(server->nick_to_users, user);
    // TODO: delete from hashtable nicks
    close(user->client_fd);
    free_user(user);
}

void names_command(IrcServer* server, User* user, IrcMessage* message)
{
    if (message->params_count == 0) {
        // display_all_channels_users
        return;
    }
    char* name = message->params[0];

    Channel* chan;
    HASH_FIND_STR(server->channels, name, chan);
    if (chan == NULL) {
        char buffer[248];
        snprintf(buffer, strlen(buffer), "403 %s %s :No such channel", user->nickname, name);
        send(user->client_fd, buffer, strlen(buffer), 0);
        return;
    }

    User* current_user, *temp;

    sds msg = sdsempty();
    sdscat(msg, ":myserver 353 ");
    sdscat(msg, user->nickname);
    sdscat(msg, " = ");
    sdscat(msg, chan->name);
    sdscat(msg, " :");

    HASH_ITER(hh_channel, chan->users, current_user, temp)
    {
        sdscat(msg, current_user->nickname);
        sdscat(msg, " ");
    }
    sdscat(msg, "\r\n");
    send(user->client_fd, msg, strlen(msg), 0);
    sdsfree(msg);

    char msg2[256];
    snprintf(msg2, sizeof(msg2), ":myserver 366 %s %s :End of /NAMES list\r\n",
             user->nickname, chan->name);
    send(user->client_fd, msg2, strlen(msg2), 0);
}

// Server
IrcServer* irc_server_new(int port)
{
    IrcServer* server = malloc(sizeof(IrcServer));
    server->socket = -1;
    server->port = port;
    server->addrlen = 0;
    server->users = NULL;
    server->nick_to_users = NULL;
    server->channels = NULL;

    server->running = false;

    return server;
}

void irc_server_add_channel(IrcServer* server, Channel* channel)
{
    char* name = channel->name;
    HASH_ADD_STR(server->channels, name, channel);
}

int irc_server_listen(IrcServer* server)
{
    server->socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server->socket < 0) {
        return -1;
    }
    int opt = 1;
    if (setsockopt(
        server->socket, SOL_SOCKET,
        SO_REUSEADDR | SO_REUSEPORT, &opt,
        sizeof(opt)) < 0) {
        return -1;
    }
    struct sockaddr_in address;
    server->addrlen = sizeof(address);
    server->address.sin_family = AF_INET;
    server->address.sin_addr.s_addr = INADDR_ANY;
    server->address.sin_port = htons(server->port);
    if (bind(server->socket, (struct sockaddr*)&server->address, sizeof(server->address)) < 0) {
        return -1;
    }
    if (listen(server->socket, 3) < 0) {
        return -1;
    }
    return 0;
}

void irc_server_run(IrcServer* server)
{
    server->running = true;

    while (server->running) {
        int client_fd = accept(server->socket, (struct sockaddr*)&server->address,
                &server->addrlen);
        if (client_fd < 0) {
            break;
        }
        printf("client connected\n");
        add_user(&server->users, client_fd);

        while (1) {
            char buffer[1024] = {0};
            int valread = read(client_fd, buffer, 1024 - 1);
            if (valread == -1) {
                printf("failed reading message\n");
            }
            User* user = find_user(server->users, client_fd);
            if (user == NULL) {
                printf("user not found\n");
                continue;
            }
            user->buffer = sdscat(user->buffer, buffer);

            char* line;
            while ((line = user_extract_line(user)) != NULL) {
                printf("%s\n", line);
                IrcMessage* message = parse(line);
                if (strcmp(message->command, "NICK") == 0) {
                    nick_command(server, user, message);
                } else if (strcmp(message->command, "USER") == 0) {
                    user_command(user, message);
                } else if (strcmp(message->command, "PING") == 0) {
                    ping_command(user, message);
                } else if (strcmp(message->command, "PRIVMSG") == 0) {
                    privmsg_command(server, user, message);
                } else if (strcmp(message->command, "QUIT") == 0) {
                    quit_command(server, user, message);
                } else if (strcmp(message->command, "JOIN") == 0) {
                    join_command(server, user, message);
                } else if (strcmp(message->command, "PART") == 0) {
                    part_command(server, user, message);
                } else if (strcmp(message->command, "KICK") == 0) {
                    kick_command(server, user, message);
                } else if (strcmp(message->command, "NAMES") == 0) {
                    names_command(server, user, message);
                } else if (strcmp(message->command, "CAP") == 0) {
                    char* subcommand = message->params[0];
                    if (strcmp(subcommand, "LS") == 0) {
                        char* msg = ":server CAP * LS :\r\n";
                        ssize_t nbytes = send(user->client_fd, msg, strlen(msg), 0);

                    } else if (strcmp(subcommand, "END") == 0) {
                        if (user->received_nickname && user->received_nickname) {
                            char buf[512];
                            snprintf(buf, sizeof(buf),
                                    ":%s 001 %s :Welcome to the Internet Relay Network %s!%s@%s\r\n",
                                    "myserver", user->nickname, user->nickname, user->username, user->hostname);
                            send(user->client_fd, buf, strlen(buf), 0);
                        }
                    }
                }
                free(line);
            }

        }
        close(client_fd);
    }
}

void irc_server_destroy(IrcServer* server)
{
    free(server);
}
