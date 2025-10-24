/* -*- Mode: C++; indent-tabs-mode: nil; c-basic-offset: 8 c-style: "K&R" -*- */

/*
 * USB SignalRanger MK2/MK3 driver
 *
 * Copyright (c) 2002-2016 Percy Zahl (zahl@users.sourceforge.net)
 *
 *	This program is free software; you can redistribute it and/or
 *	modify it under the terms of the GNU General Public License as
 *	published by the Free Software Foundation; either version 2 of
 *	the License, or (at your option) any later version.
 *
 *      This program is distributed in the hope that it will be useful, but
 *      WITHOUT ANY WARRANTY; without even the implied warranty of
 *      MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *      General Public License for more details.
 *
 *      You should have received a copy of the GNU General Public License
 *      along with this program; if not, write to the Free Software
 *      Foundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA.
 *
 * This driver supports the USB SignalRanger SP2 DSP card:
 * see http://www.softdb.com/product_dsp.shtml for details and Hardware Documentation.
 *
 ****$ make -C /usr/src/linux-headers-2.6.22-14-generic SUBDIRS=$PWD modules
 *
 * 2018_05_30  updating for kernel > 4.14; include of uaccess.h
 * 2009_08_13  update for linux > 2.6.30 (info macro)
 * 2008_xxxxx  mk version
 * 2006_06_21  0.50 version update, due to kernel >=2.6.15 compatibility updates
 * 
 * This driver is based on the usb-skeleton driver 0.7 *
 * TODO:
 *	- fix urb->status race condition in write sequence
 *
 * History:
 *
 * usb-sranger
 * 2004_08_08   0.4 - updating for kernel 2.6.x using USB Skeleton driver - 1.1 
 *                    devfs removal, updating to 2.6.x registering scheme
 * 2003_09_09   0.2* - added SR-STD support
 * 2002_12_23   0.2 - first working version: HPI and Kernel read/write are working OK
 * 2002_12_19   0.1 - first version, based on previous trial version sranger.c
 * baed on usb-skeleton 0.7 ----------------------------------------------------
 * 2002_02_12 - 0.7 - zero out dev in probe function for devices that do
 *			not have both a bulk in and bulk out endpoint.
 *			Thanks to Holger Waechtler for the fix.
 * 2001_11_05 - 0.6 - fix minor locking problem in sranger_disconnect.
 *			Thanks to Pete Zaitcev for the fix.
 * 2001_09_04 - 0.5 - fix devfs bug in sranger_disconnect. Thanks to wim delvaux
 * 2001_08_21 - 0.4 - more small bug fixes.
 * 2001_05_29 - 0.3 - more bug fixes based on review from linux-usb-devel
 * 2001_05_24 - 0.2 - bug fixes based on review from linux-usb-devel people
 * 2001_05_01 - 0.1 - first version
 * 
 */

#include <linux/version.h>
#include <linux/kernel.h>
#include <linux/errno.h>
#include <linux/init.h>
#include <linux/slab.h>
#include <linux/module.h>
#include <linux/kref.h>
#include <linux/uaccess.h>
#include <linux/usb.h>

#include <linux/sched.h>
#include <linux/signal.h>
#include <linux/poll.h>
#include <linux/init.h>
#include <linux/slab.h>
#include <linux/fcntl.h>
#include <linux/module.h>
#include <linux/spinlock.h>
#include <linux/list.h>
#include <linux/usb.h>

#include "sranger_mk23_ioctl.h"

#ifdef  CONFIG_USB_DEBUG
	static int debug = 1;
#else
	static int debug;
#endif

/* Use our own dbg macro */
#undef dbg
//#define dbg(format, arg...) do { if (debug) printk(KERN_DEBUG __FILE__ ": " format "\n" , ## arg); } while (0)

#define dbg(format, arg...)  do { if (debug) info( format "\n" , ## arg); } while (0)


/* Version Information */
#define DRIVER_VERSION  "v0.39 20181030"
#define DRIVER_AUTHOR   "Percy Zahl, zahl@users.sourceforge.net"
#define DRIVER_DESC     "USB SignalRanger MK2/MK2-NG/MK3-Pro Driver"

/* Module paramaters */
module_param(debug, int, 0);
MODULE_PARM_DESC(debug, "Debug enabled (1,2,..) or not (0)");

/* fix for missing info marco in newer kernels?! */
#ifdef info
# else
# define info(fmt, arg...) printk(KERN_INFO "SR-MK2/3: " fmt , ## arg)
#endif

/* Define these values to match your device */
#define USB_SRANGER_MK2_VENDOR_ID_PPC   0x1216 /* B.Paillard bigendian??? */
#define USB_SRANGER_MK2_VENDOR_ID	0x1612 /* B.Paillard MK2 */
#define USB_SRANGER_MK2_PRODUCT_ID	0x0100 /* SignalRanger MK2 */
#define USB_SRANGER_MK2_NG_PRODUCT_ID	0x0101 /* SignalRanger MK2-NG */
#define USB_SRANGER_MK3_PRODUCT_ID	0x0103 /* SignalRanger MK3 */

/* table of devices that work with this driver */
static struct usb_device_id sranger_mk2_table [] = {
	{ USB_DEVICE(USB_SRANGER_MK2_VENDOR_ID, USB_SRANGER_MK3_PRODUCT_ID) },
	{ USB_DEVICE(USB_SRANGER_MK2_VENDOR_ID, USB_SRANGER_MK2_NG_PRODUCT_ID) },
	{ USB_DEVICE(USB_SRANGER_MK2_VENDOR_ID, USB_SRANGER_MK2_PRODUCT_ID) },
	{ }					/* Terminating entry */
};

MODULE_DEVICE_TABLE (usb, sranger_mk2_table);

/* Get a minor range for your devices from the usb maintainer */
#define USB_SRANGER_MK2_MINOR_BASE	200	

/* we can have up to this number of device plugged in at once */
#define MAX_DEVICES		16

/* Sranger_Mk2 specific */

#define IBUF_SIZE 0x8000
#define OBUF_SIZE 0x8000
#define MAX_CT 128 /* max num of control transfers a 01000 lenght */

/* read/write sranger_mk2 timeouts */
#define RD_TIMEOUT (6*HZ)	/* Read: Default number of X seconds to wait */
#define WR_TIMEOUT (6*HZ)	/* Write: Default number of X seconds to wait */

#define EXCLUSIVE_TIMEOUT (10*HZ)

/* SR Control bmRequest codes */
#define SRANGER_MK2_USB_REQUEST_DSP_RESET       0x10
#define SRANGER_MK2_USB_REQUEST_INT_DSP_HPI     0x11
#define SRANGER_MK2_USB_REQUEST_W_LEDS          0x12
#define SRANGER_MK2_USB_REQUEST_HPI_MOVE        0x13
#define SRANGER_MK2_USB_REQUEST_HPI_CONTROL     0x14
#define SRANGER_MK2_USB_REQUEST_HPI_SPEED       0x15
#define SRANGER_MK2_USB_REQUEST_DSP_STATE       0x20
#define SRANGER_MK2_USB_REQUEST_ERROR_COUNT     0x22
#define SRANGER_MK2_USB_REQUEST_CLR_ERROR_COUNT 0x23
#define SRANGER_MK2_USB_REQUEST_ABORT_KERNEL_OP 0x24
#define SRANGER_MK3_USB_REQUEST_FSM             0x24

/* SR memory access modes -- MK3: non-atomic default */
#define SRANGER_MK2_READ_DATA_SPACE  0x120
#define SRANGER_MK2_WRITE_DATA_SPACE 0x150
#define SRANGER_MK2_READ_PROG_SPACE  0x180
#define SRANGER_MK2_WRITE_PROG_SPACE 0x1B0
#define SRANGER_MK2_READ_IO_SPACE    0x1E0
#define SRANGER_MK2_WRITE_IO_SPACE   0x210

/* SR MK2/3 Addesslayout basics -- word addresses */
#define SRANGER_MK2_ADDRESS_MASK     0x00ffffff
#define SRANGER_MK3_ADDRESS_MASK     0xffffffff
#define SRANGER_MK2_MBOX_START       0x0100
#define SRANGER_MK3_MBOX_START       0x10f04000

/* Power up kernel -- to be resolved from symbols later */
#define SRANGER_MK2_KMOVE_ENTRY      0x051e // MK2 power up kernel default
#define SRANGER_MK3_KMOVE_ENTRY      0x10e084d0

/* The branch address for a K_Read or K_Write  is: 0x10E084D0 */
#define SRANGER_MK2_KMOVE_ATOMIC_ENTRY      0x051e // == power up default
#define SRANGER_MK3_KMOVE_ATOMIC_ENTRY      0x10e084d0
 
/* The branch address for the non-atomic versions of K_Read and K_Write is: 0x10E084D4 */
#define SRANGER_MK2_KMOVE_NON_ATOMIC_ENTRY  0x0800  // NOTE: MUST BE PROVIDED IN DSP USER CODE!!!! gxsm DSP software from V2030
#define SRANGER_MK3_KMOVE_NON_ATOMIC_ENTRY  0x10e084d4


/* MK3 transfer size adjust */
#define ADJUST_BULK_TRANSFER_SIZE_MK3(N) ((N)+3)&(~0x3)

/** TESTING **/
#define SRANGER_MKN_MBOX_START       SRANGER_MK3_MBOX_START


#if LINUX_VERSION_CODE >= KERNEL_VERSION(3, 5, 0)
# define SRANGER_ERROR(format,args...) pr_err(format,##args)
#else
# define SRANGER_ERROR(format,args...) err(format,##args)
#endif

struct sranger_mk2_hpi_move_args {
	__u32 address;
	__u16 length;
	void* buffer;
};

struct sranger_mk2_kmove_mbox_pkg {
	__u32 branch_address;
	__u32 transfer_address;
	__u16 nb_words;
	__u16 error_code;
	__u16 data[256];
};

struct sranger_mk2_kmove_init_pkg {
	__u32 branch_address;
	__u32 transfer_address;
	__u16 nb_words;
	__u16 op_type;
};

struct sranger_mk2_kmove_complete_pkg {
	__u16 err_code;
};

struct sranger_mk3_kmove_complete_pkg {
	__u32 err_code;
};

struct sranger_mk2_control_word_args {
	__u16 control_word;
};

struct sranger_mkN_config {
	__u32 sr_make;     // SR Version, so far: MK2 = 2, MK3 = 3
	__u32 address_mask; // mask to apply for seek adresses
	__u32 mbox_start_address; // mailbox start address
};

/* Structure to hold all of our device specific stuff */
struct usb_sranger_mk2 {
	struct usb_device *	udev;			/* save off the usb device pointer */
	struct usb_interface *	interface;		/* the interface for this device */
	unsigned char		minor;			/* the starting minor number for this device */
	unsigned char		num_ports;		/* the number of ports this device has */
	char			num_interrupt_in;	/* number of interrupt in endpoints we have */
	char			num_bulk_in;		/* number of bulk in endpoints we have */
	char			num_bulk_out;		/* number of bulk out endpoints we have */

	unsigned char *		bulk_in_buffer;		/* the buffer to receive data */
	int			bulk_in_size;		/* the size of the receive buffer */
	__u8			bulk_in_endpointAddr;	/* the address of the bulk in endpoint */

	unsigned char *		bulk_out_buffer;	/* the buffer to send data */
	int			bulk_out_size;		/* the size of the send buffer */
	__u8			bulk_out_endpointAddr;	/* the address of the bulk out endpoint */

	unsigned char *         control_in_buffer;	/* the buffer to receive control data */
	int                     control_in_size; 	/* the size of the receive control buffer */

	unsigned char *         control_out_buffer;	/* the buffer to send control data */
	int                     control_out_size; 	/* the size of the send control buffer */

	struct sranger_mkN_config mkN_config;           /* SR_MK2/3 configuration parameter table */

	struct sranger_mk2_hpi_move_args     hpi_args;      /* contol msg arguments for HPI move */
	struct sranger_mk2_control_word_args control_args;  /* control word */

	struct sranger_mk2_kmove_mbox_pkg     kmove_mbox_pkg;     /* kernel mbox data package */

