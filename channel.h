#ifndef CHANNEL_H
#define CHANNEL_H

#include "uthash.h"

#include "user.h"

struct IrcServer;

typedef struct Channel
{
    char* name;
    char* owner;

    User* users;
    int users_count;

    UT_hash_handle hh;
} Channel;

Channel* channel_new(char* name);
void channel_add_user(Channel* channel, User* user);
void channel_set_owner(Channel* channel, char* nickname);
void channel_broadcast(Channel* channel, const char* message);
Channel* channel_find(struct IrcServer* server, char* name);
bool channel_has_user(Channel* channel, User* user);
void channel_remove_user(Channel* channel, User* user);
void channel_free(Channel* channel);

#endif
