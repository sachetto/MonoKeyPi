#include <wiringPi.h> // Include WiringPi library!
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>

#include "keycodes.h"

typedef struct 
{
    int pin;
    int state;
    int last_state;
}button_st;

static button_st button1 = {17, LOW, LOW};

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

    // Initialize WiringPi and set up the button pin
    wiringPiSetupGpio();
    pinMode(button1.pin, INPUT);
    pullUpDnControl(button1.pin, PUD_DOWN);

    while (1)
    {
        button1.state = digitalRead(button1.pin);

        if (HIGH == button1.state && LOW == button1.last_state)
        {
            printf("PINO EM ALTO!\n");
            button1.last_state = button1.state;

            sentLetter(fd, KC_A);
            sentLetter(fd, KC_A);
            sentLetter(fd, KC_ENTER);
        }
        else if (LOW == button1.state && HIGH == button1.last_state)
        {
            printf("PINO EM BAIXO!\n");
            button1.last_state = button1.state;
        }
    }


    close(fd);
    return 0;
}
