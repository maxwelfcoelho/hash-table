#include "user.h"

#define ERR_NEEDMOREPARAMS 461
#define ERR_NOSUCHCHANNEL 403
#define ERR_NOTONCHANNEL 442

void irc_send_error(User* user, int code, const char* target, const char* message);