	struct sranger_mk2_kmove_init_pkg     kmove_init_pkg;     /* kernel bulk pipe move initial package */
	struct sranger_mk2_kmove_complete_pkg kmove_complete_pkg2; /* kernel bulk pipe move completion package */
	struct sranger_mk3_kmove_complete_pkg kmove_complete_pkg3; /* kernel bulk pipe move completion package */

  //	atomic_t		write_busy;		/* true iff write urb is busy */
  //	struct completion	write_finished;		/* wait for the write to finish */

	int			present;		/* if the device is not disconnected */
	struct semaphore	sem;			/* locks this structure */
	struct semaphore	exclusive_access;	/* super lock for exclusive rescource access on file-node level if requested */
        int exclusive_down_dev;                         /* super locking access count */

        int open_count;
        
	struct kref		kref;
};

#define to_sranger_mk2_dev(d) container_of(d, struct usb_sranger_mk2, kref)

// static DEFINE_SEMAPHORE (disconnect_sem);

struct usb_sranger_mk2_file_data {
	struct usb_sranger_mk2 *usb_sr;
	__u32 address;
	__u16 write_entry_point;
	__u16 read_entry_point;
	__u32 k_branch_address;   // k_read entrypoint
        int exclusive_mode;     // request super locking for write access
        int exclusive_down;     // request super locking for write access
};

/* local function prototypes */
static loff_t  sranger_mk2_llseek   (struct file *file, loff_t offset, int orig);
static ssize_t sranger_mk2_read	(struct file *file, char *buffer, size_t count, loff_t *ppos);
static ssize_t sranger_mk2_write	(struct file *file, const char *buffer, size_t count, loff_t *ppos);
#if LINUX_VERSION_CODE >= KERNEL_VERSION(2, 6, 36)
  static long sranger_mk2_ioctl (struct file *file, unsigned int cmd, unsigned long arg);
#else
  static int sranger_mk2_ioctl (struct inode *inode, struct file *file, unsigned int cmd, unsigned long arg);
#endif
static int sranger_mk2_open		(struct inode *inode, struct file *file);
static int sranger_mk2_release	(struct inode *inode, struct file *file);
	
static int sranger_mk2_probe	(struct usb_interface *interface, const struct usb_device_id *id);
static void sranger_mk2_disconnect	(struct usb_interface *interface);

/* Testing only */
static int sranger_mk2_send_hint (struct usb_device *udev);
static int sranger_mk2_write_mbox (struct usb_device *udev, char* mb_data, size_t data_length);
static int sranger_mk2_read_mbox (struct usb_device *udev, char* mb_data, size_t data_length);
static int sranger_mk2_write_mbox (struct usb_device *udev, char* mb_data, size_t data_length);


/*
 * File operations needed when we register this driver.
 * This assumes that this driver NEEDS file operations,
 * of course, which means that the driver is expected
 * to have a node in the /dev directory. If the USB
 * device were for a network interface then the driver
 * would use "struct net_driver" instead, and a serial
 * device would use "struct tty_driver". 
 */
static struct file_operations sranger_mk2_fops = {
	/*
	 * The owner field is part of the module-locking
	 * mechanism. The idea is that the kernel knows
	 * which module to increment the use-counter of
	 * BEFORE it calls the device's open() function.
	 * This also means that the kernel can decrement
	 * the use-counter again before calling release()
	 * or should the open() function fail.
	 */
   
#if LINUX_VERSION_CODE < KERNEL_VERSION(2,6,16)
	.owner =	THIS_MODULE,
#endif
	.read =		sranger_mk2_read,
	.write =	sranger_mk2_write,
#if LINUX_VERSION_CODE >= KERNEL_VERSION(2, 6, 36)
        .unlocked_ioctl =      sranger_mk2_ioctl,
#else
	.ioctl =	sranger_mk2_ioctl,
#endif
	.open =		sranger_mk2_open,
	.release =	sranger_mk2_release,
	.llseek =       sranger_mk2_llseek,
};      


/* 
 * usb class driver info in order to get a minor number from the usb core,
 * and to have the device registered with devfs and the driver core
 */
static struct usb_class_driver sranger_mk2_class = {
	.name =		"usb/sranger_mk2_%d",
	.fops =		&sranger_mk2_fops,
//	.mode =		S_IFCHR | S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP | S_IROTH | S_IWOTH,
	.minor_base =	USB_SRANGER_MK2_MINOR_BASE,
};

/* usb specific object needed to register this driver with the usb subsystem */
static struct usb_driver sranger_mk2_driver = {
#if LINUX_VERSION_CODE < KERNEL_VERSION(2,6,16)
	.owner =	THIS_MODULE,
#endif
        .name =		"sranger_mk2",
	.probe =	sranger_mk2_probe,
	.disconnect =	sranger_mk2_disconnect,
	.id_table =	sranger_mk2_table,
};


#include "usb-dbg.c"

/**
 * swap needed only on big endian (Intel) machines
 */

static inline __u16 swap_u16 (__u16 x){
        return ((x & 0xff) << 8) | ((x >> 8) & 0xff);
}

static inline __u32 swap_u32 (__u32 x){
	return ((x & 0xff) << 24) | (((x >> 8)  & 0xff) << 16) | (((x >> 16) & 0xff) << 8) | ((x >> 24) & 0xff);
}

static inline void my_swap16 (__u8 *buffer){
	__u8 tmp;
	tmp = buffer[1]; buffer[1] = buffer[0]; buffer[0]=tmp;
}

static inline void my_swap32 (__u8 *buffer){
	__u8 tmp;
	tmp = buffer[3]; buffer[3] = buffer[2]; buffer[2]=tmp;
	tmp = buffer[1]; buffer[1] = buffer[0]; buffer[0]=tmp;
}


static inline __u32 size_limit (__u32 x, __u32 limit) {
	if (x > limit) return limit;
	return x;
}

static inline void dumpbuffer(unsigned char *buffer, int bi, int bf){
	int i, j;
	unsigned char tmp[16];
	if (debug>2){
		for(i=bi; i<=bf; i+=16){
			memset (tmp, 0, 16);
			for(j=0; (i+j) <= bf && j<16; ++j) tmp[j] = buffer[i+j];
			info("%06X: %02x %02x %02x %02x  %02x %02x %02x %02x  %02x %02x %02x %02x  %02x %02x %02x %02x", i>>1,
			     tmp[0],tmp[1],tmp[2],tmp[3],tmp[4],tmp[5],tmp[6],tmp[7],
			     tmp[8],tmp[9],tmp[10],tmp[11],tmp[12],tmp[13],tmp[14],tmp[15]);
		}
	}
}



/**
 *	usb_sranger_mk2_debug_data
 */
static inline void usb_sranger_mk2_debug_data (const char *function, int size, const unsigned char *data)
{
	int i;

	if (debug<1)
		return;
	
//	printk (KERN_DEBUG __FILE__": %s - length = %d, data = ", 
	printk ("%s : %s - length = %d, data:", __FILE__, function, size);

	if (debug<2)
		return;

	for (i = 0; i < size; ++i) {
		if (!(i%16)) printk ("\n [%04x]  ", i);
		printk ("%.2x ", data[i]);
	}
	printk ("\n");
}


/**
 *	sranger_mk2_delete
 */
static inline void sranger_mk2_delete (struct kref *kref)
{
	struct usb_sranger_mk2 *dev =  to_sranger_mk2_dev(kref);

	if (!dev){
		dbg ("%s FATAL erro: dev == NULL -- aborting mk2_delete.", __FUNCTION__);
		return;
	}

	dbg ("%s kfree of control_in_buffer.", __FUNCTION__);
	if (dev->control_in_buffer != NULL){
		kfree (dev->control_in_buffer);
		dev->control_in_buffer = NULL;
	}
	dbg ("%s kfree of control_out_buffer.", __FUNCTION__);
	if (dev->control_out_buffer != NULL){
		kfree (dev->control_out_buffer);
		dev->control_out_buffer = NULL;
	}

	dbg ("%s kfree of bulk_in_buffer.", __FUNCTION__);
	if (dev->bulk_in_buffer != NULL){
		kfree (dev->bulk_in_buffer);
		dev->bulk_in_buffer = NULL;
	}
	dbg ("%s kfree of bulk_out_buffer.", __FUNCTION__);
	if (dev->bulk_out_buffer != NULL){
		kfree (dev->bulk_out_buffer);
		dev->bulk_out_buffer = NULL;
	}

	dbg ("%s kfree of allocated buffers, put away dev.", __FUNCTION__);
	usb_put_dev(dev->udev);

	dbg ("%s kfree of dev.", __FUNCTION__);
	kfree (dev);
        
	dbg ("%s done.", __FUNCTION__);
}


/**
 *	sranger_mk2_open
 */
static int sranger_mk2_open (struct inode *inode, struct file *file)
{
	struct usb_sranger_mk2 *dev = NULL;
	struct usb_sranger_mk2_file_data *f_data = NULL;
	struct usb_interface *interface;
	int subminor;
	int retval = 0;
	
	dbg ("%s", __FUNCTION__);

	subminor = iminor(inode);

	interface = usb_find_interface (&sranger_mk2_driver, subminor);
	if (!interface) {
		SRANGER_ERROR("%s - error, can't find device for minor %d",
		     __FUNCTION__, subminor);
		retval = -ENODEV;
		goto exit_no_device;
	}

	dev = usb_get_intfdata(interface);
	if (!dev) {
		retval = -ENODEV;
		goto exit_no_device;
	}

	if (!(f_data = kzalloc (sizeof (struct usb_sranger_mk2_file_data), GFP_KERNEL))) {
		SRANGER_ERROR("open_sranger_mk2: Out of memory.");
		retval = -ENODEV;
		goto exit_no_device;
	}

	memset (f_data, 0, sizeof(struct usb_sranger_mk2_file_data));
        f_data->usb_sr = dev;
        /* default is data space */
        f_data->address = 0;
        f_data->read_entry_point = SRANGER_MK2_READ_DATA_SPACE;
        f_data->write_entry_point = SRANGER_MK2_WRITE_DATA_SPACE;
        f_data->exclusive_mode = 0;
        f_data->exclusive_down = 0;
        dev->open_count++;

	if (dev->udev->descriptor.idProduct == USB_SRANGER_MK3_PRODUCT_ID){ // MK3
		f_data->k_branch_address = SRANGER_MK3_KMOVE_NON_ATOMIC_ENTRY; // non-atomic default
//		f_data->k_branch_address = SRANGER_MK3_KMOVE_ATOMIC_ENTRY;
	} else { // MK2
		f_data->k_branch_address = SRANGER_MK2_KMOVE_ENTRY; // this is the DSP kernel MK2 default, ATOMIC mode only, non ATOMIC possible via user KMOVE func, must be at 0x800
	}

	/* increment our usage count for the device */
	kref_get(&dev->kref);

	/* save our object in the file's private structure */
	file->private_data = f_data;

exit_no_device:
	return retval;
}


/**
 *	sranger_mk2_release
 */
static int sranger_mk2_release (struct inode *inode, struct file *file)
{
	struct usb_sranger_mk2 *dev = NULL;
	int retval = 0;

        struct usb_sranger_mk2_file_data *f_data = (struct usb_sranger_mk2_file_data *)file->private_data;
	dev = f_data->usb_sr;

        while (f_data->exclusive_down > 0){
                --f_data->exclusive_down;
                --dev->exclusive_down_dev;
                up (&dev->exclusive_access);
        }
        
	if (dev == NULL) {
		dbg ("%s - object is NULL", __FUNCTION__);
		return -ENODEV;
	}

	dbg ("%s - minor %d", __FUNCTION__, dev->minor);

	//	/* wait for any bulk writes that might be going on to finish up */
	//	if (atomic_read (&dev->write_busy))
	//		wait_for_completion (&dev->write_finished);

	/* free private file data allocated at open */
	if (file->private_data){
		kfree(file->private_data);
		file->private_data = NULL;
	}

        dev->open_count--;

	/* decrement the count on our device */
	kref_put(&dev->kref, sranger_mk2_delete);

	return retval;
}

/*
 * handle llseek sranger_mk2 device fileio request:
 *  - set read/write address (offset) in words
 *  - set of read/write space (prog/data/io) (orig)
 */
