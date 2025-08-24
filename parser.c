#include "parser.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "stb_ds.h"

void irc_message_init(IrcMessage* message)
{
    message->command = NULL;
    message->params_count = 0;
    // message->params = NULL;
}

void irc_message_add_param(IrcMessage *message, const char *param)
{
    // arrput(message->params, strdup(param));
}

void irc_message_free(IrcMessage *message) {
    free(message->command);
    for (int i = 0; i < arrlen(message->params); i++) {
        free(message->params[i]);
    }
    // arrfree(message->params);
}

void strip_crlf(char *s) {
    size_t len = strlen(s);
    while (len > 0 && (s[len-1] == '\r' || s[len-1] == '\n')) {
        s[len-1] = '\0';
        len--;
    }
}

IrcMessage* parse(char* raw_message)
{
    IrcMessage* message = malloc(sizeof(IrcMessage));
    if (message == NULL) return NULL;

    irc_message_init(message);

    char* ptr = strdup(raw_message);
    // printf("%s\n", ptr);

    message->command = ptr;
    while (*ptr && *ptr != ' ') ptr++;

    if (*ptr) {
        *ptr = '\0';
        ptr++;
    }

    while (*ptr && *ptr != '\r' && *ptr != '\n') {
        if (*ptr == ':') {
            ptr++;
            message->params[message->params_count++] = ptr;
            strip_crlf(ptr);
            break;
        } else {
            message->params[message->params_count++] = ptr;
            while (*ptr && *ptr != ' ') ptr++;
            if (*ptr) {
                *ptr++ = '\0';
            }
            while (*ptr == ' ') ptr++;
        }
    }

    return message;
}
