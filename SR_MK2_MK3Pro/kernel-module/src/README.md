# HOWTO: Installation of the Signal Ranger MK2 and MK3Pro kernel module

## Manual installation of the kernel sources

 + Make sure that you have the proper kernel headers installed:
 >sudo apt update
 >sudo apt install linux-headers-$(uname -r)

You can check your kernel version via
> uname -a

After the successful installation you should find the kernel sources in the folder /usr/src/linux-headers-$(uname -r).  You make run here as superusder

> sudo make mrproper && sudo make oldconfig && sudo make prepare

On Ubuntu 20.04 LTS some error messages appeared which can be ignored.

### Compiling of the kernel module

If not done yet, download the source code from the subversion repository:

> cd ~
> svn checkout https://svn.code.sf.net/p/sranger/svn/trunk/SRanger sranger-svn

This will need subversion (and build-essentials) to be installed. The source code is not found in ~/sranger-svn

To compile it run in a terminal

> cd sranger-svn
> ./autogen.sh
> make
> cd SR_MK2_MK3PRO/kernel-module/src
> make
> make install
> make load

You can ignore the error message in the output
 
> test -e include/generated/autoconf.h -a -e include/config/auto.conf || (		
> echo >&2;							
> echo >&2 "  ERROR: Kernel configuration is invalid.";		
> echo >&2 "         include/generated/autoconf.h or include/config/auto.conf are missing.";
> echo >&2 "         Run 'make oldconfig && make prepare' on kernel src to fix it.";	
> echo >&2 ;

## Using dkms

dkms (dynamic kernel module support) is also used by the binary package hosted on sourceforge.net

### Installation

Make sure that your have the dkms properly installed:

> sudo apt update
> sudo apt dkms build-essentials

### Compiling 

To check if the kernel modules are already installed run

> dkms status

A kernel module (here sranger-modules-mk23 in version 0.0.39-0ubuntu2) can be removed via

> sudo dkms remove sranger-modules-mk23/0.0.39-0ubuntu2 --all

Sources of kernel modules can be installed via

> sudo dkms install sranger-modules-mk23/0.0.39-0ubuntu2

This will look in the folder /usr/src/sranger-modules-mk23-0.0.39-0ubuntu2. Please copy to this folder the source of the kernel module. To to so you make have to checkout the source code as described above via subversion and then run:

> cp ~/sranger-svn/SR-MK2-MK3Pro/kernel-modules/src/* /usr/src/sranger-modules-mk23-0.0.39-0ubuntu2

After installing a new kernel you may have to run

> sudo dkms autoinstall

## Binary package hosted on sourceforge.net

This is the recommended way to install the kernel modules on Ubuntu distributions. Run

> add-apt-repository ppa:totto/gxsm
> apt update
> sudo apt install sranager-modules-mk23-dkms

After updating to a new kernel, you may have to run

> sudo dpkg-reconfigure sranger-modules-mk23-dkms

alterantively you can call

> sudo dkms autoinstall 

## Usage with secureboot enabled

Please have a look at https://github.com/dell/dkms for details.

To enable custom kernel modules install mokutil and shim-signed via

> sudo apt install mokutil shim-signed

You can check if secureboot is enabled via

> sudo mokutil --sb-state

Create a key and enroll it via

> sudo update-secureboot-policy --new-key

> sudo mokutil --import /var/lib/shim-signed/mok/MOK.der

It will ask you for a one time password. Next time you boot your system, it will come up with your uefi setting. Here you can enroll the MOK key with the one time password.   

## Version history

2022.04.16 stm (based on former README and INSTALL)
2024.12.24 stm added comment on secureboot

