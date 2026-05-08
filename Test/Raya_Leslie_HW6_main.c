#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <sys/ioctl.h>

#define DEVICE_NAME "/dev/enc_device"
#define IOCTL_SET_MODE _IOW('a', 'a', int *)

int main()
{
    int fd;
    int mode;
    char message[256] = "hello";
    char result[256];

    printf("Starting device driver test program...\n");

    fd = open(DEVICE_NAME, O_RDWR);

    if (fd < 0)
    {
        printf("Error: could not open the device file.\n");
        printf("Make sure the driver is loaded first.\n");
        return 1;
    }

    printf("Device opened successfully.\n");

    mode = 0;
    ioctl(fd, IOCTL_SET_MODE, &mode);

    printf("Original message: %s\n", message);

    write(fd, message, strlen(message));

    memset(result, 0, sizeof(result));
    read(fd, result, sizeof(result));

    printf("Encrypted message: %s\n", result);

    mode = 1;
    ioctl(fd, IOCTL_SET_MODE, &mode);

    write(fd, result, strlen(result));

    memset(message, 0, sizeof(message));
    read(fd, message, sizeof(message));

    printf("Decrypted message: %s\n", message);

    close(fd);

    printf("Device closed. Test complete.\n");

    return 0;
}
