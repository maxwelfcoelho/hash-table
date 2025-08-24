#include <stdlib.h>

#include "parser.h"

#include "unity.h"
#include "stb_ds.h"

void setUp(void) {}

void tearDown(void) {}

void test_parser(void)
{
    char* raw_message = "NICK maxwel\r\n";
    IrcMessage* message = parse(raw_message);

    TEST_ASSERT_EQUAL_STRING("NICK", message->command);
    TEST_ASSERT_EQUAL_UINT(1, arrlen(message->params));
    TEST_ASSERT_EQUAL_STRING("maxwel", message->params[0]);

    irc_message_free(message);
}
