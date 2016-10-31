#!/bin/bash
#
# This scripts updates the modified kernel and install it. 
# TIPS: Remove the old one first to avoid boot menu to be flooded by entries.
#
# Author: Kewin Rausch <kewin.rausch@create-net.org>
#
KVER=4.1.24
STACK=/pristine/linux
SCRIPTS=/pristine/scripts

sh $SCRIPTS/clean-previous-kernel.sh
cd $STACK/
make -j 4 modules bzImage && make -j 4 modules_install install || exit
update-initramfs -u -k $KVER