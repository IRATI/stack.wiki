#############################################################################
## Table of contents                                                        #
#############################################################################

* 1. Introduction
* 2. Software requirements
* 3. Build instructions
* 4. Running and configuring IRATI
    * 4.1 Loading the kernel modules
    * 4.2 The configuration files
    * 4.3 Running the IPC Manager Daemon
* 5. Tutorials
* 6. Overview of the software components

#############################################################################
## 1. Introduction                                                          #
#############################################################################
Since existing network applications are written using the socket API, it comes natural to design
a C RINA API which closely resembles the socket API, provided that the differences in the naming
and addressing scheme and the QoS support are taken into account. The socket API is currently
defined by the POSIX.1-2008 standard; for this reason the API presented in this section will be
referred to as a POSIX-like API for RINA.