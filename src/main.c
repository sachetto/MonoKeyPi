#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>

#include "keycodes.h"
#include "digital_io.h"

static button_st button1 = {0};

int sentLetter(int fd, unsigned char value, unsigned char modifier)
{
    unsigned char report[8] = {0}; 
    report[0] = modifier;
    report[2] = value;

    if (write(fd, report, sizeof(report)) < 0) {
        perror("Write failed");
        close(fd);
        return 1;
    }

    // Small delay to simulate key hold time
    usleep(10000); // 10ms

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

    printf("Start!!\n");

    initDigitalInput(&button1, 17, 100); // GPIO17, debounce 100 cycles

    // Open the HID gadget device
    fd = open(device, O_RDWR);
    if (fd < 0) {
        perror("Failed to open HID device");
        return 1;
    }

    while (1)
    {
        readDigitalInput(&button1);
        if (getOneShotButtonPress(&button1))
        {
            sentLetter(fd, KC_A, 0);
            sentLetter(fd, KC_B, 0);
            sentLetter(fd, KC_C, 0x02);
            sentLetter(fd, KC_D, 0);
            sentLetter(fd, KC_E, 0);
            sentLetter(fd, KC_F, 0);
            sentLetter(fd, KC_G, 0);
            sentLetter(fd, KC_H, 0);
            sentLetter(fd, KC_ENTER, 0);
        }
    }

    close(fd);
    return 0;
}