static loff_t sranger_mk2_llseek(struct file *file, loff_t offset, int orig)
{
        struct usb_sranger_mk2_file_data *f_data = (struct usb_sranger_mk2_file_data *)file->private_data;
	struct usb_sranger_mk2 *dev = ((struct usb_sranger_mk2_file_data *)file->private_data)->usb_sr;

	if (f_data == NULL) {
		dbg ("%s - object is NULL", __FUNCTION__);
		return -ENODEV;
	}

	dbg ("%s - minor %d", __FUNCTION__, dev->minor);
        if(dev == NULL)
                return -ENOLINK;

        /* no upper limit check! */
        if(offset < 0)
                return -EINVAL;

	/* lock this object */
	down (&dev->sem);

        f_data->address = (__u32)(offset & (dev->mkN_config.address_mask));

	dbg("llseek_sranger_mk23: PRE-CHECK PASSED, SEEK TO:%06x  Orig/Mode:%d", f_data->address, orig);


	// fallback default setup:
	f_data->read_entry_point  = SRANGER_MK2_READ_DATA_SPACE;
	f_data->write_entry_point = SRANGER_MK2_WRITE_DATA_SPACE;
	if (dev->udev->descriptor.idProduct == USB_SRANGER_MK3_PRODUCT_ID){
		f_data->k_branch_address = SRANGER_MK3_KMOVE_NON_ATOMIC_ENTRY; // MK3: non-atomic default
	} else {
		f_data->k_branch_address = SRANGER_MK2_KMOVE_ENTRY; // MK2 -- default is ATOMIC!! Non atomic may be selected if provided by user code
	}

        switch (orig & (SRANGER_MK23_SEEK_DATA_SPACE + SRANGER_MK23_SEEK_ATOMIC + SRANGER_MK23_SEEK_PROG_SPACE + SRANGER_MK23_SEEK_IO_SPACE)) {
	case SRANGER_MK23_SEEK_DATA_SPACE:  // NON ATOMIC MODE -- MK2: non atomic can be provided by user kernel function -- else this will fail/crash the DSP, must be at 0x800.
		f_data->read_entry_point  = SRANGER_MK2_READ_DATA_SPACE;
		f_data->write_entry_point = SRANGER_MK2_WRITE_DATA_SPACE;
		if (dev->udev->descriptor.idProduct == USB_SRANGER_MK2_PRODUCT_ID || dev->udev->descriptor.idProduct == USB_SRANGER_MK2_NG_PRODUCT_ID){
			f_data->k_branch_address = SRANGER_MK2_KMOVE_NON_ATOMIC_ENTRY;
			dbg("llseek_sranger_mk23: MK2 DATA_SPACE NON-ATOMIC only via MK2 user KMOVE func. ** k_branch at %06x request data at: %06x", f_data->k_branch_address, f_data->address);
		} else if (dev->udev->descriptor.idProduct == USB_SRANGER_MK3_PRODUCT_ID){ 
			f_data->k_branch_address = SRANGER_MK3_KMOVE_NON_ATOMIC_ENTRY;
			dbg("llseek_sranger_mk23: MK3 DATA_SPACE NON-ATOMIC KMOVE ** k_branch at %06x request data at: %06x", f_data->k_branch_address, f_data->address);
		} else {
			dbg("llseek_sranger_mk23: MK??? DATA-NA ** ERROR: unkonw SR mark id");
		}
		break;

	case (SRANGER_MK23_SEEK_DATA_SPACE + SRANGER_MK23_SEEK_ATOMIC):
		f_data->read_entry_point  = SRANGER_MK2_READ_DATA_SPACE;
		f_data->write_entry_point = SRANGER_MK2_WRITE_DATA_SPACE;
		if (dev->udev->descriptor.idProduct == USB_SRANGER_MK2_PRODUCT_ID || dev->udev->descriptor.idProduct == USB_SRANGER_MK2_NG_PRODUCT_ID){
			f_data->k_branch_address = SRANGER_MK2_KMOVE_ATOMIC_ENTRY;
			dbg("llseek_sranger_mk23: MK2 DATA_SPACE ATOMIC ** k_branch at %06x request data at: %06x", f_data->k_branch_address, f_data->address);
		} else if (dev->udev->descriptor.idProduct == USB_SRANGER_MK3_PRODUCT_ID){ 
			f_data->k_branch_address = SRANGER_MK3_KMOVE_ATOMIC_ENTRY;
			dbg("llseek_sranger_mk23: MK3 DATA_SPACE ATOMIC KMOVE k_branch at %06x request data at: %06x", f_data->k_branch_address, f_data->address);
		} else {
			dbg("llseek_sranger_mk23: MK??? DATA-AT ** ERROR: unkonw SR mark id");
		}
		break;
	case SRANGER_MK23_SEEK_PROG_SPACE:
		f_data->read_entry_point  = SRANGER_MK2_READ_PROG_SPACE;
		f_data->write_entry_point = SRANGER_MK2_WRITE_PROG_SPACE;
		dbg("llseek_sranger_mk23: PROG_SPACE, default mode, k_branch at %06x request data at: %06x", f_data->k_branch_address, f_data->address);
		break;
	case SRANGER_MK23_SEEK_IO_SPACE:
		f_data->read_entry_point  = SRANGER_MK2_READ_IO_SPACE;
		f_data->write_entry_point = SRANGER_MK2_WRITE_IO_SPACE;
		dbg("llseek_sranger_mk23: IO_SPACE, default mode, k_branch at %06x request data at: %06x", f_data->k_branch_address, f_data->address);
		break;
	default:
		dbg("llseek_sranger_mk23: NO CHANGE -- ERROR: UNSUPPORTED DATA SPACE/MODE, fallback space in use, k_branch at %06x request data at: %06x", f_data->k_branch_address, f_data->address);
		break; /* no change of address space! */
        }

	/* unlock the device */
	up (&dev->sem);
        return (file->f_pos = offset);
}

static int sranger_mk2_send_hint (struct usb_device *udev){
	return usb_control_msg (udev, usb_sndctrlpipe(udev, 0),
				SRANGER_MK2_USB_REQUEST_INT_DSP_HPI, /* u8 bmRequest: DSPInt */
				USB_DIR_OUT | USB_TYPE_VENDOR | USB_RECIP_DEVICE, /* u8 bmReqestType*/
				0, /* u16 bmValue */
				0, /* u16 bmIndex */
				NULL, /* void *data */
				0,    /* u16 bmLength */
				WR_TIMEOUT  /* int timeout */
		);
}

static int sranger_mk2_write_mbox (struct usb_device *udev, char* mb_data, size_t data_length){
	const __u16 length   = (__u16) data_length;
	return usb_control_msg (udev, usb_sndctrlpipe(udev, 0),
				SRANGER_MK2_USB_REQUEST_HPI_MOVE, /* u8 bmRequest: HPIMove */
				USB_DIR_OUT | USB_TYPE_VENDOR | USB_RECIP_DEVICE, /* u8 bmReqestType*/
				(__u16)SRANGER_MKN_MBOX_START, /* u16 bmValue */
				SRANGER_MKN_MBOX_START+(__u16)(length>>1), /* u16 bmIndex */
				(void*)mb_data, /* void *data */
				length,    /* u16 bmLength */
				WR_TIMEOUT  /* int timeout */
		);
}

static int sranger_mk2_read_mbox (struct usb_device *udev, char* mb_data, size_t data_length){
	const __u16 length   = (__u16) data_length;
	return usb_control_msg (udev, usb_rcvctrlpipe(udev, 0),
				SRANGER_MK2_USB_REQUEST_HPI_MOVE, /* u8 bmRequest: HPIMove */
				USB_DIR_IN | USB_TYPE_VENDOR | USB_RECIP_DEVICE, /* u8 bmReqestType*/
				(__u16)SRANGER_MKN_MBOX_START, /* u16 bmValue */
				SRANGER_MKN_MBOX_START+(__u16)(length>>1), /* u16 bmIndex */
				(void*)mb_data, /* void *data */
				length,    /* u16 bmLength */
				RD_TIMEOUT  /* int timeout */
		);
}

static int sranger_mk2_k_read (struct usb_device *udev, struct sranger_mk2_kmove_mbox_pkg *mbox){
	int retval;
	dbg ("KERN MBOX READ:");
	retval = sranger_mk2_write_mbox (udev, (char*) mbox, 12);
	dbg ("- KERN MBOX WRITE setup package: [%d]", retval);
	retval = sranger_mk2_send_hint (udev);
	dbg ("- send HPI INT: [%d]", retval);
	retval = sranger_mk2_read_mbox (udev, (char*) mbox, sizeof (struct sranger_mk2_kmove_mbox_pkg));
	dbg ("- KERN MBOX READ data: [%d]", retval);
	return retval;
}

static int sranger_mk2_k_write (struct usb_device *udev, struct sranger_mk2_kmove_mbox_pkg *mbox){
	int retval, retval2;
	dbg ("KERN MBOX WRITE:");
	retval = sranger_mk2_write_mbox (udev, (char*) mbox, sizeof (struct sranger_mk2_kmove_mbox_pkg));
	dbg ("- KERN MBOX WRITE setup package and data: [%d]", retval);
	retval2 = sranger_mk2_send_hint (udev);
	dbg ("- send HPI INT: [%d]", retval2);
	return retval;
}

/**
 *	sranger_mk2_read
 *      count in bytes
 *      offset/address from llseek in words
 */
