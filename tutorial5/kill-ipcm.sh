#!/bin/bash
#
# Author: Kewin Rausch <kewin.rausch@create-net.org>
#

if [ $# -eq 0 ]; then
	while read line
	do
		NAME=$(echo $line | awk '{print $1}')
		UNAME=$(echo $line | awk '{print $3}')
		TARGET=$(echo $line | awk '{print $2}')
		echo
		echo
		echo "Killing ipcm for node $NAME..."
		ssh -n $UNAME@$TARGET "sudo pkill -SIGINT ipcm"
	done < access.txt
else
	NAME=$1
	UNAME=$(cat access.txt | awk -v T=$NAME '$1 == T {print $3}')
	TARGET=$(cat access.txt | awk -v T=$NAME '$1 == T {print $2}')
	echo
	echo
	echo "Killing ipcm for node $1..."
	ssh -n $UNAME@$TARGET "sudo pkill -SIGINT ipcm"
fi