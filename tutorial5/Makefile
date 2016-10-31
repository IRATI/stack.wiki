#
# Makefile for Rina Ping.
#
CPP=g++
CC=gcc
#
# Update root folder to aim to IRATI userspace sandbox.
# 	- SYSH stand for IRATI kernel headers files to use.
#	- US stand for User Space headers files to use.
#
ROOT=/pristine
SYSH=$(ROOT)/headers
US=$(ROOT)/userspace
#
# Further organization for the compile action.
#
LIBS=$(US)/lib
LIBRINA_LIBS=-L$(LIBS) -lnl-genl-3 -lnl-3 -lprotobuf -pthread -lpthread -ldl -lstdc++
INCLUDES=-I$(US)/include -I$(SYSH)/include

all:
	#
	# Wraps around librina c++ system libraries.
	#
	# $(CPP) $(INCLUDES) $(LIBRINA_LIBS) -c rinaw.cc
	# ar -rcs librinaw.a rinaw.o $(LIBS)/librina.a $(LIBS)/librinajsoncpp.a
	$(CPP) $(INCLUDES) -c -Wall -Werror -fPIC rinaw.cc
	LD_LIBRARY_PATH=$(US)/lib $(CPP) $(INCLUDES) $(LIBRINA_LIBS) -shared -o librinaw.so rinaw.o -lrina
	#
	# Build rping.
	#
	LD_LIBRARY_PATH=$(US)/lib $(CC) -lpthread -o rping main.c /rping/librinaw.so
	#
	# Build logger
	#
	$(CC) -o logger logger.c
clean:
	rm -rf *.o 