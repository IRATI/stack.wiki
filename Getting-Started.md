## How to install the IRATI stack
The IRATI stack should run on all GNU/Linux OS platforms, if it does not, please file a [bug report](https://github.com/IRATI/stack/issues/new).

### How to install the stack in Debian/Linux 7.0 (wheezy)
For the kernel parts, the following packages are required:
* kernel-package
* libncurses5-dev

For the user-space parts, the following packages are required:
* autoconf
* automake
* libtool
* pkg-config
* git
* g++
* protobuf-compiler
* libprotobuf-dev
* openjdk-6-jdk
* maven
* SWIG version 2.x, from http://swig.org 
   * version >2.0.8 required, version 2.0.12 is known to be working fine
   * Depending on your intended setup, libpcre3-dev might be required. If you don’t want its support, just configure SWIG without it by passing the –without-pcre option to its `configure’ script.
* libnl-genl-3-dev and libnl-3-dev:
   * Add ‘deb http://ftp.de.debian.org/debian jessie main’ in /etc/apt/sources.list
   * Run ‘apt-get update’
   * Run ‘apt-get install libnl-genl-3-dev libnl-3-dev’

To use the shim-eth-vlan module you also need to install the ‘vlan’ package.