#define SR_BULK_TRANSFER_MAX_WORDS 32768
static ssize_t sranger_mk2_read (struct file *file, char *buffer, size_t count, loff_t *ppos)
{
	struct usb_sranger_mk2 *dev = ((struct usb_sranger_mk2_file_data *)file->private_data)->usb_sr;
        struct usb_sranger_mk2_file_data *f_data = (struct usb_sranger_mk2_file_data *)file->private_data;
	__u32 length = size_limit (count, (SR_BULK_TRANSFER_MAX_WORDS<<1));
	__u32 packet_length = size_limit (length, dev->bulk_in_size);
	int retval = 0;
	int offset = 0;
	int i=MAX_CT; /* limit num control transfers to MAX_CT => 0xMAX_CT000 */
	int ret;
	int actual_length=0;
	int read_count=0;
	int total_actual_length=0;
	
	dbg ("%s - minor 0x%x, count = 0x%04x, address = 0x%06x, read_entry_point = 0x%08x, exclusive mode is %d (down=%d)", __FUNCTION__,
	     dev->minor, (int)count, f_data->address, f_data->read_entry_point,
             f_data->exclusive_mode, f_data->exclusive_down);

	/* lock this object */
	down (&dev->sem);

        if ((f_data->exclusive_mode & SRANGER_MK23_SEEK_EXCLUSIVE_AUTO) && f_data->exclusive_down > 0){
                while (f_data->exclusive_down > 0){
                        --f_data->exclusive_down;
                        --dev->exclusive_down_dev;
                        up (&dev->exclusive_access);
                        dbg ("%s - minor 0x%x, B exclusive mode released for foc=%d, down=%d", __FUNCTION__, dev->minor, dev->open_count, f_data->exclusive_down);
                }
                f_data->exclusive_mode = 0; // done with exclusive AUTO mode, unlocked locked now.
        }
        
	/* verify that the device wasn't unplugged */
	if (!dev->present) {
		up (&dev->sem);
		dbg ("%s -- ENODEV.", __FUNCTION__);
		return -ENODEV;
	}

	if (length < 2) {
		up (&dev->sem);
		SRANGER_ERROR("%s - data packet too small!", __FUNCTION__);
		return 0;
	}

	if (length&1) {  /* must be even! */
		length--;
		SRANGER_ERROR("%s - data packet has odd length, truncating by one!", __FUNCTION__);
	}

	dbg ("%s -- prepare Setup Package", __FUNCTION__);

	/* prepare and send bulk transfer setup package */

	switch (dev->mkN_config.sr_make){
	case 2:
		dev->kmove_init_pkg.branch_address   = cpu_to_be32 (f_data->k_branch_address); // k_read address -- power up kernel only + user kmove if avail.!
		dev->kmove_init_pkg.transfer_address = cpu_to_be32 (f_data->address<<1); // data start address
		dev->kmove_init_pkg.nb_words = cpu_to_be16 ((__u16)(length>>1)); // nb_words for MK2
		dev->kmove_init_pkg.op_type  = cpu_to_be16 (1); // k_read operation
		dev->kmove_complete_pkg2.err_code = 0;
		break;
	case 3:
		dev->kmove_init_pkg.branch_address   = cpu_to_le32 (f_data->k_branch_address); // k_read address -- power up kernel only!
		dev->kmove_init_pkg.transfer_address = cpu_to_le32 (f_data->address); // data start address
		dev->kmove_init_pkg.nb_words = cpu_to_le16 ((__u16)(ADJUST_BULK_TRANSFER_SIZE_MK3 (length))); // dumb, nb_bytes for MK3
		dev->kmove_init_pkg.op_type  = cpu_to_le16 (1); // k_read operation
		dev->kmove_complete_pkg3.err_code = 0;
		break;
	default:
		SRANGER_ERROR("%s - target SR make/version unkown!", __FUNCTION__);
		return 0;
		break;
	}

	dbg ("KERN IN: setup package [ba: 0x%08x, ta: 0x%08x, nbw: 0x%04x, type=read (0x%04x)] :: 0x%04x, pipe=%d, 0x%x",
	     dev->kmove_init_pkg.branch_address,
	     dev->kmove_init_pkg.transfer_address,
	     dev->kmove_init_pkg.nb_words,
	     dev->kmove_init_pkg.op_type,
	     (__u16)sizeof (dev->kmove_init_pkg),
	     dev->bulk_out_endpointAddr,
	     usb_sndbulkpipe (dev->udev, dev->bulk_out_endpointAddr)
		);
	
	memcpy (dev->bulk_out_buffer, &dev->kmove_init_pkg, sizeof (dev->kmove_init_pkg));

	switch (dev->mkN_config.sr_make){
	case 2:
		my_swap32 (&dev->bulk_out_buffer[0]);
		my_swap32 (&dev->bulk_out_buffer[4]);
		my_swap16 (&dev->bulk_out_buffer[8]);
		my_swap16 (&dev->bulk_out_buffer[10]);
		break;
	default: 
		break;
	}

	dumpbuffer(dev->bulk_out_buffer,0,11);

	dbg ("KERN IN: setup package [BA: %02x %02x %02x %02x TA: %02x %02x %02x %02x  NW: %02x %02x  OP: %02x %02x]",
	     dev->bulk_out_buffer[0], dev->bulk_out_buffer[1], dev->bulk_out_buffer[2], dev->bulk_out_buffer[3], 
	     dev->bulk_out_buffer[4], dev->bulk_out_buffer[5], dev->bulk_out_buffer[6], dev->bulk_out_buffer[7], 
	     dev->bulk_out_buffer[8], dev->bulk_out_buffer[9], dev->bulk_out_buffer[10], dev->bulk_out_buffer[11]
		);

	retval = usb_bulk_msg (dev->udev,
			       usb_sndbulkpipe (dev->udev, dev->bulk_out_endpointAddr),
			       dev->bulk_out_buffer, sizeof (dev->kmove_init_pkg),
			       &actual_length, HZ*10);
	if (retval) {
		print_usb_error(retval);
		SRANGER_ERROR("USB SR MK2/3: %s - failed sending bulk pipe setup package, error %d", __FUNCTION__, retval);
		goto out;
	}
	dbg ("KERN IN: setup package send %d bytes OK.", actual_length);

	/* start reading bulk pipe data */

	retval = 0;
	do {
		actual_length = 0;

		if (dev->mkN_config.sr_make == 3)
			packet_length = size_limit (ADJUST_BULK_TRANSFER_SIZE_MK3 (packet_length), dev->bulk_in_size);

		/* do an immediate control read to get data from the device */
		dbg ("KERN BULK IN: Packet #%d, l=%04x, off=%04x  pipe=%d, 0x%x",MAX_CT-i,packet_length,offset, dev->bulk_in_endpointAddr,
		     usb_rcvbulkpipe (dev->udev, dev->bulk_in_endpointAddr));
		/* do an immediate bulk read to get data from the device */
		ret = usb_bulk_msg (dev->udev,
				    usb_rcvbulkpipe (dev->udev, dev->bulk_in_endpointAddr),
				    dev->bulk_in_buffer, packet_length,
				    &actual_length, HZ*10);
		
		read_count = actual_length;
		total_actual_length += actual_length;
		
		dumpbuffer(dev->bulk_in_buffer,0,packet_length-1);

		/* if the read was successful, copy the data to userspace */
		if (ret >= 0 && actual_length > 0) {
			if ((offset + actual_length) > count)
				actual_length = count - offset; // make sure not to copy more then requested
			dbg ("KERN BULK IN MK2: retval=0 (OK) copy to user %04x bytes.", actual_length);
			if (copy_to_user (buffer+offset, dev->bulk_in_buffer, actual_length)){
				dbg ("KERN BULK IN MK2: copy to user failed.");
				retval = -EFAULT; 
				goto out;
			}
		} else {
			retval = ret;
			print_usb_error(retval);
			SRANGER_ERROR("%s - receiving bulk package failed, error %d", __FUNCTION__, retval);
			dbg ("KERN BULK IN: ERROR, actual_length %04x bytes.", actual_length);
			goto out;
		}
		retval = ret;
		offset += read_count;
		if (length > offset)
			packet_length = size_limit (length-offset, dev->bulk_in_size);
		else
			packet_length = 0;

	} while (packet_length > 0 && --i);

	/* receive bluk transfer completion package -- no completion pkg for read and MK3 any longer */
	
	switch (dev->mkN_config.sr_make){
	case 2:
		dbg ("KERN IN: receiving completion package");
		ret = usb_bulk_msg (dev->udev,
				    usb_rcvbulkpipe (dev->udev, dev->bulk_in_endpointAddr),
				    &dev->kmove_complete_pkg2, sizeof (dev->kmove_complete_pkg2),
				    &actual_length, HZ*10);
		if (!ret) {
			dev->kmove_complete_pkg2.err_code = swap_u16 (dev->kmove_complete_pkg2.err_code); 
			dbg ("KERN IN: Complete Package MK2  [act_len=%d] Err Code=%u", actual_length, dev->kmove_complete_pkg2.err_code);
		} else {
			print_usb_error(ret);
			dbg ("KERN IN: %s - receiving bulk completion message failed, error %d", __FUNCTION__, ret);
			retval = ret;
			goto out;
		}
		break;
	}

#if 0  // what is this -- left over???
	/* if the read was successful, copy the data to userspace */
	if (!retval) {
		dbg ("KERN IN: OK - copying data to user");
		if (copy_to_user (buffer, dev->bulk_in_buffer, size_limit (length, retval)));
			retval = -EFAULT;
	}
#endif	

	/* unlock the device */
	up (&dev->sem);

	dbg ("KERN IN: done.");
	return !retval ? total_actual_length : retval;

out:
	dbg ("%s (%d): DSP ABORT KERNEL OP request\n", __FUNCTION__, dev->minor);
	ret = usb_control_msg (dev->udev, usb_sndctrlpipe(dev->udev, 0),
				  SRANGER_MK2_USB_REQUEST_ABORT_KERNEL_OP, /* u8 bmRequest: K_ABORT_OP */
				  USB_DIR_OUT | USB_TYPE_VENDOR | USB_RECIP_DEVICE, /* u8 bmReqestType*/
				  0, /* u16 bmValue */
				  0, /* u16 bmIndex */
				  NULL, /* void *data */
				  0,    /* u16 bmLength */
				  WR_TIMEOUT  /* int timeout */
		);
	
	/* unlock the device */
	up (&dev->sem);
	if (ret < 0) {
		print_usb_error(ret);
		return -EIO;
	}

	dbg ("KERN IN: done with error.");
	return retval;
}

/**
 *	sranger_mk2_write
 */
