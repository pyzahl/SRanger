#!/bin/sh

gdialog --title "Signal Ranger Reboot" --msgbox " \n Please close all applications using the Signal Ranger now!\n " 200 200

gdialog --title "Signal Ranger Reboot" --msgbox " \n Please dissconnect/zero all SR inputs for the automatic\n offset compensation now!\n \n Alternative:\n Use the SR-DSP Configtool to set/view/load offsets later.\n " 200 200

cd ~/SRanger/loadusb
#./loadusb ../TiCC-project-files/FB_spmcontrol/Debug/FB_spmcontrol.out
./loadusb ../TiCC-project-files/FB_spmcontrol_testing/Debug/FB_spmcontrol.out

gdialog --title "Signal Ranger" --msgbox " \n Reboot done. \n\n Please reconnect all SR inputs now!\n " 200 200

