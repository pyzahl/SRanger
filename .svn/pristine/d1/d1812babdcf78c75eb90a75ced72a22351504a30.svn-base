/*
 * USB SignalRanger driver
 *
 * Copyright (c) 2002 Percy Zahl (zahl@users.sourceforge.net)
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
 * 2006_06_21  0.50 version update, due to kernel >=2.6.15 compatibility updates
 * 
 * This driver is based on the usb-skeleton driver 0.7
 *
 * TODO:
 *	- fix urb->status race condition in write sequence
 *
 * History:
 *
 * usb-sranger
 * 2018_05_30       - updating for kernel > 4.14; include of uaccess.h
 * 2011_09_08	    - updating for kernel > 2.6.37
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
// #include <linux/config.h>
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

#include "sranger_ioctl.h"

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
#define DRIVER_VERSION  "v0.50 20060621"
#define DRIVER_AUTHOR   "Percy Zahl, zahl@users.sourceforge.net"
#define DRIVER_DESC     "USB SignalRanger STD/SP2 Driver"

/* Module paramaters */
module_param(debug, int, 0);
MODULE_PARM_DESC(debug, "Debug enabled (1,2,..) or not (0)");

/* fix for missing info marco in newer kernels?! */
#ifdef info
# else
# define info(fmt, arg...) printk(KERN_INFO "SR: " fmt , ## arg)
#endif

#if LINUX_VERSION_CODE >= KERNEL_VERSION(3, 5, 0)
# define SRANGER_ERROR(format,args...) pr_err(format,##args)
#else
# define SRANGER_ERROR(format,args...) err(format,##args)
#endif

/* Define these values to match your device */
#define USB_SRANGER_VENDOR_ID_PPC       0x590a /* B.Paillard bigendian??? */
#define USB_SRANGER_VENDOR_ID	        0x0a59 /* B.Paillard */
#define USB_SRANGER_XXX_PRODUCT_ID	0x0100 /* SignalRanger STD, no firmware (not handled here!) */
#define USB_SRANGER_STD_PRODUCT_ID	0x0101 /* SignalRanger STD */
#define USB_SRANGER_SP2_PRODUCT_ID	0x0103 /* SignalRanger SP2 */
#define USB_SRANGER_SP2_PRODUCT_ID_PPC	0x0301 /* SignalRanger SP2 */

/* table of devices that work with this driver */
static struct usb_device_id sranger_table [] = {
	{ USB_DEVICE(USB_SRANGER_VENDOR_ID, USB_SRANGER_STD_PRODUCT_ID) },
	{ USB_DEVICE(USB_SRANGER_VENDOR_ID, USB_SRANGER_SP2_PRODUCT_ID) },
	{ }					/* Terminating entry */
};

MODULE_DEVICE_TABLE (usb, sranger_table);

/* Get a minor range for your devices from the usb maintainer */
#define USB_SRANGER_MINOR_BASE	200	

/* we can have up to this number of device plugged in at once */
#define MAX_DEVICES		16

/* SRanger specific */

#define IBUF_SIZE 0x8000
#define OBUF_SIZE 0x8000
#define MAX_CT 8 /* max num of control transfers a 01000 lenght */

/* read/write sranger timeouts */
#define RD_TIMEOUT (6*HZ)	/* Read: Default number of X seconds to wait */
#define WR_TIMEOUT (6*HZ)	/* Write: Default number of X seconds to wait */

/* SR Control bmRequest codes */
#define SRANGER_USB_REQUEST_K_DATA_MOVE    0x15
#define SRANGER_USB_REQUEST_DSP_RESET      0x10
#define SRANGER_USB_REQUEST_INT_DSP_HPI    0x11
#define SRANGER_USB_REQUEST_W_LEDS         0x12
#define SRANGER_USB_REQUEST_HPI_MOVE       0x13
#define SRANGER_USB_REQUEST_HPI_CONTROL    0x14
#define SRANGER_USB_REQUEST_KERNEL_EXEC    0x16
#define SRANGER_USB_REQUEST_KERNEL_TIMEOUT 0x17

/* SR memory access modes */
#define SRANGER_READ_DATA_SPACE  0x120
#define SRANGER_WRITE_DATA_SPACE 0x150
#define SRANGER_READ_PROG_SPACE  0x180
#define SRANGER_WRITE_PROG_SPACE 0x1B0
#define SRANGER_READ_IO_SPACE    0x1E0
#define SRANGER_WRITE_IO_SPACE   0x210

struct sranger_hpi_move_args {
	__u16 index;
	__u16 length;
	void* buffer;
};

struct sranger_control_word_args {
	__u16 control_word;
};

/* Structure to hold all of our device specific stuff */
struct usb_sranger {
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
	struct urb *		write_urb;		/* the urb used to send data */
	__u8			bulk_out_endpointAddr;	/* the address of the bulk out endpoint */

	unsigned char *         control_in_buffer;	/* the buffer to receive control data */
	int                     control_in_size; 	/* the size of the receive control buffer */

	unsigned char *         control_out_buffer;	/* the buffer to send control data */
	int                     control_out_size; 	/* the size of the send control buffer */

	struct sranger_hpi_move_args     hpi_args;      /* contol msg arguments for HPI move */
	struct sranger_control_word_args control_args; /* control word */
	
	atomic_t		write_busy;		/* true iff write urb is busy */
	struct completion	write_finished;		/* wait for the write to finish */

	int			open;			/* if the port is open or not */
	int			present;		/* if the device is not disconnected */
	struct semaphore	sem;			/* locks this structure */
	struct kref		kref;
};

#define to_sranger_dev(d) container_of(d, struct usb_sranger, kref)

