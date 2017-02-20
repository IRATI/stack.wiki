## Introduction
The goal of this tutorial is to demonstrate how DIF renumbering (the procedure by which addresses of IPC Processes in a DIF are changed) is both a dynamic procedure and a non-service disrupting one. In this tutorial renumbering takes place in a single DIF of about 30 IPC Processes, with the structure of the GEANT European backbone network. This scenario, demonstrated at the [SDN World Congress 2016](https://tnc16.geant.org/core/event/53), has been setup with the demonstrator, using an IRATI image with the master branch snapshot.

![Tutorial 8 scenario: DIF structure (up) and backbone DIF connectivity graph (down)](https://github.com/IRATI/stack/wiki/images/tutorial8-scenario.png)

Seamless renumbering is not only useful to change a network's addressing plan without disrupting existing flows, but also to change the addresses of mobile hosts in mobile networks, as explained in this [tutorial](http://psoc.i2cat.net/sites/default/files/PSOC-tutorial-Mobility-made-simple.pdf).

## 1. Getting the demonstrator
The [Demonstrator](https://github.com/IRATI/demonstrator) is command-line tool (gen.py) which allows the user to easily try and test the IRATI stack in a multi-node scenario. Each node is implemented using a light Virtual Machine (VM), run under the control of the QEMU hypervisor. All the VMs are run locally without any risk for your PC, so you don't need a dedicated machine or multiple physical machines.

To install the demonstrator you need a **physical Linux machine with support for QEMU and KVM**. To obtain the demonstrator, just clone its repository:

    git clone https://github.com/IRATI/demonstrator.git

After that cd into the _demonstrator_ directory.