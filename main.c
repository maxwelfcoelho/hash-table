#define STB_DS_IMPLEMENTATION

#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
#include <string.h>
#include <assert.h>
#include "unity.h"
#include "stb_ds.h"
#include "uthash.h"
#include <stdbool.h>

#include "parser.h"
#include "irc_server.h"

int main()
{
    IrcServer* server = irc_server_new(8080);

    if (irc_server_listen(server) < 0) {
    //     // handle error
    }

    irc_server_run(server);

    irc_server_destroy(server);

    return 0;
}
