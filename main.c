#include <stdio.h>
#include <stdlib.h>
#include <termios.h>
#include <unistd.h>

static struct termios original_termios;

void exit_raw_mode(void)
{
    tcsetattr(STDIN_FILENO, TCSANOW, &original_termios);
}

int enter_raw_mode(void)
{
    if (tcgetattr(STDIN_FILENO, &original_termios) == -1)
    {
        fprintf(stderr, "Failed to get original termios struct\n");
        return -1;
    }

    struct termios temp = original_termios;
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
        return -1;
    }

    return 0;
}

int main(int argc, char *argv[])
{
    (void)argc;
    (void)argv;

    if (enter_raw_mode() == -1)
    {
        fprintf(stderr, "Failed to get original terminal attributes\n");
        return 1;
    }

    atexit(exit_raw_mode);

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
