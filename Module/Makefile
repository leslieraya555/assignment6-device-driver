KERNELDIR=/lib/modules/$(shell uname -r)/build

BASENAME=device_driver

obj-m += $(BASENAME).o

all:
	make -C $(KERNELDIR) M=$(PWD) modules

clean:
	make -C $(KERNELDIR) M=$(PWD) clean