/* prevent races between open() and disconnect() */
#if LINUX_VERSION_CODE >= KERNEL_VERSION(2, 6, 37)
  static DEFINE_SEMAPHORE (disconnect_sem,1);
#else
  static DECLARE_MUTEX (disconnect_sem);
#endif

struct usb_sranger_file_data {
	struct usb_sranger *usb_sr;
	__u16 address;
	__u16 write_entry_point;
	__u16 read_entry_point;
	char num;
};

/* local function prototypes */
static loff_t  sranger_llseek   (struct file *file, loff_t offset, int orig);
static ssize_t sranger_read	(struct file *file, char *buffer, size_t count, loff_t *ppos);
static ssize_t sranger_write	(struct file *file, const char *buffer, size_t count, loff_t *ppos);
#if LINUX_VERSION_CODE >= KERNEL_VERSION(2, 6, 36)
  static long sranger_ioctl (struct file *file, unsigned int cmd, unsigned long arg);
#else
  static int sranger_ioctl (struct inode *inode, struct file *file, unsigned int cmd, unsigned long arg);
#endif
static int sranger_open		(struct inode *inode, struct file *file);
static int sranger_release	(struct inode *inode, struct file *file);
	
static int sranger_probe	(struct usb_interface *interface, const struct usb_device_id *id);
static void sranger_disconnect	(struct usb_interface *interface);

#if 0 /* template for later use only */
static void sranger_write_bulk_callback	(struct urb *urb, struct pt_regs *regs);
#endif

/*
 * File operations needed when we register this driver.
 * This assumes that this driver NEEDS file operations,
 * of course, which means that the driver is expected
 * to have a node in the /dev directory. If the USB
 * device were for a network interface then the driver
 * would use "struct net_driver" instead, and a serial
 * device would use "struct tty_driver". 
 */
static struct file_operations sranger_fops = {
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
	.read =		sranger_read,
	.write =	sranger_write,
#if LINUX_VERSION_CODE >= KERNEL_VERSION(2, 6, 36)
        .unlocked_ioctl =      sranger_ioctl,
#else
	.ioctl =	sranger_ioctl,
#endif
	.open =		sranger_open,
	.release =	sranger_release,
	.llseek =       sranger_llseek,
};      


/* 
 * usb class driver info in order to get a minor number from the usb core,
 * and to have the device registered with devfs and the driver core
 */
static struct usb_class_driver sranger_class = {
	.name =		"usb/sranger%d",
	.fops =		&sranger_fops,
//	.mode =		S_IFCHR | S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP | S_IROTH | S_IWOTH,
	.minor_base =	USB_SRANGER_MINOR_BASE,
};

/* usb specific object needed to register this driver with the usb subsystem */
static struct usb_driver sranger_driver = {
#if LINUX_VERSION_CODE < KERNEL_VERSION(2,6,16)
	.owner =	THIS_MODULE,
#endif
        .name =		"sranger",
	.probe =	sranger_probe,
	.disconnect =	sranger_disconnect,
	.id_table =	sranger_table,
};


#include "usb-dbg.c"

static inline __u16 size_limit (__u16 x, __u16 limit) {
	if (x > limit) return limit;
	return x;
}

/**
 *	usb_sranger_debug_data
 */
static inline void usb_sranger_debug_data (const char *function, int size, const unsigned char *data)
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
 *	sranger_delete
 */
static inline void sranger_delete (struct kref *kref)
{
	struct usb_sranger *dev =  to_sranger_dev(kref);

	usb_put_dev(dev->udev);

	if (dev->control_in_buffer != NULL)
		kfree (dev->control_in_buffer);
	if (dev->control_out_buffer != NULL)
		kfree (dev->control_out_buffer);
	if (dev->bulk_in_buffer != NULL)
		kfree (dev->bulk_in_buffer);
	if (dev->bulk_out_buffer != NULL)
		kfree (dev->bulk_out_buffer);
	if (dev->write_urb != NULL)
		usb_free_urb (dev->write_urb);
	kfree (dev);
}


/**
 *	sranger_open
 */
static int sranger_open (struct inode *inode, struct file *file)
{
	struct usb_sranger *dev = NULL;
	struct usb_sranger_file_data *f_data = NULL;
	struct usb_interface *interface;
	int subminor;
	int retval = 0;
	
	dbg ("%s", __FUNCTION__);

	subminor = iminor(inode);

	interface = usb_find_interface (&sranger_driver, subminor);
	if (!interface) {
		SRANGER_ERROR ("%s - error, can't find device for minor %d",
		     __FUNCTION__, subminor);
		retval = -ENODEV;
		goto exit_no_device;
	}

	dev = usb_get_intfdata(interface);
	if (!dev) {
		retval = -ENODEV;
		goto exit_no_device;
	}

	if (!(f_data = kzalloc (sizeof (struct usb_sranger_file_data), GFP_KERNEL))) {
		SRANGER_ERROR ("open_sranger: Out of memory.");
		retval = -ENODEV;
		goto exit_no_device;
	}

	//memset (f_data, 0, sizeof(struct usb_sranger_file_data));
        f_data->usb_sr = dev;
        /* default is data space */
        f_data->address = 0;
        f_data->read_entry_point = SRANGER_READ_DATA_SPACE;
        f_data->write_entry_point = SRANGER_WRITE_DATA_SPACE;


	/* increment our usage count for the device */
	kref_get(&dev->kref);


	/* (old) increment our usage count for the driver */
	++dev->open;
        f_data->num = dev->open;

	/* save our object in the file's private structure */
	file->private_data = f_data;

exit_no_device:
	return retval;
}


/**
 *	sranger_release
 */
