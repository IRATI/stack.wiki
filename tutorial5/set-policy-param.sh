#!/bin/bash
#
# Author: Kewin Rausch <kewin.rausch@create-net.org>
#
RDIR=/pristine/userspace
echo "set-policy-set-param $1 $2 $3 $4" | sudo socat - UNIX:$RDIR/var/ipcm-console.sock 