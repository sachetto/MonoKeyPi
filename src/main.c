#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>

#include "keycodes.h"

int sentLetter(int fd, unsigned char value)
{
    unsigned char report[8] = {0}; 
    report[2] = value;

    if (write(fd, report, sizeof(report)) < 0) {
        perror("Write failed");
        close(fd);
        return 1;
    }

    // Small delay to simulate key hold time
    usleep(100000); // 100ms

    // Release key (send all zero report)
    memset(report, 0, sizeof(report));
    if (write(fd, report, sizeof(report)) < 0) {
        perror("Write failed (release)");
    }
}

int main()
{
    int fd;
    const char *device = "/dev/hidg0";

    // Open the HID gadget device
    fd = open(device, O_RDWR);
    if (fd < 0) {
        perror("Failed to open HID device");
        return 1;
    }

    // Small delay to switch to target window
    usleep(5000000); // 5 seconds

    sentLetter(fd, KC_A);
    sentLetter(fd, KC_A);
    sentLetter(fd, KC_A);
    sentLetter(fd, KC_A);
    sentLetter(fd, KC_A);
    sentLetter(fd, KC_A);
    sentLetter(fd, KC_A);
    sentLetter(fd, KC_A);
    sentLetter(fd, KC_ENTER);

    close(fd);
    return 0;
}
