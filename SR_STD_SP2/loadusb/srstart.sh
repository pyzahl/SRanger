sudo fxload-sr-i386 -D /dev/bus/usb/`lsusb | grep "0a59:0100" | awk '{ printf "%03d/%03d",$2,$4 }'` -I SRangerFx

