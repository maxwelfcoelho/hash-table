#ifndef IRC_SERVER_H
#define IRC_SERVER_H

#include <netinet/in.h>
#include <sys/socket.h>

#include "sds.h"
#include "uthash.h"

// #include "user.h"
#include "channel.h"

// struct User;

typedef struct IrcServer
{
    int socket;
    int port;
    bool running;

    struct sockaddr_in address;
    socklen_t addrlen;

    User* users;
    User* nick_to_users;
    Channel* channels;
} IrcServer;

IrcServer* irc_server_new(int port);
void irc_server_add_channel(IrcServer* server, Channel* channel);
int irc_server_listen(IrcServer* server);
void irc_server_run(IrcServer* server);
void irc_server_destroy(IrcServer* server);

#endif