static ssize_t sranger_mk2_write (struct file *file, const char *buffer, size_t count, loff_t *ppos)
{
	struct usb_sranger_mk2 *dev = ((struct usb_sranger_mk2_file_data *)file->private_data)->usb_sr;
        struct usb_sranger_mk2_file_data *f_data = (struct usb_sranger_mk2_file_data *)file->private_data;
	__u32 length = size_limit (count, (SR_BULK_TRANSFER_MAX_WORDS<<1));
	__u32 packet_length = size_limit (length, dev->bulk_in_size);
	int retval = 0;
	int offset = 0;
	int i=MAX_CT; /* limit num control transfers to MAX_CT => 0xMAX_CT000 */
	int ret;
	int actual_length=0;
	int total_actual_length=0;
	int write_count=0;
	
	dbg ("%s - minor 0x%x, count = 0x%04x, address = 0x%06x, write_entry_point = 0x%08x", __FUNCTION__,
	     dev->minor, (int)count, f_data->address, f_data->write_entry_point);

        if (f_data->exclusive_mode){
                dbg ("%s - minor 0x%x, exclusive mode requested by foc=%d, down=%d (locking/waiting here with timeout)", __FUNCTION__, dev->minor, dev->open_count, f_data->exclusive_down);
                // timeout lock if in exclusive mode access
                if (down_timeout (&dev->exclusive_access, EXCLUSIVE_TIMEOUT)){ // in locked mode now,but no longer than EXCLUSIVE_TIMEOUT
                        dbg ("%s EXCLUSIVE_ACCESS TIMED OUT: AUTO RELEASING.", __FUNCTION__);
                        while (dev->exclusive_down_dev > 0){
                                if (f_data->exclusive_down > 0)
                                        --f_data->exclusive_down;
                                --dev->exclusive_down_dev;
                                up (&dev->exclusive_access); // unlock
                        }
                        dbg ("%s EXCLUSIVE_ACCESS -- RETRY.", __FUNCTION__);
                        if (down_timeout (&dev->exclusive_access, EXCLUSIVE_TIMEOUT)){ // in locked mode now,but no longer than EXCLUSIVE_TIMEOUT
                                dbg ("%s EXCLUSIVE_ACCESS FAILED -- GIVING UP.", __FUNCTION__);
                                up (&dev->exclusive_access); // unlock, last attempt
                        }
                }
                f_data->exclusive_down++;
                dev->exclusive_down_dev++;
                dbg ("%s - minor 0x%x, exclusive mode entered, fd-down=%d dev-down=%d", __FUNCTION__, dev->minor, f_data->exclusive_down, dev->exclusive_down_dev);
        }
        
	/* lock this object */
	down (&dev->sem);

	/* verify that the device wasn't unplugged */
	if (!dev->present) {
		up (&dev->sem);
		dbg ("%s -- ENODEV.", __FUNCTION__);
		return -ENODEV;
	}

	if (length < 2) {
		up (&dev->sem);
		SRANGER_ERROR("%s - data packet too small!", __FUNCTION__);
		return 0;
	}

	if (length&1) {  /* must be even! */
		length--;
		SRANGER_ERROR("%s - data packet has odd length, truncating by one!", __FUNCTION__);
	}

	dbg ("%s -- prepare Setup Package", __FUNCTION__);

	/* prepare and send bulk transfer setup package */

	switch (dev->mkN_config.sr_make){
	case 2:
		dev->kmove_init_pkg.branch_address   = cpu_to_be32 (f_data->k_branch_address); // k_read address -- power up kernel only + user kmove if avail.!
		dev->kmove_init_pkg.transfer_address = cpu_to_be32 (f_data->address<<1); // data start address
		dev->kmove_init_pkg.nb_words = cpu_to_be16 ((__u16)(length>>1)); // nb_words for MK2
		dev->kmove_init_pkg.op_type  = cpu_to_be16 (2); // k_write operation
		dev->kmove_complete_pkg2.err_code = 0;
		break;
	case 3:
		dev->kmove_init_pkg.branch_address   = cpu_to_le32 (f_data->k_branch_address); // k_read address -- power up kernel only!
		dev->kmove_init_pkg.transfer_address = cpu_to_le32 (f_data->address); // data start address
		dev->kmove_init_pkg.nb_words = cpu_to_le16 ((__u16)(length)); // nb_bytes for MK3 -- actual length here OK!
		dev->kmove_init_pkg.op_type  = cpu_to_le16 (2); // k_write operation
		dev->kmove_complete_pkg3.err_code = 0;
		break;
	default:
		SRANGER_ERROR("%s - target SR make/version unkown!", __FUNCTION__);
		return 0;
		break;
	}

	dbg ("KERN OUT: setup package [ba: 0x%08x, ta: 0x%08x, nbw: 0x%04x, type=write (0x%04x)] :: 0x%04x, pipe=%d",
	     dev->kmove_init_pkg.branch_address,
	     dev->kmove_init_pkg.transfer_address,
	     dev->kmove_init_pkg.nb_words,
	     dev->kmove_init_pkg.op_type,
	     (__u16)sizeof (dev->kmove_init_pkg),
	     dev->bulk_out_endpointAddr
		);

	memcpy (dev->bulk_out_buffer, &dev->kmove_init_pkg, sizeof (dev->kmove_init_pkg));

	switch (dev->mkN_config.sr_make){
	case 2:
		my_swap32 (&dev->bulk_out_buffer[0]);
		my_swap32 (&dev->bulk_out_buffer[4]);
		my_swap16 (&dev->bulk_out_buffer[8]);
		my_swap16 (&dev->bulk_out_buffer[10]);
		break;
	default: 
		break;
	}

	dumpbuffer(dev->bulk_out_buffer,0,11);

	dbg ("KERN OUT: setup package [BA: %02x %02x %02x %02x TA: %02x %02x %02x %02x  NW: %02x %02x  OP: %02x %02x]",
	     dev->bulk_out_buffer[0], dev->bulk_out_buffer[1], dev->bulk_out_buffer[2], dev->bulk_out_buffer[3], 
	     dev->bulk_out_buffer[4], dev->bulk_out_buffer[5], dev->bulk_out_buffer[6], dev->bulk_out_buffer[7], 
	     dev->bulk_out_buffer[8], dev->bulk_out_buffer[9], dev->bulk_out_buffer[10], dev->bulk_out_buffer[11]
		);

	retval = usb_bulk_msg (dev->udev,
			       usb_sndbulkpipe (dev->udev, dev->bulk_out_endpointAddr),
			       dev->bulk_out_buffer, sizeof (dev->kmove_init_pkg),
			       &actual_length, HZ*10);
	if (retval) {
		print_usb_error(retval);
		SRANGER_ERROR("USB SR MK2: %s - failed sending bulk pipe setup package, error %d", __FUNCTION__, retval);
		goto out;
	}
	dbg ("KERN OUT: setup package send %d bytes OK.", actual_length);

	/* start reading bulk pipe data */

	retval = 0;
	do {
		if (dev->mkN_config.sr_make == 3){
			packet_length = size_limit (ADJUST_BULK_TRANSFER_SIZE_MK3 (packet_length), dev->bulk_in_size);
		}
		actual_length = packet_length;

		if ((offset + actual_length) > count)
			actual_length = count - offset; // make sure not to copy more then requested	

		if (copy_from_user (dev->bulk_out_buffer, buffer+offset, actual_length)){
			dbg ("KERN BULK OUT: copy from user failed.");
			retval = -EFAULT; 
			goto out;
		}

		dumpbuffer(dev->bulk_out_buffer,0,packet_length-1);

		actual_length = 0;

		/* do an immediate control read to get data from the device */
		dbg ("KERN BULK OUT: Packet #%d, l=%04x, off=%04x  pipe=%d",MAX_CT-i,packet_length,offset, dev->bulk_out_endpointAddr);
		/* do an immediate bulk read to get data from the device */
		ret = usb_bulk_msg (dev->udev,
				    usb_sndbulkpipe (dev->udev, dev->bulk_out_endpointAddr),
				    dev->bulk_out_buffer, packet_length,
				    &actual_length, HZ*10);
		
		write_count = actual_length;
		total_actual_length += actual_length;

		/* if the read was successful, copy the data to userspace */
		if (ret >= 0 && actual_length > 0) {
			dbg ("KERN BULK OUT: retval=%d (OK) wrote: %04x bytes.", ret, actual_length);
		} else {
			retval = ret;
			print_usb_error(retval);
			SRANGER_ERROR("%s - sending bulk package failed, error %d", __FUNCTION__, retval);
			dbg ("KERN BULK OUT: ERROR, actual_length %04x bytes.", actual_length);
			goto out;
		}
		offset += write_count;
		if (length > offset)
			packet_length = size_limit (length-offset, dev->bulk_out_size);
		else
			packet_length = 0;

	} while (packet_length > 0 && --i);

	/* receive bluk transfer completion package */
	
	dbg ("KERN OUT: receiving completion package");
	switch (dev->mkN_config.sr_make){
	case 2:
		ret = usb_bulk_msg (dev->udev,
				    usb_rcvbulkpipe (dev->udev, dev->bulk_in_endpointAddr),
				    &dev->kmove_complete_pkg2, sizeof (dev->kmove_complete_pkg2),
				    &actual_length, HZ*10);
		break;
	case 3:
		ret = usb_bulk_msg (dev->udev,
				    usb_rcvbulkpipe (dev->udev, dev->bulk_in_endpointAddr),
				    &dev->kmove_complete_pkg3, sizeof (dev->kmove_complete_pkg3),
				    &actual_length, HZ*10);
		break;
	}	

	if (!ret) {
		switch (dev->mkN_config.sr_make){
		case 2:
			dev->kmove_complete_pkg2.err_code = swap_u16 (dev->kmove_complete_pkg2.err_code); 
			dbg ("KERN IN: Complete Package MK2  [act_len=%d] Err Code=%u", actual_length, dev->kmove_complete_pkg2.err_code);
			break;
		case 3:
			dev->kmove_complete_pkg3.err_code = dev->kmove_complete_pkg3.err_code; 
			dbg ("KERN IN: Complete Package MK3 [act_len=%d] Err Code=%u", actual_length, dev->kmove_complete_pkg3.err_code);
			break;
		}
	} else {
		print_usb_error(ret);
		dbg ("KERN OUT: %s - receiving bulk completion message failed, error %d", __FUNCTION__, ret);
		retval = ret;
		goto out;
	}

	/* unlock the device */
	up (&dev->sem);

	dbg ("KERN OUT: done.");
	return !retval ? total_actual_length : retval;

out:
	dbg ("%s (%d): DSP ABORT KERNEL OP request\n", __FUNCTION__, dev->minor);
	ret = usb_control_msg (dev->udev, usb_sndctrlpipe(dev->udev, 0),
				  SRANGER_MK2_USB_REQUEST_ABORT_KERNEL_OP, /* u8 bmRequest: K_ABORT_OP */
				  USB_DIR_OUT | USB_TYPE_VENDOR | USB_RECIP_DEVICE, /* u8 bmReqestType*/
				  0, /* u16 bmValue */
				  0, /* u16 bmIndex */
				  NULL, /* void *data */
				  0,    /* u16 bmLength */
				  WR_TIMEOUT  /* int timeout */
		);
	
	/* unlock the device */
	up (&dev->sem);
	if (ret < 0) {
		print_usb_error(ret);
		return -EIO;
	}

	dbg ("KERN OUT: done with error.");
	return retval;
}


/**
 *	sranger_mk2_ioctl
 */

#if LINUX_VERSION_CODE >= KERNEL_VERSION(2, 6, 36)
  static long sranger_mk2_ioctl (struct file *file, unsigned int cmd, unsigned long arg)
#else
  static int sranger_mk2_ioctl (struct inode *inode, struct file *file, unsigned int cmd, unsigned long arg)
