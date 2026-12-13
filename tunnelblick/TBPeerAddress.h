#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
#include <stdbool.h>

// Read as the connecting user, before the helper elevates for OpenVPN.
static bool readPeerAddress(const char *path, char mac[18])
{
    int fd = open(path, O_RDONLY | O_NOFOLLOW_ANY | O_NONBLOCK | O_CLOEXEC);
    if (fd < 0) return false;
    struct stat st;
    char line[20];
    ssize_t n = -1;
    if (fstat(fd, &st) == 0 && S_ISREG(st.st_mode) && st.st_size <= 19) {
        n = read(fd, line, sizeof(line));
    }
    close(fd);
    if (n < 17 || n != st.st_size) return false;
    if (line[n - 1] == '\n') {
        --n;
        if (line[n - 1] == '\r') --n;
    }
    if (n != 17) return false;
    for (int i = 0; i < 17; ++i) {
        char c = line[i];
        if (i % 3 == 2) {
            if (c != ':') return false;
        } else if (c >= 'A' && c <= 'F') {
            c += 'a' - 'A';
        } else if (!(c >= '0' && c <= '9') && !(c >= 'a' && c <= 'f')) {
            return false;
        }
        mac[i] = c;
    }
    mac[17] = '\0';
    return true;
}
