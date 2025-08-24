#include <stdio.h>
#include <string.h>
#include <netinet/in.h>

#include "irc_replies.h"

void irc_send_error(User* user, int code, const char* target, const char* message)
{
    char buffer[512];
        snprintf(buffer, sizeof(buffer),
                 ":myserver %d %s %s :%s\r\n",
                 code,
                 user->nickname,
                 target ? target : "*",
                 message);
        send(user->client_fd, buffer, strlen(buffer), 0);
}