#endif
{
	struct usb_sranger_mk2 *dev;
	struct usb_sranger_mk2_file_data *f_data;
	int result = 0;
	int actual_length;
	unsigned int uidata;

	f_data =  (struct usb_sranger_mk2_file_data *)file->private_data;
	dev    = ((struct usb_sranger_mk2_file_data *)file->private_data)->usb_sr;

	/* lock this object */
	down (&dev->sem);

	/* verify that the device wasn't unplugged */
	if (dev->udev == NULL) {
		up (&dev->sem);
		return -ENODEV;
	}

	dbg ("%s - minor %d, cmd 0x%.4x, arg %ld", __FUNCTION__, 
	    dev->minor, cmd, arg);


	/* fill in your device specific stuff here */
	switch (cmd) {

        case SRANGER_MK23_IOCTL_QUERY_EXCLUSIVE_MODE :
                dbg ("%s : QUERY EXCLUSIVE MODE = %d [down=%d]", __FUNCTION__, f_data->exclusive_mode, f_data->exclusive_down);
		up (&dev->sem);
		return (put_user(f_data->exclusive_mode, (unsigned int *) arg));

        case SRANGER_MK23_IOCTL_CLR_EXCLUSIVE_MODE :
                f_data->exclusive_mode = 0;
        
                if (!f_data->exclusive_mode && f_data->exclusive_down > 0){
                        while (f_data->exclusive_down > 0){
                                up (&dev->exclusive_access);
                                --f_data->exclusive_down;
                                --dev->exclusive_down_dev;
                        }
                }
		up (&dev->sem);
                dbg ("%s : CLEAR EXCLUSIVE MODE = %d [fd-down=%d dev-down=%d]", __FUNCTION__, f_data->exclusive_mode, f_data->exclusive_down, dev->exclusive_down_dev);
		return (put_user(f_data->exclusive_mode, (unsigned int *) arg));

        case SRANGER_MK23_IOCTL_SET_EXCLUSIVE_AUTO :
                f_data->exclusive_mode = SRANGER_MK23_SEEK_EXCLUSIVE_AUTO;
        
                if (!f_data->exclusive_mode && f_data->exclusive_down > 0){
                        while (f_data->exclusive_down > 0){
                                up (&dev->exclusive_access);
                                --f_data->exclusive_down;
                                --dev->exclusive_down_dev;
                        }
                }
                dbg ("%s : SET EXCLUSIVE AUTO = %d [fd-down=%d dev-down=%d]", __FUNCTION__, f_data->exclusive_mode, f_data->exclusive_down, dev->exclusive_down_dev);
		up (&dev->sem);
		return (put_user(f_data->exclusive_mode, (unsigned int *) arg));

        case SRANGER_MK23_IOCTL_SET_EXCLUSIVE_UNLIMITED :
                f_data->exclusive_mode = SRANGER_MK23_SEEK_EXCLUSIVE_UNLIMITED;

                if (!f_data->exclusive_mode && f_data->exclusive_down > 0){
                        while (f_data->exclusive_down > 0){
                                up (&dev->exclusive_access);
                                --f_data->exclusive_down;
                                --dev->exclusive_down_dev;
                        }
                }
                dbg ("%s : SET EXCLUSIVE UNLIMITED = %d [fd-down=%d dev-down=%d]", __FUNCTION__, f_data->exclusive_mode, f_data->exclusive_down, dev->exclusive_down_dev);
		up (&dev->sem);
		return (put_user(f_data->exclusive_mode, (unsigned int *) arg));

        case SRANGER_MK2_IOCTL_VENDOR :
		up (&dev->sem);
		return (put_user(USB_SRANGER_MK2_VENDOR_ID, (unsigned int *) arg));

	case SRANGER_MK2_IOCTL_PRODUCT :
		up (&dev->sem);
		return (put_user(dev->udev->descriptor.idProduct, (unsigned int *) arg));

 	case SRANGER_MK2_IOCTL_ASSERT_DSP_RESET:
                dbg ("%s (%d): ASSERT_DSP_RESET", __FUNCTION__, dev->minor);
                result = usb_control_msg (dev->udev, usb_sndctrlpipe(dev->udev, 0),
                                          SRANGER_MK2_USB_REQUEST_DSP_RESET, /* u8 bmRequest: DSPReset assert */
                                          USB_DIR_OUT | USB_TYPE_VENDOR | USB_RECIP_DEVICE, /* u8 bmReqestType*/
                                          1, /* u16 bmValue */
                                          0, /* u16 bmIndex */
                                          NULL, /* void *data */
                                          0,    /* u16 bmLength */
                                          WR_TIMEOUT  /* int timeout */
                        );

		up (&dev->sem);
 		if (result < 0) {
			print_usb_error(result);
 			SRANGER_ERROR("%s: (%d): ASSERT_DSP_RESET, control_msg returned %d", __FUNCTION__, 
			    dev->minor, result);
 			return -EIO;
 		}

 		return result;

 	case SRANGER_MK2_IOCTL_RELEASE_DSP_RESET:
                dbg ("%s (%d): RELEASE_DSP_RESET", __FUNCTION__, dev->minor);
                result = usb_control_msg (dev->udev, usb_sndctrlpipe(dev->udev, 0),
                                          SRANGER_MK2_USB_REQUEST_DSP_RESET, /* u8 bmRequest: DSPReset release */
                                          USB_DIR_OUT | USB_TYPE_VENDOR | USB_RECIP_DEVICE, /* u8 bmReqestType*/
                                          0, /* u16 bmValue */
                                          0, /* u16 bmIndex */
                                          NULL, /* void *data */
                                          0,    /* u16 bmLength */
                                          WR_TIMEOUT  /* int timeout */
                        );

		up (&dev->sem);
 		if (result < 0) {
			print_usb_error(result);
 			SRANGER_ERROR("%s: (%d): RELEASE_DSP_RESET, control_msg returned %d", __FUNCTION__,
			    dev->minor, result);
 			return -EIO;
 		}

 		return result;

 	case SRANGER_MK2_IOCTL_INTERRUPT_DSP_FROM_HPI:
                dbg ("%s (%d): INTERRUPT_DSP_FROM_HPI", __FUNCTION__, dev->minor);
                result = usb_control_msg (dev->udev, usb_sndctrlpipe(dev->udev, 0),
                                          SRANGER_MK2_USB_REQUEST_INT_DSP_HPI, /* u8 bmRequest: DSPInt */
                                          USB_DIR_OUT | USB_TYPE_VENDOR | USB_RECIP_DEVICE, /* u8 bmReqestType*/
                                          0, /* u16 bmValue */
                                          0, /* u16 bmIndex */
                                          NULL, /* void *data */
                                          0,    /* u16 bmLength */
                                          WR_TIMEOUT  /* int timeout */
                        );

		up (&dev->sem);
 		if (result < 0) {
			print_usb_error(result);
 			SRANGER_ERROR("%s: (%d): INTERRUPT_DSP_FROM_HPI, control_msg returned %d", __FUNCTION__, 
			    dev->minor, result);
 			return -EIO;
 		}

 		return result;

 	case SRANGER_MK2_IOCTL_W_LEDS:
                dbg ("%s (%d): W_LEDS %d", __FUNCTION__, dev->minor, (int)(arg&3));
                result = usb_control_msg (dev->udev, usb_sndctrlpipe(dev->udev, 0),
                                          SRANGER_MK2_USB_REQUEST_W_LEDS, /* u8 bmRequest: W_LEDS */
                                          USB_DIR_OUT | USB_TYPE_VENDOR | USB_RECIP_DEVICE, /* u8 bmReqestType*/
                                          (__u16)(arg&3), /* u16 bmValue : 0=off,1=red,2=green,3=orange */
                                          0, /* u16 bmIndex */
                                          NULL, /* void *data */
                                          0,    /* u16 bmLength */
                                          WR_TIMEOUT  /* int timeout */
                        );

		up (&dev->sem);
 		if (result < 0) {
			print_usb_error(result);
 			SRANGER_ERROR("%s: (%d): W_LEDS, control_msg returned %d", __FUNCTION__, 
			    dev->minor, result);
 			return -EIO;
 		}

 		return result;

 	case SRANGER_MK2_IOCTL_HPI_MOVE_OUTREQUEST:
		if (copy_from_user(&dev->hpi_args, (void *)arg, sizeof(dev->hpi_args))){
			up (&dev->sem);
			return -EFAULT;
		}
		dev->hpi_args.length = size_limit (dev->hpi_args.length, dev->control_out_size);

		if (copy_from_user(dev->control_out_buffer, dev->hpi_args.buffer, dev->hpi_args.length)) {
			up (&dev->sem);
			return -EFAULT;
		}

		dbg ("%s (%d): HPI_MOVE_OUTREQUEST, args.address:%x args.length:%x", __FUNCTION__, 
		    dev->minor, dev->hpi_args.address, dev->hpi_args.length);

		usb_sranger_mk2_debug_data (__FUNCTION__, // " - HPI_MOVE_OUT"
					(int) dev->hpi_args.length, 
					dev->control_out_buffer);

		if (dev->hpi_args.length < 2) {
			up (&dev->sem);
			SRANGER_ERROR("%s: data packet too small!", __FUNCTION__);
			return 0;
		}

		if (dev->hpi_args.length&1) {  /* must be even! */
			dev->hpi_args.length--;
			SRANGER_ERROR("%s: data packet has odd length, truncating by one!", __FUNCTION__);
		}

		{ /* we are limited ?? by a max length of 0x1000 for one control transfer */
			__u16 length = size_limit (dev->hpi_args.length, 0x1000);
                        __u32 adr = dev->hpi_args.address;
			int offset = 0;
			int i=MAX_CT;
			int retval;
			result = 0;
			do {
				dbg ("HPI OUT: [%08x] Packet #%d, l=%04x, off=%04x", adr, MAX_CT-i, length, offset);
				retval = usb_control_msg (dev->udev, usb_sndctrlpipe(dev->udev, 0),
							  SRANGER_MK2_USB_REQUEST_HPI_MOVE, /* u8 bmRequest: HPIMove */
							  USB_DIR_OUT | USB_TYPE_VENDOR | USB_RECIP_DEVICE, /* u8 bmReqestType*/
							  adr & 0xffff, /* u16 bmValue addr lower */
							  adr >> 16, /* u16 bmIndex addr upper */
							  dev->control_out_buffer+offset, /* void *data */
							  length,    /* u16 bmLength */
							  WR_TIMEOUT  /* int timeout */
					);
				if (retval < 0) { result=retval; break; }
				result += retval;
				offset += length;
				adr += length;
				length = size_limit (dev->hpi_args.length-offset, 0x1000);
			} while (length > 0 && --i);
		}
		up (&dev->sem);
 		if (result < 0) {
			print_usb_error(result);
 			return -EIO;
 		} else
			dbg ("%s(%d): Bytes send=%04x", __FUNCTION__, dev->minor, result);

 		return result;

 	case SRANGER_MK2_IOCTL_HPI_MOVE_INREQUEST:
		if (copy_from_user(&dev->hpi_args, (void *)arg, sizeof(dev->hpi_args))){
			up (&dev->sem);
			return -EFAULT;
		}
		dev->hpi_args.length = size_limit (dev->hpi_args.length, dev->control_in_size);

		dbg ("%s (%d): HPI_MOVE_INREQUEST, args.address:%x args.length:%x", __FUNCTION__, 
		    dev->minor, dev->hpi_args.address, dev->hpi_args.length);

		if (dev->hpi_args.length < 2) {
			up (&dev->sem);
			SRANGER_ERROR("%s: data packet too small!", __FUNCTION__);
			return 0;
		}

		if (dev->hpi_args.length&1) {  /* must be even! */
			dev->hpi_args.length--;
			SRANGER_ERROR("%s: data packet has odd length, truncating by one!", __FUNCTION__);
		}

		{ /* we are limited ?? by a max length of 0x1000 for one control transfer */
			__u16 length = size_limit (dev->hpi_args.length, 0x1000);
                        __u32 adr = dev->hpi_args.address;
			int offset = 0;
			int i=MAX_CT;
			int retval;
			result = 0;
			do {
				dbg ("HPI IN: [%08x] Packet #%d, l=%04x, off=%04x",adr,MAX_CT-i,length,offset);
				retval = usb_control_msg (dev->udev, usb_rcvctrlpipe(dev->udev, 0),
							  SRANGER_MK2_USB_REQUEST_HPI_MOVE, /* u8 bmRequest: HPIMove */
							  USB_DIR_IN | USB_TYPE_VENDOR | USB_RECIP_DEVICE, /* u8 bmReqestType*/
							  adr&0xffff, /* u16 bmValue addr lower */
							  adr>>16, /* u16 bmIndex addr upper */
							  dev->control_in_buffer+offset, /* void *data */
							  length,   /* u16 bmLength */
							  RD_TIMEOUT  /* int timeout */
					);
				if (retval < 0) { result=retval; break; }
				result += retval;
				offset += length;
				adr += length;
				length = size_limit (dev->hpi_args.length-offset, 0x1000);
			} while (length > 0 && --i);
		}
		up (&dev->sem);
		if (result < 0){
			print_usb_error(result);
			return -EIO;
		} else
			dbg ("%s (%d): Bytes received=%04x", __FUNCTION__, dev->minor, result);

		usb_sranger_mk2_debug_data (__FUNCTION__, // "HPI_MOVE_IN", 
					result, 
					dev->control_in_buffer);

		if (copy_to_user(dev->hpi_args.buffer, dev->control_in_buffer, result))
			return -EFAULT;

 		return result;

 	case SRANGER_MK2_IOCTL_HPI_CONTROL_REQUEST:
		dbg ("%s (%d): HPI_CONTROL_REQUEST: %x", __FUNCTION__, dev->minor, (int)(arg));

                result = usb_control_msg (dev->udev, usb_sndctrlpipe(dev->udev, 0),
                                          SRANGER_MK2_USB_REQUEST_HPI_CONTROL, /* u8 bmRequest: HPI CONTROL */
                                          USB_DIR_OUT | USB_TYPE_VENDOR | USB_RECIP_DEVICE, /* u8 bmReqestType*/
                                          (__u16)(arg), /* u16 bmValue */
                                          0, /* u16 bmIndex */
                                          NULL, /* void *data */
                                          0, /* u16 bmLength */
                                          WR_TIMEOUT  /* int timeout */
                        );

		up (&dev->sem);
 		if (result < 0) {
			print_usb_error(result);
 			return -EIO;
 		} else
			dbg ("%s (%d): Bytes send=%04x, [ControlWord=%04x]", __FUNCTION__, 
			     dev->minor, result, dev->control_args.control_word);

 		return (int)dev->control_args.control_word;

 	case SRANGER_MK2_IOCTL_SPEED_FAST:
                dbg ("%s (%d): USB HPI SPEED FAST\n", __FUNCTION__, dev->minor);
                result = usb_control_msg (dev->udev, usb_sndctrlpipe(dev->udev, 0),
                                          SRANGER_MK2_USB_REQUEST_HPI_SPEED, /* u8 bmRequest: HPI_SPEED */
                                          USB_DIR_OUT | USB_TYPE_VENDOR | USB_RECIP_DEVICE, /* u8 bmReqestType*/
                                          (__u16)(1), /* u16 bmValue */
                                          0, /* u16 bmIndex */
                                          NULL, /* void *data */
                                          0,    /* u16 bmLength */
                                          WR_TIMEOUT  /* int timeout */
                        );

		up (&dev->sem);
 		if (result < 0) {
			print_usb_error(result);
 			return -EIO;
 		}

 		return result;

 	case SRANGER_MK2_IOCTL_SPEED_SLOW:
                dbg ("%s (%d): USB HPI SPEED SLOW\n", __FUNCTION__, dev->minor);
                result = usb_control_msg (dev->udev, usb_sndctrlpipe(dev->udev, 0),
                                          SRANGER_MK2_USB_REQUEST_HPI_SPEED, /* u8 bmRequest: HPI_SPEED */
                                          USB_DIR_OUT | USB_TYPE_VENDOR | USB_RECIP_DEVICE, /* u8 bmReqestType*/
                                          0, /* u16 bmValue */
                                          0, /* u16 bmIndex */
                                          NULL, /* void *data */
                                          0,    /* u16 bmLength */
                                          WR_TIMEOUT  /* int timeout */
                        );

		up (&dev->sem);
 		if (result < 0) {
			print_usb_error(result);
 			return -EIO;
 		}

 		return result;

 	case SRANGER_MK2_IOCTL_DSP_STATE_SET:
		dev->control_in_buffer[0]=arg&3;
		dev->control_in_buffer[1]=0;
                dbg ("%s(%d): DSP STATE set to %d request\n", __FUNCTION__, dev->minor, (int)arg);
                result = usb_control_msg (dev->udev, usb_sndctrlpipe(dev->udev, 0),
                                          SRANGER_MK2_USB_REQUEST_DSP_STATE, /* u8 bmRequest: K_TIMEOUT */
                                          USB_DIR_OUT | USB_TYPE_VENDOR | USB_RECIP_DEVICE, /* u8 bmReqestType*/
                                          0, /* u16 bmValue */
                                          0, /* u16 bmIndex */
                                          dev->control_in_buffer, /* void *data */
                                          2,    /* u16 bmLength */
                                          WR_TIMEOUT  /* int timeout */
                        );

		up (&dev->sem);
 		if (result < 0) {
			print_usb_error(result);
 			return -EIO;
 		}
 		return result;

 	case SRANGER_MK2_IOCTL_DSP_STATE_GET:
		dev->control_in_buffer[0]=0;
		dev->control_in_buffer[1]=0;
                dbg ("%s(%d): DSP STATE request\n", __FUNCTION__, dev->minor);
                result = usb_control_msg (dev->udev, usb_rcvctrlpipe(dev->udev, 0),
                                          SRANGER_MK2_USB_REQUEST_DSP_STATE, /* u8 bmRequest: K_TIMEOUT */
                                          USB_DIR_IN | USB_TYPE_VENDOR | USB_RECIP_DEVICE, /* u8 bmReqestType*/
                                          0, /* u16 bmValue */
                                          0, /* u16 bmIndex */
                                          dev->control_in_buffer, /* void *data */
                                          2,    /* u16 bmLength */
                                          WR_TIMEOUT  /* int timeout */
                        );

		up (&dev->sem);
 		if (result < 0) {
			print_usb_error(result);
 			return -EIO;
 		}
		uidata = (__u16)dev->control_in_buffer[0];
                dbg ("%s(%d): DSP STATE is %x\n", __FUNCTION__, dev->minor, uidata);
		if (put_user(uidata, (unsigned int *) arg))
			return -EFAULT;

 		return result;

 	case SRANGER_MK2_IOCTL_ERROR_COUNT:
		dev->control_in_buffer[0]=0;
		dev->control_in_buffer[1]=0;
                dbg ("%s(%d): DSP ERROR COUNT request\n", __FUNCTION__, dev->minor);
                result = usb_control_msg (dev->udev, usb_sndctrlpipe(dev->udev, 0),
                                          SRANGER_MK2_USB_REQUEST_ERROR_COUNT, /* u8 bmRequest: K_TIMEOUT */
                                          USB_DIR_IN | USB_TYPE_VENDOR | USB_RECIP_DEVICE, /* u8 bmReqestType*/
                                          0, /* u16 bmValue */
                                          0, /* u16 bmIndex */
                                          dev->control_in_buffer, /* void *data */
                                          2,    /* u16 bmLength */
                                          WR_TIMEOUT  /* int timeout */
                        );

		up (&dev->sem);
 		if (result < 0) {
			print_usb_error(result);
 			return -EIO;
 		}

		uidata = swap_u16 (*((unsigned int*)(dev->control_in_buffer)));
 
                dbg ("%s(%d): DSP ERROR Count is %u\n", __FUNCTION__, dev->minor,uidata);
		if (put_user(uidata, (unsigned int *) arg))
			return -EFAULT;

 		return result;

 	case SRANGER_MK2_IOCTL_CLR_ERROR_COUNT:
                dbg ("%s (%d): DSP CLR ERROR COUNT request\n", __FUNCTION__, dev->minor);
                result = usb_control_msg (dev->udev, usb_rcvctrlpipe(dev->udev, 0),
                                          SRANGER_MK2_USB_REQUEST_CLR_ERROR_COUNT, /* u8 bmRequest: CLR_ERROR_COUNT */
                                          USB_DIR_OUT | USB_TYPE_VENDOR | USB_RECIP_DEVICE, /* u8 bmReqestType*/
                                          0, /* u16 bmValue */
                                          0, /* u16 bmIndex */
                                          NULL, /* void *data */
                                          0,    /* u16 bmLength */
                                          WR_TIMEOUT  /* int timeout */
                        );

		up (&dev->sem);
 		if (result < 0) {
			print_usb_error(result);
 			return -EIO;
 		}

 		return result;

 	case SRANGER_MK2_IOCTL_ABORT_KERNEL_OP:
                dbg ("%s (%d): DSP ABORT KERNEL OP request\n", __FUNCTION__, dev->minor);
                result = usb_control_msg (dev->udev, usb_sndctrlpipe(dev->udev, 0),
                                          SRANGER_MK2_USB_REQUEST_ABORT_KERNEL_OP, /* u8 bmRequest: K_ABORT_OP */
                                          USB_DIR_OUT | USB_TYPE_VENDOR | USB_RECIP_DEVICE, /* u8 bmReqestType*/
                                          0, /* u16 bmValue */
                                          0, /* u16 bmIndex */
                                          NULL, /* void *data */
                                          0,    /* u16 bmLength */
                                          WR_TIMEOUT  /* int timeout */
                        );

		up (&dev->sem);
 		if (result < 0) {
			print_usb_error(result);
 			return -EIO;
 		}

 		return result;

	case SRANGER_MK2_IOCTL_MBOX_K_WRITE:
		if (copy_from_user(&dev->kmove_mbox_pkg, (void *)arg, sizeof(dev->kmove_mbox_pkg))){
			up (&dev->sem);
			return -EFAULT;
		} 
		result = sranger_mk2_k_write (dev->udev, &dev->kmove_mbox_pkg);
		up (&dev->sem);
                return result;
	case SRANGER_MK2_IOCTL_MBOX_K_READ:
		if (copy_from_user(&dev->kmove_mbox_pkg, (void *)arg, sizeof(dev->kmove_mbox_pkg))){
			up (&dev->sem);
			return -EFAULT;
		} 
		result = sranger_mk2_k_read (dev->udev, &dev->kmove_mbox_pkg);
		up (&dev->sem);
		if (copy_to_user((void *)arg, (void *)&dev->kmove_mbox_pkg, sizeof(dev->kmove_mbox_pkg)))
			return -EFAULT;
                return result;
	case SRANGER_MK2_IOCTL_KERNEL_EXEC:
		/* prepare and send bulk transfer setup package */
		dev->kmove_init_pkg.branch_address   = cpu_to_be32 (arg); // branch address
		dev->kmove_init_pkg.transfer_address = cpu_to_be32 (0xffeeddcc); // ignored
		dev->kmove_init_pkg.nb_words = cpu_to_be16 (0); // ignored
		dev->kmove_init_pkg.op_type  = cpu_to_be16 (0); // k_exec operation

		dbg ("KERN IN: setup package for k_exec [ba: 0x%08x, ta: 0x%08x, nbw: 0x%04x, type=read (0x%04x)] :: 0x%04x, pipe=%d, 0x%x",
		     dev->kmove_init_pkg.branch_address,
		     dev->kmove_init_pkg.transfer_address,
		     dev->kmove_init_pkg.nb_words,
		     dev->kmove_init_pkg.op_type,
		     (__u16)sizeof (dev->kmove_init_pkg),
		     dev->bulk_out_endpointAddr,
		     usb_sndbulkpipe (dev->udev, dev->bulk_out_endpointAddr)
			);
	
		memcpy (dev->bulk_in_buffer, &dev->kmove_init_pkg, sizeof (dev->kmove_init_pkg));

		my_swap32 (&dev->bulk_in_buffer[0]);
		my_swap32 (&dev->bulk_in_buffer[4]);
		my_swap16 (&dev->bulk_in_buffer[8]);
		my_swap16 (&dev->bulk_in_buffer[10]);

		dumpbuffer(dev->bulk_in_buffer,0,11);

		dbg ("KERN IN: setup package for k_exec [BA: %02x %02x %02x %02x TA: %02x %02x %02x %02x  NW: %02x %02x  OP: %02x %02x]",
		     dev->bulk_in_buffer[0], dev->bulk_in_buffer[1], dev->bulk_in_buffer[2], dev->bulk_in_buffer[3], 
		     dev->bulk_in_buffer[4], dev->bulk_in_buffer[5], dev->bulk_in_buffer[6], dev->bulk_in_buffer[7], 
		     dev->bulk_in_buffer[8], dev->bulk_in_buffer[9], dev->bulk_in_buffer[10], dev->bulk_in_buffer[11]
			);

		result = usb_bulk_msg (dev->udev,
				       usb_sndbulkpipe (dev->udev, dev->bulk_out_endpointAddr),
				       dev->bulk_in_buffer, sizeof (dev->kmove_init_pkg),
				       &actual_length, HZ*10);
		if (result) {
			print_usb_error(result);
			SRANGER_ERROR("USB SR MK2: %s - failed sending bulk pipe setup package, error %d", __FUNCTION__, result);
		} else {
			dbg ("KERN IN: setup package send %d bytes OK. K_EXEC @ 0x%06x submitted.", actual_length, (int)arg);
		}
		up (&dev->sem);
                return result;

        default:
		break;
	}
	
	/* unlock the device */
	up (&dev->sem);
	
	/* return that we did not understand this ioctl call */
	return -ENOTTY;
}


