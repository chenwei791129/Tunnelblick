#include "../tunnelblick/TBPeerAddress.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

int main(void)
{
    char path[] = "/private/tmp/tb-peer-XXXXXX", mac[18];
    int fd = mkstemp(path);
    assert(fd >= 0);
    assert(!readPeerAddress(path, mac));
    const char *line = "02:AB:00:12:CD:ef\r\n";
    assert(write(fd, line, 17) == 17);
    assert(readPeerAddress(path, mac) && !strcmp(mac, "02:ab:00:12:cd:ef"));
    assert(write(fd, line + 17, 2) == 2 && readPeerAddress(path, mac));
    assert(write(fd, "x", 1) == 1 && !readPeerAddress(path, mac));
    assert(ftruncate(fd, 17) == 0 && pwrite(fd, "-", 1, 2) == 1);
    assert(!readPeerAddress(path, mac));
    close(fd);
    assert(unlink(path) == 0 && !readPeerAddress(path, mac));
    assert(symlink("/dev/null", path) == 0 && !readPeerAddress(path, mac));
    assert(unlink(path) == 0);
}
