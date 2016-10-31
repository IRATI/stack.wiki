#!/bin/bash
#
# Author: Kewin Rausch <kewin.rausch@create-net.org>
#
UNAME=$(cat access.txt | awk -v T=$1 '$1 == T {print $3}')
TARGET=$(cat access.txt | awk -v T=$1 '$1 == T {print $2}')

if [ $# -eq 0 ]
then
	echo "Specify the name of a node!"
	exit
fi

ssh $UNAME@$TARGET