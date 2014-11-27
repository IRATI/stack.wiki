## Introduction

This tutorial explains how to configure the IRATI stack to instantiate a normal DIF spanning two machines (systems) interconnected by a VLAN, as illustrated in Figure 1.

** TODO: add image **

## Configuration of System 1
Assumptions: the IRATI prototype has been successfully installed in the system as explained in [How to install the IRATI stack.](https://github.com/IRATI/stack/wiki/Getting-Started#how-to-install-the-irati-stack)

### Configuring the VLAN
In order to configure the VLAN, we will first load the _8021q_ kernel module to add VLAN support to the machine.

    modprobe 8021q

After that we will create _VLAN 100_ and assign it to the _eth1_ interface.

    ifconfig eth1 up
    vconfig add eth1 100
    ifconfig eth1.100 up

### Loading the RINA kernel modules


