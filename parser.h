#define MAX_PARAMS 15

typedef struct IrcMessage
{
    char* command;
    // char** params;
    char* params[MAX_PARAMS];
    int params_count;
} IrcMessage;

void irc_message_init(IrcMessage* message);
void irc_message_add_param(IrcMessage *message, const char *param);
void irc_message_free(IrcMessage *message);

IrcMessage* parse(char* raw_message);
