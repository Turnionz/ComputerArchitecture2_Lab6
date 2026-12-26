ifneq ($(KERNELRELEASE),)
obj-m := hello1.o hello2.o
ccflags-y += -I$(src)/inc -g
else
KDIR ?= $(HOME)/repos/linux-stable

default:
	$(MAKE) -C $(KDIR) M=$(CURDIR) modules
	cp hello1.ko hello1.ko.unstripped
	cp hello2.ko hello2.ko.unstripped
	$(CROSS_COMPILE)strip -g hello1.ko hello2.ko

clean:
	$(MAKE) -C $(KDIR) M=$(CURDIR) clean
	rm -f *.ko.unstripped

%.s %.i: %.c
	$(MAKE) -C $(KDIR) M=$(CURDIR) $@
endif
