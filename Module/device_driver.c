/**************************************************************
* Class::  CSC-415-3# Spring 2026
* Name:: Leslie Raya
* Student ID:: 921813630
* GitHub-Name:: lraya7
* Project:: Device Driver Assignment 6
* File:: device_driver.c
**************************************************************/

#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/fs.h>
#include <linux/uaccess.h>
#include <linux/string.h>

#define DEVICE_NAME "enc_device"
#define BUF_LEN 256
#define IOCTL_SET_MODE _IOW('a', 'a', int *)

static int majorNumber;
static char device_buffer[BUF_LEN];
static int current_mode = 0;

void shift_encrypt(char *str)
{
    int i = 0;

    while (str[i] != '\0')
    {
        str[i] = str[i] + 3;
        i++;
    }
}

void shift_decrypt(char *str)
{
    int i = 0;

    while (str[i] != '\0')
    {
        str[i] = str[i] - 3;
        i++;
    }
}

static int dev_open(struct inode *inodep, struct file *filep)
{
    printk(KERN_INFO "enc_device opened\n");
    return 0;
}

static int dev_release(struct inode *inodep, struct file *filep)
{
    printk(KERN_INFO "enc_device closed\n");
    return 0;
}

static ssize_t dev_write(struct file *filep,
                         const char *buffer,
                         size_t len,
                         loff_t *offset)
{
    copy_from_user(device_buffer, buffer, len);

    if (current_mode == 0)
    {
        shift_encrypt(device_buffer);
    }
    else
    {
        shift_decrypt(device_buffer);
    }

    printk(KERN_INFO "Data written and processed\n");

    return len;
}

static ssize_t dev_read(struct file *filep,
                        char *buffer,
                        size_t len,
                        loff_t *offset)
{
    copy_to_user(buffer,
                 device_buffer,
                 strlen(device_buffer) + 1);

    printk(KERN_INFO "Data read\n");

    return strlen(device_buffer);
}

static long dev_ioctl(struct file *filep,
                      unsigned int cmd,
                      unsigned long arg)
{
    int mode;

    copy_from_user(&mode, (int *)arg, sizeof(mode));

    if (cmd == IOCTL_SET_MODE)
    {
        current_mode = mode;
        printk(KERN_INFO "Mode changed: %d\n", current_mode);
    }

    return 0;
}

static struct file_operations fops =
{
    .open = dev_open,
    .read = dev_read,
    .write = dev_write,
    .release = dev_release,
    .unlocked_ioctl = dev_ioctl,
};

static int __init device_init(void)
{
    printk(KERN_INFO "Starting device_init\n");

    majorNumber = register_chrdev(0,
                                  DEVICE_NAME,
                                  &fops);

    printk(KERN_INFO "register_chrdev returned: %d\n",
           majorNumber);

    if (majorNumber < 0)
    {
        printk(KERN_ALERT "Failed to register device\n");
        return majorNumber;
    }

    printk(KERN_INFO
           "Driver loaded with major number %d\n",
           majorNumber);

    return 0;
}

static void __exit device_exit(void)
{
    unregister_chrdev(majorNumber, DEVICE_NAME);

    printk(KERN_INFO "Driver unloaded\n");
}

module_init(device_init);
module_exit(device_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Leslie Raya");
MODULE_DESCRIPTION("Simple encryption device driver");
```