static int sranger_release (struct inode *inode, struct file *file)
{
	struct usb_sranger *dev = NULL;
	int retval = 0;

	dev = ((struct usb_sranger_file_data *)file->private_data)->usb_sr;
	if (dev == NULL) {
		dbg ("%s - object is NULL", __FUNCTION__);
		return -ENODEV;
	}

	dbg ("%s - minor %d", __FUNCTION__, dev->minor);

	/* wait for any bulk writes that might be going on to finish up */
	if (atomic_read (&dev->write_busy))
		wait_for_completion (&dev->write_finished);

	/* free private file data allocated at open */
	kfree(file->private_data);
	file->private_data = NULL;

	/* decrement the count on our device */
	kref_put(&dev->kref, sranger_delete);

	/* (old) our own counter */
	--dev->open;

	return retval;
}

/*
 * handle llseek sranger device fileio request:
 *  - set read/write address (offset)
 *  - set of read/write space (prog/data/io) (orig)
 */
static loff_t sranger_llseek(struct file *file, loff_t offset, int orig)
{
        struct usb_sranger_file_data *f_data = (struct usb_sranger_file_data *)file->private_data;
	struct usb_sranger *dev = ((struct usb_sranger_file_data *)file->private_data)->usb_sr;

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

        f_data->address = (__u16)(offset&0xffff);

	/* Adress from 0x10000 is IO space, orig == SRANGER_SEEK_IO_SPACE did not work for some reason?!?! */
	if (offset > 0xffff){
		orig = SRANGER_SEEK_IO_SPACE;
		offset &= 0xffff;
	}

        switch (orig) {
                case SRANGER_SEEK_DATA_SPACE:
                        f_data->read_entry_point  = SRANGER_READ_DATA_SPACE;
                        f_data->write_entry_point = SRANGER_WRITE_DATA_SPACE;
                        dbg("llseek_sranger: DATA_SPACE:%04x", f_data->address);
                        break;
                case SRANGER_SEEK_PROG_SPACE:
                        f_data->read_entry_point  = SRANGER_READ_PROG_SPACE;
                        f_data->write_entry_point = SRANGER_WRITE_PROG_SPACE;
                        dbg("llseek_sranger: PROG_SPACE:%04x", f_data->address);
                        break;
                case SRANGER_SEEK_IO_SPACE:
                        f_data->read_entry_point  = SRANGER_READ_IO_SPACE;
                        f_data->write_entry_point = SRANGER_WRITE_IO_SPACE;
                        dbg("llseek_sranger: IO_SPACE:%04x", f_data->address);
                        break;
                default:
			break; /* no change of address space! */
        }

	/* unlock the device */
	up (&dev->sem);
        return (file->f_pos = offset);
}

/**
 *	sranger_read
 */
static ssize_t sranger_read (struct file *file, char *buffer, size_t count, loff_t *ppos)
{
	struct usb_sranger *dev = ((struct usb_sranger_file_data *)file->private_data)->usb_sr;
        struct usb_sranger_file_data *f_data = (struct usb_sranger_file_data *)file->private_data;
	__u16 length = size_limit (count, dev->control_in_size);
	int retval = 0;
	
	dbg ("%s - minor 0x%x, count = 0x%04x, address = 0x%06x, read_entry_point = 0x%08x", __FUNCTION__,
	     dev->minor, (int)count, f_data->address, f_data->read_entry_point);

	/* lock this object */
	down (&dev->sem);

	/* verify that the device wasn't unplugged */
	if (!dev->present) {
		up (&dev->sem);
		return -ENODEV;
	}

	if (length < 2) {
		up (&dev->sem);
		SRANGER_ERROR ("%s - data packet too small!", __FUNCTION__);
		return 0;
	}

	if (length&1) {  /* must be even! */
		length--;
		SRANGER_ERROR ("%s - data packet has odd length, truncating by one!", __FUNCTION__);
	}

	
#if 0
	/* do an immediate bulk read to get data from the device */
	retval = usb_bulk_msg (dev->udev,
			       usb_rcvbulkpipe (dev->udev, 
						dev->bulk_in_endpointAddr),
			       dev->bulk_in_buffer, dev->bulk_in_size,
			       &count, HZ*10);
	if (!retval) ...;
#endif
	{ /* we are limited ?? by a max length of 0x1000 for one control transfer */
		__u16 packet_length = size_limit (length, 0x1000);
		int offset = 0;
		int i=MAX_CT; /* limit num control transfers to MAX_CT => 0xMAX_CT000 */
		int ret;
		retval = 0;
		do {
			/* do an immediate control read to get data from the device */
			dbg ("KERN IN: Packet #%d, l=%04x, off=%04x",MAX_CT-i,packet_length,offset);
			ret = usb_control_msg (dev->udev, usb_rcvctrlpipe (dev->udev, 0),
					       SRANGER_USB_REQUEST_K_DATA_MOVE, /* u8 bmRequest: K_Data_Move */
					       USB_DIR_IN | USB_TYPE_VENDOR | USB_RECIP_DEVICE, /* u8 bmReqestType*/
					       f_data->read_entry_point, /* u16 bmValue: entry point address (MEM/DATA/IO) */
					       f_data->address+(offset>>1),          /* u16 bmIndex: transfer address in DSP */
					       dev->control_in_buffer+offset,   /* void *data */
					       packet_length,        /* u16 bmLength: num bytes */
					       RD_TIMEOUT);   /* int timeout */

			if (ret < 0) { retval=ret; break; }
			retval += ret;
			offset += packet_length;
			packet_length = size_limit (length-offset, 0x1000);

		} while (packet_length > 0 && --i);
	}

	/* if the read was successful, copy the data to userspace */
	if (retval > 0) {
		if (copy_to_user (buffer, dev->control_in_buffer, retval))
			retval = -EFAULT;
	} else {
		print_usb_error(retval);
		SRANGER_ERROR ("%s - control msg failed, error %d", __FUNCTION__, retval);
	}
	
	/* unlock the device */
	up (&dev->sem);
	return retval;
}