/**
 *	sranger_mk2_probe
 *
 *	Called by the usb core when a new device is connected that it thinks
 *	this driver might be interested in.
 */
static int sranger_mk2_probe(struct usb_interface *interface, const struct usb_device_id *id)
{
	struct usb_device *udev = interface_to_usbdev(interface);
	struct usb_sranger_mk2 *dev = NULL;
	struct usb_host_interface *iface_desc;
	struct usb_endpoint_descriptor *endpoint;
	int i;
	int buffer_size;
	int retval = -ENOMEM;

        info ("%s - probing for B.Paillard Signal Ranger MK2/MK3 DSP board", __FUNCTION__);
	
	/* See if the device offered us matches what we can accept */
	if ((udev->descriptor.idVendor != USB_SRANGER_MK2_VENDOR_ID 
	     && udev->descriptor.idVendor != USB_SRANGER_MK2_VENDOR_ID_PPC) || 
	    (   (udev->descriptor.idProduct != USB_SRANGER_MK2_PRODUCT_ID
		 && udev->descriptor.idProduct != USB_SRANGER_MK2_NG_PRODUCT_ID
		 && udev->descriptor.idProduct != USB_SRANGER_MK3_PRODUCT_ID)
		    )) {
		info ("%s  - sorry, no supported Sranger_Mk2/Mk3 card(s) found, VendorId: 0x%x ProdId: 0x%x",
		      __FUNCTION__, 
		      udev->descriptor.idVendor,
		      udev->descriptor.idProduct);
		return -ENODEV;
	}

	if (udev->descriptor.idVendor == USB_SRANGER_MK2_VENDOR_ID_PPC){
		// fix it -- bullshit.:-( :reg auf:
		int tmp;
		tmp = udev->descriptor.idVendor;
		udev->descriptor.idVendor = ((tmp&0x00ff)<<8) | ((tmp&0xff00)>>8);
		tmp = udev->descriptor.idProduct;
		udev->descriptor.idProduct = ((tmp&0x00ff)<<8) | ((tmp&0xff00)>>8);
		info ("VendorId & ProductId endianess fixed. -- PPC");
	}

        /* NEW */
	/* allocate memory for our device state and initialize it */
	dev = kzalloc(sizeof(*dev), GFP_KERNEL);
	if (!dev)
		return -ENOMEM;

	kref_init(&dev->kref);
	dev->udev = usb_get_dev(interface_to_usbdev(interface));
	dev->interface = interface;

        /* END NEW */

#if 0
	/* allocate memory for our device state and intialize it */
	dev = kzalloc (interface, sizeof(struct usb_sranger_mk2), GFP_KERNEL);
	if (dev == NULL) {
		SRANGER_ERROR("Out of memory");
		goto exit;
	}
#endif
	/* init kref struct for this object */
	kref_init(&dev->kref);

	info("Allocated and initiated usb_sranger_mk2 device structure, size=%d", (int) sizeof (*dev));

	sema_init(&dev->sem, 1);
	sema_init(&dev->exclusive_access, 1);

        //	dev->udev = udev;
        //	dev->interface = interface;
        dev->open_count = 0;
        dev->exclusive_down_dev = 0;
        
	/* Setup control transfer buffers in and out */
	//devm_kzalloc (dev, buffer_size, GFP_KERNEL); //-- automatically managed, no need to free!
	//devm_kfree (xxx); //-- automatically managed, no need!


	buffer_size = IBUF_SIZE;
	dev->control_in_size = buffer_size;
	dev->control_in_buffer = kzalloc (buffer_size, GFP_KERNEL);
	if (!dev->control_in_buffer) {
		info("Couldn't allocate control_in_buffer, size=%04x", buffer_size);
		SRANGER_ERROR("Couldn't allocate control_in_buffer");
		goto error;
	}
	memset (dev->control_in_buffer, 0xab, sizeof (*dev->control_in_buffer));

	buffer_size = OBUF_SIZE;
	dev->control_out_size = buffer_size;
	dev->control_out_buffer = kzalloc (buffer_size, GFP_KERNEL);
	if (!dev->control_out_buffer) {
		info("Couldn't allocate control_out_buffer, size=%04x", buffer_size);
		SRANGER_ERROR("Couldn't allocate control_out_buffer");
		goto error;
	}
	memset (dev->control_out_buffer, 0x9e, sizeof (*dev->control_out_buffer));

	/* set up the endpoint information */
	/* check out the endpoints */
	iface_desc = &interface->altsetting[0];

	/* Sranger_Mk2 has no more than the default endpoint 0 yet, keeping this as a template */
	/* set up the endpoint information */
	/* use only the first bulk-in and bulk-out endpoints */
	iface_desc = interface->cur_altsetting;
	for (i = 0; i < iface_desc->desc.bNumEndpoints; ++i) {
		endpoint = &iface_desc->endpoint[i].desc;
		dbg ("%s - Scanning Endpoint #%d: Addr=%d %s", __FUNCTION__, i, endpoint->bEndpointAddress,
		     (endpoint->bmAttributes & USB_ENDPOINT_XFERTYPE_MASK) == USB_ENDPOINT_XFER_BULK ? "bulk":"*"	);

		if (!dev->bulk_in_endpointAddr &&
		    ((endpoint->bEndpointAddress & USB_ENDPOINT_DIR_MASK)
					== USB_DIR_IN) &&
		    ((endpoint->bmAttributes & USB_ENDPOINT_XFERTYPE_MASK)
					== USB_ENDPOINT_XFER_BULK)) {
			/* we found a bulk in endpoint */
			buffer_size = le16_to_cpu(endpoint->wMaxPacketSize);
			dev->bulk_in_size = buffer_size;
			dev->bulk_in_endpointAddr = endpoint->bEndpointAddress & 0x0f;
			dev->bulk_in_buffer = kzalloc(buffer_size, GFP_KERNEL);
			if (!dev->bulk_in_buffer) {
				info("Couldn't allocate bulk_in_buffer, size=%04x", buffer_size);
				SRANGER_ERROR("Could not allocate bulk_in_buffer");
				goto error;
			}
			memset (dev->bulk_in_buffer, 0x11, sizeof (*dev->bulk_in_buffer));
			dbg ("%s - FOUND Bulk In Endpoint %d, size %d buffer allocated.", __FUNCTION__, dev->bulk_in_endpointAddr, buffer_size);
		}

		if (!dev->bulk_out_endpointAddr &&
		    ((endpoint->bEndpointAddress & USB_ENDPOINT_DIR_MASK)
					== USB_DIR_OUT) &&
		    ((endpoint->bmAttributes & USB_ENDPOINT_XFERTYPE_MASK)
					== USB_ENDPOINT_XFER_BULK)) {
			/* we found a bulk out endpoint */
			buffer_size = le16_to_cpu(endpoint->wMaxPacketSize);
			dev->bulk_out_size = buffer_size;
			dev->bulk_out_endpointAddr = endpoint->bEndpointAddress & 0x0f;
			dev->bulk_out_buffer = kzalloc(buffer_size, GFP_KERNEL);
			if (!dev->bulk_out_buffer) {
				info("Couldn't allocate bulk_out_buffer, size=%04x", buffer_size);
				SRANGER_ERROR("Could not allocate bulk_out_buffer");
				goto error;
			}
			memset (dev->bulk_out_buffer, 0x22, sizeof (*dev->bulk_out_buffer));
			dbg ("%s - FOUND Bulk Out Endpoint %d, size %d buffer allocated.", __FUNCTION__, dev->bulk_out_endpointAddr, buffer_size);
		}
	}

	if (!(dev->bulk_in_endpointAddr && dev->bulk_out_endpointAddr)) {
		SRANGER_ERROR("Could not find both bulk-in and bulk-out endpoints");
		goto error;
	}

	/* allow device read, write and ioctl */
	dev->present = 1;

	/* we can register the device now, as it is ready */
	usb_set_intfdata (interface, dev);
	retval = usb_register_dev (interface, &sranger_mk2_class);
	if (retval) {
		/* something prevented us from registering this driver */
		SRANGER_ERROR("Not able to get a minor for this device.");
		usb_set_intfdata (interface, NULL);
		goto error;
	}

	dev->minor = interface->minor;


	if (udev->descriptor.idProduct == USB_SRANGER_MK2_PRODUCT_ID ||
	    udev->descriptor.idProduct == USB_SRANGER_MK2_NG_PRODUCT_ID){
		/* configure module for MK2 */
		dev->mkN_config.sr_make = 2;
		dev->mkN_config.address_mask = SRANGER_MK2_ADDRESS_MASK;
		dev->mkN_config.mbox_start_address  = SRANGER_MK3_MBOX_START;
	} else 
		if (udev->descriptor.idProduct == USB_SRANGER_MK3_PRODUCT_ID){
			/* configure module for MK3 */
			dev->mkN_config.sr_make = 3;
			dev->mkN_config.address_mask = SRANGER_MK3_ADDRESS_MASK;
			dev->mkN_config.mbox_start_address  = SRANGER_MK3_MBOX_START;
		} else {
			dev->mkN_config.sr_make = 0; // ?? ERROR!
			dev->mkN_config.address_mask = 0xffffffff;
			dev->mkN_config.mbox_start_address  = SRANGER_MK2_MBOX_START;
			info ("%s - USB SignalRanger MK ?? unkonw variant ERROR!!", __FUNCTION__);
		}

	/* let the user know what node this device is now attached to */
	if (udev->descriptor.idProduct == USB_SRANGER_MK2_PRODUCT_ID)
		info ("%s - USB SignalRanger MK2 device now attached to sranger_mk2_%d", __FUNCTION__, dev->minor);

	if (udev->descriptor.idProduct == USB_SRANGER_MK2_NG_PRODUCT_ID)
		info ("%s - USB SignalRanger MK2-NG device now attached to sranger_mk2_%d", __FUNCTION__, dev->minor);

	if (udev->descriptor.idProduct == USB_SRANGER_MK3_PRODUCT_ID)
		info ("%s - USB SignalRanger MK3 device now attached to sranger_mk2_%d", __FUNCTION__, dev->minor);


	info ("%s - USB Devive Information:", __FUNCTION__);
	info ("%s - Vendor :    0x%x", __FUNCTION__, udev->descriptor.idVendor);
	info ("%s - Product:    0x%x", __FUNCTION__, udev->descriptor.idProduct);
	info ("%s - Device Ver: %x.%02x\n", __FUNCTION__, 
	      udev->descriptor.bcdDevice >> 8, udev->descriptor.bcdDevice & 0xff);

	info ("%s - bulk_out_endpoint: %d", __FUNCTION__, dev->bulk_out_endpointAddr);
	info ("%s - bulk_in_endpoint : %d", __FUNCTION__, dev->bulk_in_endpointAddr);

#ifdef CONFIG_USB_DEBUG
	info ("%s - iManufact.: 0x%x", __FUNCTION__, udev->descriptor.iManufacturer);
	info ("%s - iProduct:   0x%x", __FUNCTION__, udev->descriptor.iProduct);
	info ("%s - iSerialNu.: 0x%x", __FUNCTION__, udev->descriptor.iSerialNumber);

	info ("%s - ---- Device Descriptor ----", __FUNCTION__);
        usb_show_device (udev);

        info("probe_sranger_mk2: get configuration, conf=%d", usb_get_configuration (udev));
        info("probe_sranger_mk2: set configuration, conf:=1 result=%d", usb_set_configuration (udev, 1));
        info("probe_sranger_mk2: get configuration, conf=%d", usb_get_configuration (udev));
#endif

	retval = usb_control_msg (dev->udev, usb_sndctrlpipe(dev->udev, 0),
				  SRANGER_MK2_USB_REQUEST_HPI_SPEED, /* u8 bmRequest: HPI_SPEED */
				  USB_DIR_OUT | USB_TYPE_VENDOR | USB_RECIP_DEVICE, /* u8 bmReqestType*/
				  (__u16)(1), /* u16 bmValue */
				  0, /* u16 bmIndex */
				  NULL, /* void *data */
				  0,    /* u16 bmLength */
				  WR_TIMEOUT  /* int timeout */
				  );

	info ("%s - SR2/3 USB Interface Configuration HPI->FAST mode: %s [%d]", __FUNCTION__, retval<0?"ERROR":"OK", retval);
#if 0
	retval = usb_control_msg (dev->udev, usb_sndctrlpipe(dev->udev, 0),
				  SRANGER_MK3_USB_REQUEST_FSM, /* u8 bmRequest: HPI_SPEED */
				  USB_DIR_OUT | USB_TYPE_VENDOR | USB_RECIP_DEVICE, /* u8 bmReqestType*/
				  (__u16)(1), /* u16 bmValue */
				  0, /* u16 bmIndex */
				  NULL, /* void *data */
				  0,    /* u16 bmLength */
				  WR_TIMEOUT  /* int timeout */
				  );

	info ("%s - SR2/3 USB Interface Reset/FSM: %s [%d]", __FUNCTION__, retval<0?"ERROR":"OK", retval);
#endif


	goto exit;
	
error:
	kref_put(&dev->kref, sranger_mk2_delete);
	
	return retval;

exit:
	return 0;
}


