#ifndef USER_H
#define USER_H

#include "sds.h"
#include "uthash.h"
#include "stdbool.h"

typedef struct User
{
    int client_fd;
    char* nickname;
    char* username;
    char* hostname;
    char* servername;
    char* realname;
    bool received_nickname;
    bool received_user;
    bool registered;
    sds buffer;

    UT_hash_handle hh_nick;
    UT_hash_handle hh_fd;
    UT_hash_handle hh_channel;
} User;

void add_user(User** users, int client_fd);
User* find_user(User* users, int client_fd);
char* user_extract_line(User* user);
void free_user(User* user);

#endif
