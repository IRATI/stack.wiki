#!/bin/bash
#
# This script take some arguments:
# $1 - ipc process id.
# $2 - dif name.
# $3 - supporting dif name.
# $4 - neighbor ipc process name.
# $5 - neighbor ipc process instance.
#
# Author: Kewin Rausch <kewin.rausch@create-net.org>
#
RDIR=/pristine/userspace
echo "enroll-to-dif $1 $2 $3 $4 $5" | sudo socat - UNIX:$RDIR/var/ipcm-console.sock 