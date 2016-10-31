#!/bin/bash
#
# Author: Kewin Rausch <kewin.rausch@create-net.org>
#
RDIR=/pristine/userspace
echo "list-ipcps" | sudo socat - UNIX:$RDIR/var/ipcm-console.sock 