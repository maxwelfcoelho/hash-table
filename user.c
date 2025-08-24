#include "user.h"

void add_user(User** users, int client_fd)
{
    User* user = malloc(sizeof(User));
    user->client_fd = client_fd;
    user->nickname = NULL;
    user->username = NULL;
    user->hostname = NULL;
    user->realname = NULL;
    user->received_nickname = false;
    user->received_user = false;
    user->buffer = sdsnew("");

    HASH_ADD(hh_fd, *users, client_fd, sizeof(int), user);
    // HASH_ADD_INT(hh_fd, *users, client_fd, user);
}

User* find_user(User* users, int client_fd)
{
    User *user;
    // HASH_FIND_INT(users, &client_fd, user);
    HASH_FIND(hh_fd, users, &client_fd, sizeof(int), user);
    return user;
}

char* user_extract_line(User* user) {
    size_t len = sdslen(user->buffer);
    if (len < 2) return NULL;

    for (size_t i = 0; i + 1 < len; i++) {
        if (user->buffer[i] == '\r' && user->buffer[i+1] == '\n') {
            size_t line_len = i;
            char *line = malloc(line_len + 1);
            if (!line) return NULL;

            memcpy(line, user->buffer, line_len);
            line[line_len] = '\0';

            sdsrange(user->buffer, (ssize_t)(i + 2), -1);

            return line;
        }
    }
    return NULL;
}

void free_user(User* user)
{
    sdsfree(user->buffer);
    free(user);
}