/**
 *	sranger_write
 */
static ssize_t sranger_write (struct file *file, const char *buffer, size_t count, loff_t *ppos)
{
	struct usb_sranger *dev = ((struct usb_sranger_file_data *)file->private_data)->usb_sr;
        struct usb_sranger_file_data *f_data = (struct usb_sranger_file_data *)file->private_data;
	__u16 length = size_limit (count, dev->control_in_size);
	int retval = 0;

	dbg ("%s - minor %d, count = 0x%x, address = 0x%06x, write_entry_point = 0x%08x", __FUNCTION__,
	     dev->minor, (int)count, f_data->address, f_data->write_entry_point);

	/* lock this object */
	down (&dev->sem);

	/* verify that the device wasn't unplugged */
	if (!dev->present) {
		retval = -ENODEV;
		goto exit;
	}

	/* verify that we actually have some data to write */
	if (count == 0) {
		dbg ("%s - write request of 0 bytes", __FUNCTION__);
		goto exit;
	}

	if (length < 2) {
		up (&dev->sem);
		SRANGER_ERROR ("%s - data packet too small!", __FUNCTION__);
		return 0;
	}

	if (length&1) {  /* must be even! */
		length--;
		SRANGER_ERROR ("%s - data packet has odd length, truncating by one!", __FUNCTION__);
	}

#if 0  /* template for later use... in case we have a bulk endpoint sometime */
	/* see if we are already in the middle of a write */
	if (dev->write_urb->status == -EINPROGRESS) {
		dbg ("%s - already writing", __FUNCTION__);
		goto exit;
	}

	/* we can only write as much as 1 urb will hold */
	bytes_written = (count > dev->bulk_out_size) ? 
				dev->bulk_out_size : count;

	/* copy the data from userspace into our urb */
	if (copy_from_user(dev->write_urb->transfer_buffer, buffer, 
			   bytes_written)) {
		retval = -EFAULT;
		goto exit;
	}

	usb_sranger_debug_data (__FUNCTION__, bytes_written, 
				dev->write_urb->transfer_buffer);

	/* set up our urb */
	FILL_BULK_URB(dev->write_urb, dev->udev, 
		      usb_sndbulkpipe(dev->udev, dev->bulk_out_endpointAddr),
		      dev->write_urb->transfer_buffer, bytes_written,
		      sranger_write_bulk_callback, dev);

	/* send the data out the bulk port */
	retval = usb_submit_urb(dev->write_urb);
#endif

	/* copy the data from userspace into our buffer */
	if (copy_from_user(dev->control_out_buffer, buffer, length)) {
		retval = -EFAULT;
		goto exit;
	}

	{ /* we are limited ?? by a max length of 0x1000 for one control transfer */
		__u16 packet_length = size_limit (length, 0x1000);
		int offset = 0;
		int i=MAX_CT; /* limit num control transfers to MAX_CT => 0xMAX_CT000 */
		int ret;
		retval = 0;
		do {
			/* do an immediate control read to get data from the device */
			dbg ("KERN OUT: Packet #%d, l=%04x, off=%04x",MAX_CT-i,packet_length,offset);
			ret = usb_control_msg (dev->udev, usb_sndctrlpipe (dev->udev, 0),
					       SRANGER_USB_REQUEST_K_DATA_MOVE, /* u8 bmRequest: K_Data_Move */
					       USB_DIR_OUT | USB_TYPE_VENDOR | USB_RECIP_DEVICE, /* u8 bmReqestType*/
					       f_data->write_entry_point, /* u16 bmValue: entry point address (MEM/DATA/IO) */
					       f_data->address+(offset>>1),           /* u16 bmIndex: transfer address in DSP */
					       dev->control_out_buffer+offset,   /* void *data */
					       packet_length,        /* u16 bmLength: num bytes */
					       WR_TIMEOUT);   /* int timeout */

			if (ret < 0) { retval=ret; break; }
			retval += ret;
			offset += packet_length;
			packet_length = size_limit (length-offset, 0x1000);

		} while (packet_length > 0 && --i);
	}

	if (retval < 0) {
		print_usb_error(retval);
		SRANGER_ERROR ("%s - control msg failed, error %d", __FUNCTION__, retval);
	}

exit:
	/* unlock the device */
	up (&dev->sem);

	return retval;
}


/**
 *	sranger_ioctl
 */
#if LINUX_VERSION_CODE >= KERNEL_VERSION(2, 6, 36)
  static long sranger_ioctl (struct file *file, unsigned int cmd, unsigned long arg)
#else
  static int sranger_ioctl (struct inode *inode, struct file *file, unsigned int cmd, unsigned long arg)
