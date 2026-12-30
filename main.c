#include <stdio.h>
#include <stdlib.h>
#include <termios.h>
#include <unistd.h>

typedef struct {
    struct termios original;
} context_t;

static struct termios *original_termios = NULL;

void exit_raw_mode(void)
{
    tcsetattr(STDIN_FILENO, TCSANOW, original_termios);
}

void enter_raw_mode(context_t *ctx)
{
    tcgetattr(STDIN_FILENO, &ctx->original);

    struct termios temp = ctx->original;
    temp.c_iflag &= ~IXON;
    temp.c_iflag &= ~INLCR;
    temp.c_lflag &= ~ICANON;
    temp.c_lflag &= ~ECHO;
    temp.c_lflag &= ~ISIG;
    temp.c_lflag &= ~IEXTEN;
    temp.c_oflag &= ~OPOST;

    if (tcsetattr(STDIN_FILENO, TCSANOW, &temp) == -1)
    {
        fprintf(stderr, "Failed to enter raw mode\r\n");
        exit(EXIT_FAILURE);
    }
}

int main(int argc, char *argv[])
{
    context_t context = {0};
    if (tcgetattr(STDIN_FILENO, &context.original) == -1)
    {
        fprintf(stderr, "Failed to get original termios struct\n");
        exit(EXIT_FAILURE);
    }

    original_termios = &context.original;
    atexit(exit_raw_mode);

    enter_raw_mode(&context);

    while (1)
    {
        printf("Enter a char:\r\n");
        char buf[1];
        read(STDIN_FILENO, buf, 1);
        if (buf[0] == 'q')
        {
            exit(EXIT_SUCCESS);
        }
        printf("You entered: %c\r\n", buf[0]);
    }

    exit(EXIT_SUCCESS);
}
