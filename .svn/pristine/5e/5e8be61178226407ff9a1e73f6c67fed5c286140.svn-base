# Name of the module
MODNAME = usb-sranger_mk23

DISTFILES = \
	49-sranger_mk23.rules, INSTALL, sranger_mk2_ioctl.h, usb-sranger_mk23.c \
	dkms.conf, Makefile, README.md, usb-dbg.c

# By default, we try to compile the modules for the currently running
# kernel.  But it's the first approximation, as we will re-read the
# version from the kernel sources.
KVERS ?= $(shell uname -r)

# KBUILD is the path to the Linux kernel build tree.  It is usually the
# same as the kernel source tree, except when the kernel was compiled in
# a separate directory.
KBUILD := $(shell readlink -f /lib/modules/$(KVERS)/build)

ifeq (,$(KBUILD))
$(error Kernel tree not found - please set KBUILD to configured kernel)
endif

# Kernel Makefile doesn't always know the exact kernel version, so we
# get it from the kernel headers instead and pass it to make.
VERSION_H := $(KBUILD)/include/generated/utsrelease.h
ifeq (,$(wildcard $(VERSION_H)))
VERSION_H := $(KBUILD)/include/linux/utsrelease.h
endif
ifeq (,$(wildcard $(VERSION_H)))
VERSION_H := $(KBUILD)/include/linux/version.h
endif
ifeq (,$(wildcard $(VERSION_H)))
VERSION_H := $(KBUILD)/include/generated/uapi/linux/version.h
endif
ifeq (,$(wildcard $(VERSION_H)))
$(error Cannot find kernel version in $(KBUILD), is it configured?)
endif

KVERS := $(shell sed -ne 's/"//g;s/^\#define UTS_RELEASE //p' $(VERSION_H))

ifeq (,$(KVERS))
$(error Cannot find UTS_RELEASE in $(VERSION_H), has 'make modules_prepare' been called?)
endif

ifdef DIST_DESTDIR
DESTDIR = $(DIST_DESTDIR)
else
DESTDIR ?= /
endif

INST_DIR ?= $(shell echo $(DESTDIR)/lib/modules/$(KVERS)/misc | sed 's^//^/^g')

SRC_DIR=$(shell pwd)

KCONFIG := $(KBUILD)/.config
ifeq (,$(wildcard $(KCONFIG)))
$(error No .config found in $(KBUILD), please set KBUILD to configured kernel)
endif
include $(KBUILD)/.config

all: config_check modules

MODULE := $(MODNAME).ko
obj-m := $(MODNAME).o

$(MODNAME)-objs := $(OBJS)

config_check:	
	@if [ ! -f $(KBUILD)/include/linux/version.h ] &&  [ ! -f $(KBUILD)/include/generated/uapi/linux/version.h ]; then \
		echo; echo; \
		echo "Cannot find kernel build files in $(KBUILD)"; \
		echo "Please give the path to kernel build directory with" ; \
		echo "the KBUILD=<path> argument to make";\
		echo; echo; \
		exit 1; \
	fi

modules:
	$(MAKE) KBUILD_VERBOSE=1 CONFIG_MODULE_SIG=1 -C $(KBUILD) M=$(SRC_DIR) modules

clean:
	$(MAKE) -C $(KBUILD) M=$(SRC_DIR) clean		

install: config_check modules
	$(MAKE) -C $(KBUILD) M=$(SRC_DIR) DESTDIR=$(DESTDIR) modules_install	
	echo $(INST_DIR)

ifndef DIST_DESTDIR
	-/sbin/depmod -a $(KVERS) -b $(DESTDIR)
endif

dist:
	@for file in $(DISTFILES); do \
		cp $$file $(distdir)/$$file; \
	done

# manual load/unload and with debug comands
load:
	-sudo /sbin/rmmod usb_sranger_mk23
	sudo /sbin/insmod $(SRC_DIR)/usb-sranger_mk23.ko
	sleep 1
	sudo chmod a+rw /dev/sranger*

unload:
	-sudo /sbin/rmmod usb_sranger_mk23

loaddbg:
	-sudo /sbin/rmmod usb_sranger_mk23
	sudo /sbin/insmod $(SRC_DIR)/usb-sranger_mk23.ko debug=2
	sleep 1
	sudo chmod a+rw /dev/sranger*


.PHONY: all modules clean install config_check dist

