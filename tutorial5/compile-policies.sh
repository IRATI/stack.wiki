#!/bin/bash
#
# Author: Kewin Rausch <kewin.rausch@create-net.org>
#
SANDBOX=/pristine/
KVER=4.1.16

# Compile and install custom policies.
#
rmmod ecn
cd $SANDBOX/plugins/rdsr-ps/ecn && make && make install || exit

# Compile and install custom policies.
#
rmmod cdrr
cd $SANDBOX/plugins/rdsr-ps/cdrr && make && make install || exit

# Compile and install custom policies.
#
rmmod pffb
cd $SANDBOX/plugins/rdsr-ps/pffb && make && make install || exit

# Compile and install custom policies.
#
rmmod pff_multipath
cd $SANDBOX/plugins/multipath/ && make && make install || exit

# Compile and install custom policies.
#
cd $SANDBOX/plugins/rdsr-ps/fare && make && make install || exit

# Renew...
# depmod -A