#endif
{
	struct usb_sranger *dev;
	struct usb_sranger_file_data *f_data;
	int result = 0;

	f_data =  (struct usb_sranger_file_data *)file->private_data;
	dev    = ((struct usb_sranger_file_data *)file->private_data)->usb_sr;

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
	case SRANGER_IOCTL_VENDOR :
		up (&dev->sem);
		return (put_user(USB_SRANGER_VENDOR_ID, (unsigned int *) arg));

	case SRANGER_IOCTL_PRODUCT :
		up (&dev->sem);
		return (put_user(dev->udev->descriptor.idProduct, (unsigned int *) arg));

 	case SRANGER_IOCTL_ASSERT_DSP_RESET:
                dbg ("%s (%d): ASSERT_DSP_RESET", __FUNCTION__, dev->minor);
                result = usb_control_msg (dev->udev, usb_sndctrlpipe(dev->udev, 0),
                                          SRANGER_USB_REQUEST_DSP_RESET, /* u8 bmRequest: DSPReset assert */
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
 			SRANGER_ERROR ("%s: (%d): ASSERT_DSP_RESET, control_msg returned %d", __FUNCTION__, 
			    dev->minor, result);
 			return -EIO;
 		}

 		return result;

 	case SRANGER_IOCTL_RELEASE_DSP_RESET:
                dbg ("%s (%d): RELEASE_DSP_RESET", __FUNCTION__, dev->minor);
                result = usb_control_msg (dev->udev, usb_sndctrlpipe(dev->udev, 0),
                                          SRANGER_USB_REQUEST_DSP_RESET, /* u8 bmRequest: DSPReset release */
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
 			SRANGER_ERROR ("%s: (%d): RELEASE_DSP_RESET, control_msg returned %d", __FUNCTION__,
			    dev->minor, result);
 			return -EIO;
 		}

 		return result;

 	case SRANGER_IOCTL_INTERRUPT_DSP_FROM_HPI:
                dbg ("%s (%d): INTERRUPT_DSP_FROM_HPI", __FUNCTION__, dev->minor);
                result = usb_control_msg (dev->udev, usb_sndctrlpipe(dev->udev, 0),
                                          SRANGER_USB_REQUEST_INT_DSP_HPI, /* u8 bmRequest: DSPInt */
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
 			SRANGER_ERROR ("%s: (%d): INTERRUPT_DSP_FROM_HPI, control_msg returned %d", __FUNCTION__, 
			    dev->minor, result);
 			return -EIO;
 		}

 		return result;

 	case SRANGER_IOCTL_W_LEDS:
                dbg ("%s (%d): W_LEDS %d", __FUNCTION__, dev->minor, (int)(arg&3));
                result = usb_control_msg (dev->udev, usb_sndctrlpipe(dev->udev, 0),
                                          SRANGER_USB_REQUEST_W_LEDS, /* u8 bmRequest: W_LEDS */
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
 			SRANGER_ERROR ("%s: (%d): W_LEDS, control_msg returned %d", __FUNCTION__, 
			    dev->minor, result);
 			return -EIO;
 		}

 		return result;

 	case SRANGER_IOCTL_HPI_MOVE_OUTREQUEST:
		if (copy_from_user(&dev->hpi_args, (void *)arg, sizeof(dev->hpi_args))){
			up (&dev->sem);
			return -EFAULT;
		}
		dev->hpi_args.length = size_limit (dev->hpi_args.length, dev->control_out_size);

		if (copy_from_user(dev->control_out_buffer, dev->hpi_args.buffer, dev->hpi_args.length)) {
			up (&dev->sem);
			return -EFAULT;
		}

		dbg ("%s (%d): HPI_MOVE_OUTREQUEST, args.index:%x args.length:%x", __FUNCTION__, 
		    dev->minor, dev->hpi_args.index, dev->hpi_args.length);

		usb_sranger_debug_data (__FUNCTION__, // " - HPI_MOVE_OUT"
					(int) dev->hpi_args.length, 
					dev->control_out_buffer);

		if (dev->hpi_args.length < 2) {
			up (&dev->sem);
			SRANGER_ERROR ("%s: data packet too small!", __FUNCTION__);
			return 0;
		}

		if (dev->hpi_args.length&1) {  /* must be even! */
			dev->hpi_args.length--;
			SRANGER_ERROR ("%s: data packet has odd length, truncating by one!", __FUNCTION__);
		}

		{ /* we are limited ?? by a max length of 0x1000 for one control transfer */
			__u16 length = size_limit (dev->hpi_args.length, 0x1000);
			int offset = 0;
			int i=MAX_CT;
			int retval;
			result = 0;
			do {
				dbg ("HPI OUT: Packet #%d, l=%04x, off=%04x", MAX_CT-i, length, offset);
				retval = usb_control_msg (dev->udev, usb_sndctrlpipe(dev->udev, 0),
							  SRANGER_USB_REQUEST_HPI_MOVE, /* u8 bmRequest: HPIMove */
							  USB_DIR_OUT | USB_TYPE_VENDOR | USB_RECIP_DEVICE, /* u8 bmReqestType*/
							  0, /* u16 bmValue */
							  dev->hpi_args.index+(offset>>1), /* u16 bmIndex */
							  dev->control_out_buffer+offset, /* void *data */
							  length,    /* u16 bmLength */
							  WR_TIMEOUT  /* int timeout */
					);
				if (retval < 0) { result=retval; break; }
				result += retval;
				offset += length;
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

 	case SRANGER_IOCTL_HPI_MOVE_INREQUEST:
		if (copy_from_user(&dev->hpi_args, (void *)arg, sizeof(dev->hpi_args))){
			up (&dev->sem);
			return -EFAULT;
		}
		dev->hpi_args.length = size_limit (dev->hpi_args.length, dev->control_in_size);

		dbg ("%s (%d): HPI_MOVE_INREQUEST, args.index:%x args.length:%x", __FUNCTION__, 
		    dev->minor, dev->hpi_args.index, dev->hpi_args.length);

		if (dev->hpi_args.length < 2) {
			up (&dev->sem);
			SRANGER_ERROR ("%s: data packet too small!", __FUNCTION__);
			return 0;
		}

		if (dev->hpi_args.length&1) {  /* must be even! */
			dev->hpi_args.length--;
			SRANGER_ERROR ("%s: data packet has odd length, truncating by one!", __FUNCTION__);
		}

		{ /* we are limited ?? by a max length of 0x1000 for one control transfer */
			__u16 length = size_limit (dev->hpi_args.length, 0x1000);
			int offset = 0;
			int i=MAX_CT;
			int retval;
			result = 0;
			do {
				dbg ("HPI IN: Packet #%d, l=%04x, off=%04x",MAX_CT-i,length,offset);
				retval = usb_control_msg (dev->udev, usb_rcvctrlpipe(dev->udev, 0),
							  SRANGER_USB_REQUEST_HPI_MOVE, /* u8 bmRequest: HPIMove */
							  USB_DIR_IN | USB_TYPE_VENDOR | USB_RECIP_DEVICE, /* u8 bmReqestType*/
							  0, /* u16 bmValue */
							  dev->hpi_args.index+(offset>>1),    /* u16 bmIndex */
							  dev->control_in_buffer+offset, /* void *data */
							  length,   /* u16 bmLength */
							  RD_TIMEOUT  /* int timeout */
					);
				if (retval < 0) { result=retval; break; }
				result += retval;
				offset += length;
				length = size_limit (dev->hpi_args.length-offset, 0x1000);
			} while (length > 0 && --i);
		}
		up (&dev->sem);
		if (result < 0){
			print_usb_error(result);
			return -EIO;
		} else
			dbg ("%s (%d): Bytes received=%04x", __FUNCTION__, dev->minor, result);

		usb_sranger_debug_data (__FUNCTION__, // "HPI_MOVE_IN", 
					result, 
					dev->control_in_buffer);

		if (copy_to_user(dev->hpi_args.buffer, dev->control_in_buffer, result))
			return -EFAULT;

 		return result;

 	case SRANGER_IOCTL_HPI_CONTROL_OUTREQUEST:
		if (copy_from_user(&dev->control_args, (void *)arg, sizeof(dev->control_args))){
			up (&dev->sem);
			return -EFAULT;
		}
		dbg ("%s (%d): HPI_CONTROL_OUTREQUEST %x", __FUNCTION__, 
		    dev->minor, dev->control_args.control_word);

                result = usb_control_msg (dev->udev, usb_sndctrlpipe(dev->udev, 0),
                                          SRANGER_USB_REQUEST_HPI_CONTROL, /* u8 bmRequest: HPI CONTROL */
                                          USB_DIR_OUT | USB_TYPE_VENDOR | USB_RECIP_DEVICE, /* u8 bmReqestType*/
                                          0, /* u16 bmValue */
                                          0, /* u16 bmIndex */
                                          &dev->control_args, /* void *data */
                                          2, /* u16 bmLength */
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

 	case SRANGER_IOCTL_HPI_CONTROL_INREQUEST:
		if (copy_from_user(&dev->control_args, (void *)arg, sizeof(dev->control_args))){
			up (&dev->sem);
			return -EFAULT;
		}
		info ("%s (%d): HPI_CONTROL_INREQUEST, [Data received: ControlWord=%04x]", __FUNCTION__, 
		     dev->minor, dev->control_args.control_word);
                dev->control_args.control_word=0x1234;
		info ("%s (%d): HPI_CONTROL_INREQUEST, [Reset to magic: ControlWord=%04x]", __FUNCTION__, 
		     dev->minor, dev->control_args.control_word);

                result = usb_control_msg (dev->udev, usb_rcvctrlpipe(dev->udev, 0),
                                          SRANGER_USB_REQUEST_HPI_CONTROL, /* u8 bmRequest: HPIControl */
                                          USB_DIR_IN | USB_TYPE_VENDOR | USB_RECIP_DEVICE, /* u8 bmReqestType*/
                                          0, /* u16 bmValue */
                                          0, /* u16 bmIndex */
                                          (void*)&dev->control_args, /* void *data */
                                          2, /* u16 bmLength */
                                          RD_TIMEOUT  /* int timeout */
                        );

		up (&dev->sem);
 		if (result < 0) {
			print_usb_error(result);
 			return -EIO;
 		} else
			dbg ("%s (%d): Bytes received=%04x, ControlWord=%04x=", __FUNCTION__, 
			     dev->minor, result, (int)dev->control_args.control_word);

		if (copy_to_user((void *)arg, &dev->control_args, sizeof(dev->control_args)))
			return -EFAULT;
		
		return result;

 	case SRANGER_IOCTL_KERNEL_EXEC:
                dbg ("%s (%d): KERNEL_EXEC 0x%04x\n", __FUNCTION__, dev->minor, (int)(arg&0xffff));
                result = usb_control_msg (dev->udev, usb_sndctrlpipe(dev->udev, 0),
                                          SRANGER_USB_REQUEST_KERNEL_EXEC, /* u8 bmRequest: K_EXEC */
                                          USB_DIR_OUT | USB_TYPE_VENDOR | USB_RECIP_DEVICE, /* u8 bmReqestType*/
                                          (__u16)(arg&0xffff), /* u16 bmValue */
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

 	case SRANGER_IOCTL_KERNEL_TIMEOUT:
                dbg ("%s(%d): KERNEL_TIMEOUT %d\n", __FUNCTION__, dev->minor, (int)(arg&1));
                result = usb_control_msg (dev->udev, usb_sndctrlpipe(dev->udev, 0),
                                          SRANGER_USB_REQUEST_KERNEL_TIMEOUT, /* u8 bmRequest: K_TIMEOUT */
                                          USB_DIR_OUT | USB_TYPE_VENDOR | USB_RECIP_DEVICE, /* u8 bmReqestType*/
                                          (__u16)(arg&1), /* u16 bmValue */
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
/*
 * talk to Signal Ranger kernel via TALK-MBOX, terminal mode:
 * - not yet implemented.
 */
	case SRANGER_IOCTL_MBOX_EMPTY:
		up (&dev->sem);
                return 0;
	case SRANGER_IOCTL_MBOX_FULL:
		up (&dev->sem);
                return 0;
	case SRANGER_IOCTL_MBOX_WRITE:
		up (&dev->sem);
                return 0;
	case SRANGER_IOCTL_MBOX_READ:
		up (&dev->sem);
                return 0;
        default:
		break;
	}
	
	/* unlock the device */
	up (&dev->sem);
	
	/* return that we did not understand this ioctl call */
	return -ENOTTY;
}


#if 0 /* template for later use... in case we have a bulk endpoint sometime */
/**
 *	sranger_write_bulk_callback
 */
static void skel_write_bulk_callback (struct urb *urb, struct pt_regs *regs)
{
	struct usb_skel *dev = (struct usb_skel *)urb->context;

	dbg("%s - minor %d", __FUNCTION__, dev->minor);

	/* sync/async unlink faults aren't errors */
	if (urb->status && !(urb->status == -ENOENT ||
				urb->status == -ECONNRESET)) {
		dbg("%s - nonzero write bulk status received: %d",
		    __FUNCTION__, urb->status);
	}

	/* notify anyone waiting that the write has finished */
	atomic_set (&dev->write_busy, 0);
	complete (&dev->write_finished);
}
#endif

/**
 *	sranger_probe
 *
 *	Called by the usb core when a new device is connected that it thinks
 *	this driver might be interested in.
 */
static int sranger_probe(struct usb_interface *interface, const struct usb_device_id *id)
{
	struct usb_device *udev = interface_to_usbdev(interface);
	struct usb_sranger *dev = NULL;
	struct usb_host_interface *iface_desc;
/*	struct usb_endpoint_descriptor *endpoint; */
	int buffer_size;
/*	int i; */
	int retval = -ENOMEM;

        info ("%s - probing for B.Paillard Signal Ranger STD and SP2 DSP card(s)", __FUNCTION__);
	
	/* See if the device offered us matches what we can accept */
	if ((udev->descriptor.idVendor != USB_SRANGER_VENDOR_ID 
	     && udev->descriptor.idVendor != USB_SRANGER_VENDOR_ID_PPC) || 
	    (   (udev->descriptor.idProduct != USB_SRANGER_STD_PRODUCT_ID)
	     && (udev->descriptor.idProduct != USB_SRANGER_SP2_PRODUCT_ID)
	     && (udev->descriptor.idProduct != USB_SRANGER_SP2_PRODUCT_ID_PPC)
		    )) {
		info ("%s  - sorry, no supported SRanger card(s) found, VendorId: 0x%x ProdId: 0x%x",
		      __FUNCTION__, 
		      udev->descriptor.idVendor,
		      udev->descriptor.idProduct);
		return -ENODEV;
	}

	if (udev->descriptor.idVendor == USB_SRANGER_VENDOR_ID_PPC){
		// fix it -- bullshit.:-( :reg auf:
		int tmp;
		tmp = udev->descriptor.idVendor;
		udev->descriptor.idVendor = ((tmp&0x00ff)<<8) | ((tmp&0xff00)>>8);
		tmp = udev->descriptor.idProduct;
		udev->descriptor.idProduct = ((tmp&0x00ff)<<8) | ((tmp&0xff00)>>8);
		info ("VendorId & ProductId endianess fixed. -- PPC");
	}


	/* allocate memory for our device state and intialize it */
	dev = kzalloc (sizeof(struct usb_sranger), GFP_KERNEL);
	if (!dev)
		return -ENOMEM;

	kref_init(&dev->kref);

	#if LINUX_VERSION_CODE >= KERNEL_VERSION(2, 6, 37)
		sema_init(&dev->sem, 1);
	#else
		init_MUTEX (&dev->sem);
	#endif
	dev->udev =  usb_get_dev(interface_to_usbdev(interface));
	dev->interface = interface;

	buffer_size = IBUF_SIZE;
	dev->control_in_size = buffer_size;
	dev->control_in_buffer = kzalloc (buffer_size, GFP_KERNEL);
	if (!dev->control_in_buffer) {
		info("Couldn't allocate control_in_buffer, size=%04x", buffer_size);
		SRANGER_ERROR ("Couldn't allocate control_in_buffer");
		goto error;
	}
	memset (dev->control_in_buffer, 0xab, sizeof (*dev->control_in_buffer));

	buffer_size = OBUF_SIZE;
	dev->control_out_size = buffer_size;
	dev->control_out_buffer = kzalloc (buffer_size, GFP_KERNEL);
	if (!dev->control_out_buffer) {
		info("Couldn't allocate control_out_buffer, size=%04x", buffer_size);
		SRANGER_ERROR ("Couldn't allocate control_out_buffer");
		goto error;
	}
	memset (dev->control_out_buffer, 0x9e, sizeof (*dev->control_out_buffer));

	/* set up the endpoint information */
	/* check out the endpoints */
	iface_desc = &interface->altsetting[0];

	/* SRanger has no more than the default endpoint 0 yet, keeping this as a template */
#if 0
	for (i = 0; i < iface_desc->bNumEndpoints; ++i) {
		endpoint = &iface_desc->endpoint[i];

		if ((endpoint->bEndpointAddress & 0x80) &&
		    ((endpoint->bmAttributes & 3) == 0x02)) {
			/* we found a bulk in endpoint */
			buffer_size = endpoint->wMaxPacketSize;
			dev->bulk_in_size = buffer_size;
			dev->bulk_in_endpointAddr = endpoint->bEndpointAddress;
			dev->bulk_in_buffer = kmalloc (buffer_size, GFP_KERNEL);
			info (__FUNCTION__ " - we found a bulk in endpoint, size:%d", buffer_size);
			if (!dev->bulk_in_buffer) {
				SRANGER_ERROR ("Couldn't allocate bulk_in_buffer");
				goto error;
			}
		}
		
		if (((endpoint->bEndpointAddress & 0x80) == 0x00) &&
		    ((endpoint->bmAttributes & 3) == 0x02)) {
			/* we found a bulk out endpoint */
			dev->write_urb = usb_alloc_urb(0);
			if (!dev->write_urb) {
				SRANGER_ERROR ("No free urbs available");
				goto error;
			}
			buffer_size = endpoint->wMaxPacketSize;
			dev->bulk_out_size = buffer_size;
			dev->bulk_out_endpointAddr = endpoint->bEndpointAddress;
			dev->bulk_out_buffer = kmalloc (buffer_size, GFP_KERNEL);
			info (__FUNCTION__ " - we found a bulk out endpoint, size:%d", buffer_size);
			if (!dev->bulk_out_buffer) {
				SRANGER_ERROR ("Couldn't allocate bulk_out_buffer");
				goto error;
			}
			FILL_BULK_URB(dev->write_urb, udev, 
				      usb_sndbulkpipe(udev, 
						      endpoint->bEndpointAddress),
				      dev->bulk_out_buffer, buffer_size,
				      sranger_write_bulk_callback, dev);
		}
	}
#endif

	/* allow device read, write and ioctl */
	dev->present = 1;

	/* we can register the device now, as it is ready */
	usb_set_intfdata (interface, dev);
	retval = usb_register_dev (interface, &sranger_class);
	if (retval) {
		/* something prevented us from registering this driver */
		SRANGER_ERROR ("Not able to get a minor for this device.");
		usb_set_intfdata (interface, NULL);
		goto error;
	}

	dev->minor = interface->minor;

	/* let the user know what node this device is now attached to */
	if (udev->descriptor.idProduct == USB_SRANGER_STD_PRODUCT_ID)
		info ("%s - USB SignalRanger STD device now attached to sranger_%d", __FUNCTION__, dev->minor);
	else
//		if (udev->descriptor.idProduct == USB_SRANGER_SP2_PRODUCT_ID) // there is no other SR yet
		info ("%s - USB SignalRanger SP2 device now attached to sranger_%d", __FUNCTION__, dev->minor);


	info ("%s - USB Devive Information:", __FUNCTION__);
	info ("%s - Vendor :    0x%x", __FUNCTION__, udev->descriptor.idVendor);
	info ("%s - Product:    0x%x", __FUNCTION__, udev->descriptor.idProduct);
	info ("%s - Device Ver: %x.%02x\n", __FUNCTION__, 
	      udev->descriptor.bcdDevice >> 8, udev->descriptor.bcdDevice & 0xff);

#ifdef CONFIG_USB_DEBUG
	info ("%s - iManufact.: 0x%x", __FUNCTION__, udev->descriptor.iManufacturer);
	info ("%s - iProduct:   0x%x", __FUNCTION__, udev->descriptor.iProduct);
	info ("%s - iSerialNu.: 0x%x", __FUNCTION__, udev->descriptor.iSerialNumber);

	info ("%s - ---- Device Descriptor ----", __FUNCTION__);
        usb_show_device (udev);

        info("probe_sranger: get configuration, conf=%d", usb_get_configuration (udev));
        info("probe_sranger: set configuration, conf:=1 result=%d", usb_set_configuration (udev, 1));
        info("probe_sranger: get configuration, conf=%d", usb_get_configuration (udev));
#endif

	goto exit;
	
error:
	if (dev)
		kref_put(&dev->kref, sranger_delete);
	
	return retval;

exit:
	return 0;
}


/**
 *	sranger_disconnect
 *
 *	Called by the usb core when the device is removed from the system.
 */
static void sranger_disconnect(struct usb_interface *interface)
{
	struct usb_sranger *dev;
	int minor = interface->minor;

//	lock_kernel();

	info("USB SignalRanger STD/SP2 #%d disconnect", minor);	
	//lock_kernel();

	dev = usb_get_intfdata (interface);
	dev->present = 0;

	//usb_set_intfdata (interface, NULL);

	/* give back our minor */
	usb_deregister_dev (interface, &sranger_class);

//	unlock_kernel();

	/* decrement our usage count */
	kref_put(&dev->kref, sranger_delete);

	info("USB SignalRanger STD/SP2 #%d now disconnected", minor);
}



/**
 *	usb_sranger_init
 */
static int __init usb_sranger_init(void)
{
	int result;

	/* register this driver with the USB subsystem */
	result = usb_register(&sranger_driver);
	if (result < 0) {
		SRANGER_ERROR ("usb_register failed for the "__FILE__" driver. Error number %d",
		    result);
		return -1;
	}

	info(DRIVER_DESC " " DRIVER_VERSION);
	if (debug)
		info ("%s - debug messages are enabled", __FUNCTION__);

	return 0;
}


/**
 *	usb_sranger_exit
 */
static void __exit usb_sranger_exit(void)
{
	/* deregister this driver with the USB subsystem */
	usb_deregister(&sranger_driver);
}


module_init (usb_sranger_init);
module_exit (usb_sranger_exit);

MODULE_AUTHOR(DRIVER_AUTHOR);
MODULE_DESCRIPTION(DRIVER_DESC);
MODULE_LICENSE("GPL");

