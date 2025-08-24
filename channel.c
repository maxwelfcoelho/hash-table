#include <sys/socket.h>

#include "channel.h"
#include "irc_server.h"

#include <stdio.h>

Channel* channel_new(char* name)
{
    Channel* channel = malloc(sizeof(Channel));
    channel->name = strdup(name);
    channel->users = NULL;
    channel->users_count = 0;

    return channel;
}

void channel_add_user(Channel* channel, User* user)
{
    char* nickname = user->nickname;
    HASH_ADD(hh_channel, channel->users, nickname, strlen(user->nickname), user);

    channel->users_count++;
}

void channel_set_owner(Channel* channel, char* nickname)
{
    channel->owner = strdup(nickname);
}

Channel* channel_find(IrcServer* server, char* name)
{
    Channel* chan;
    HASH_FIND(hh, server->channels, name, strlen(name), chan);
    return chan;
}

bool channel_has_user(Channel* chan, User* user) {
    if (!chan || !user) {
        return false;
    }

    User* found = NULL;
    HASH_FIND(hh_channel, chan->users, user->nickname, strlen(user->nickname), found);

    return found != NULL;
}

void channel_remove_user(Channel* channel, User* user)
{
     HASH_DELETE(hh_channel, channel->users, user);
}

void channel_broadcast(Channel* channel, const char* message)
{
    User* current_user;
    User* tmp;

    HASH_ITER(hh_channel, channel->users, current_user, tmp) {
        send(current_user->client_fd, message, strlen(message), 0);
    }
}

void channel_free(Channel* channel)
{
    free(channel->name);
    free(channel->users);
}
