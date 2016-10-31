#!/bin/bash
#
# Author: Kewin Rausch <kewin.rausch@create-net.org>
#
KVER=4.1.24

rm -r /lib/modules/$KVER
rm -r /boot/config-$KVER
rm -r /boot/initrd.img-$KVER
rm -r /boot/System.map-$KVER
rm -r /boot/vmlinuz-$KVER

update-grub