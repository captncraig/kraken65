// Test whether a plain POSIX open + termios sequence works on a PTY.
// If this succeeds, Mono is doing something extra (and the shim path has
// legs). If it fails with ENOTTY, the device class itself can't be used.
//
// Build:  clang -O2 -o ptytest ptytest.c
// Use:    ./ptytest /dev/ttys004

#include <fcntl.h>
#include <termios.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <stdio.h>
#include <sys/ioctl.h>

#define IOSSIOSPEED 0x80085402UL

static void step(const char *name, int rc) {
    if (rc == -1) {
        printf("  %-14s FAIL  errno=%d (%s)\n", name, errno, strerror(errno));
    } else {
        printf("  %-14s ok    (rc=%d)\n", name, rc);
    }
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "usage: %s /dev/ttysNNN\n", argv[0]);
        return 2;
    }
    const char *path = argv[1];
    printf("opening %s\n", path);

    int fd = open(path, O_RDWR | O_NOCTTY | O_NONBLOCK);
    step("open", fd);
    if (fd == -1) return 1;

    struct termios tio;
    step("tcgetattr", tcgetattr(fd, &tio));

    cfmakeraw(&tio);
    cfsetspeed(&tio, B115200);
    step("tcsetattr", tcsetattr(fd, TCSANOW, &tio));

    unsigned long speed = 115200;
    step("IOSSIOSPEED", ioctl(fd, IOSSIOSPEED, &speed));

    int bits = 0;
    step("TIOCMGET", ioctl(fd, TIOCMGET, &bits));

    close(fd);
    return 0;
}
