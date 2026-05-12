// Swallows the IOSSIOSPEED ioctl failure that Mono's SerialPort.Open()
// triggers when opening a PTY on macOS. Every other ioctl passes through.
//
// Build:  make
// Use:    ./launch_ksp.sh

#include <sys/ioctl.h>
#include <termios.h>
#include <fcntl.h>
#include <string.h>
#include <errno.h>
#include <stdarg.h>
#include <stdio.h>

#define IOSSIOSPEED 0x80085402UL

#define DYLD_INTERPOSE(repl, orig) \
    __attribute__((used)) static struct { \
        const void *repl; const void *orig; \
    } _interpose_##orig \
    __attribute__((section("__DATA,__interpose"))) = \
        { (const void *)&repl, (const void *)&orig };

__attribute__((constructor))
static void shim_loaded(void) {
    fprintf(stderr, "[pty_shim] loaded\n");
}

int shim_ioctl(int fd, unsigned long request, ...) {
    va_list ap;
    va_start(ap, request);
    void *arg = va_arg(ap, void *);
    va_end(ap);

    int result = ioctl(fd, request, arg);
    int saved = errno;
    fprintf(stderr, "[pty_shim] ioctl fd=%d req=0x%lx -> %d (errno=%d)\n",
            fd, request, result, result == -1 ? saved : 0);
    if (request == IOSSIOSPEED && result == -1 && saved == ENOTTY) {
        fprintf(stderr, "[pty_shim] -> swallowed IOSSIOSPEED\n");
        return 0;
    }
    errno = saved;
    return result;
}

int shim_tcsetattr(int fd, int action, const struct termios *t) {
    int result = tcsetattr(fd, action, t);
    int saved = errno;
    fprintf(stderr, "[pty_shim] tcsetattr fd=%d action=%d -> %d (errno=%d)\n",
            fd, action, result, result == -1 ? saved : 0);
    if (result == -1 && saved == ENOTTY) {
        fprintf(stderr, "[pty_shim] -> swallowed tcsetattr\n");
        return 0;
    }
    errno = saved;
    return result;
}

int shim_tcgetattr(int fd, struct termios *t) {
    int result = tcgetattr(fd, t);
    int saved = errno;
    fprintf(stderr, "[pty_shim] tcgetattr fd=%d -> %d (errno=%d)\n",
            fd, result, result == -1 ? saved : 0);
    errno = saved;
    return result;
}

int shim_open(const char *path, int flags, ...) {
    mode_t mode = 0;
    if (flags & O_CREAT) {
        va_list ap;
        va_start(ap, flags);
        mode = va_arg(ap, int);
        va_end(ap);
    }
    int fd = open(path, flags, mode);
    if (path && (strstr(path, "/dev/tty") || strstr(path, "/tmp/ksp"))) {
        fprintf(stderr, "[pty_shim] open(%s, 0x%x) -> fd=%d errno=%d\n",
                path, flags, fd, fd == -1 ? errno : 0);
    }
    return fd;
}

DYLD_INTERPOSE(shim_ioctl, ioctl)
DYLD_INTERPOSE(shim_tcsetattr, tcsetattr)
DYLD_INTERPOSE(shim_tcgetattr, tcgetattr)
DYLD_INTERPOSE(shim_open, open)