/**
 *	sranger_mk2_disconnect
 *
 *	Called by the usb core when the device is removed from the system.
 */
static void sranger_mk2_disconnect(struct usb_interface *interface)
{
	struct usb_sranger_mk2 *dev;
	int minor = interface->minor;

	info("USB SignalRanger MK2/3 #%d disconnect", minor);

	dev = usb_get_intfdata (interface);
	dev->present = 0;
	//usb_set_intfdata (interface, NULL);

	/* give back our minor */
	usb_deregister_dev (interface, &sranger_mk2_class);

	//down (&dev->sem);
	//dev->interface = NULL;
	//up (&dev->sem);

	/* decrement our usage count */
	kref_put(&dev->kref, sranger_mk2_delete);

	info("USB SignalRanger MK2/3 #%d now disconnected", minor);
}



/**
 *	usb_sranger_mk2_init
 */
static int __init usb_sranger_mk2_init(void)
{
	int result;

	info("USB SignalRanger MK2/3 init");
	/* register this driver with the USB subsystem */
	result = usb_register(&sranger_mk2_driver);
	if (result < 0) {
		SRANGER_ERROR("usb_register failed for the "__FILE__" driver. Error number %d",
		    result);
		return -1;
	}

	info(DRIVER_DESC " " DRIVER_VERSION);
	if (debug)
		info ("%s - debug messages are enabled", __FUNCTION__);


	return 0;
}


/**
 *	usb_sranger_mk2_exit
 */
static void __exit usb_sranger_mk2_exit(void)
{
	info("USB SignalRanger MK2/3 exit");
	/* deregister this driver with the USB subsystem */
	usb_deregister(&sranger_mk2_driver);
}


module_init (usb_sranger_mk2_init);
module_exit (usb_sranger_mk2_exit);

MODULE_AUTHOR(DRIVER_AUTHOR);
MODULE_DESCRIPTION(DRIVER_DESC);
MODULE_LICENSE("GPL");

