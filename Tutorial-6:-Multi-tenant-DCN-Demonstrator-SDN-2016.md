## Introduction
The goal of this tutorial is to setup a small RINA-based data centre network capable of supporting isolated computing/storage "slices" for different tenants. The design exploits RINA's recursion capabilities to build a scalable DC architecture using the same building block (the DIF) in two very different scopes: the DC fabric and the tenant layers. This scenario, demonstrated at the [SDN World Congress 2016](https://tnc16.geant.org/core/event/53), has been setup with the demonstrator, using an IRATI image with a pristine-1.5 branch snapshot.

![Tutorial 6 scenario: top view](https://github.com/IRATI/stack/wiki/images/tutorial6-scenario.png)

The image above shows different details of the DC configuration. The topmost part of the image shows the physical systems: the DC has 4 racks of 8 servers, interconnected via a Top of Rack (ToR) router. Each ToR router is connected to two spine routers, forming the DC fabric. The design can scale up by just adding more servers per rack, more racks and more spines (organised in hierarchies of spines if the DC grows very large). The middle part of the figure shows the protocol layers in the design: 

* The DC Fabric DIF provides connectivity over the leaf-spine fabric, which can be treated as a single distributed resource allocation domain. It runs multi-path forwarding policies to exploit the link diversity.
* Multiple VPN DIFs (4 in this tutorial) float on top of the DC fabric DIF, providing isolated computing/storage domains dedicated to customers. Each tenant DIF can be tailored to the customer requirements by plugging in different policies.

The lower part of the image shows the connectivity graph of the IPC Processes in each DIF. The DC Fabric DIF is depicted at the left, while VPN DIFs on the right (in this simple tutorial all VPN DIFs have the same connectivity graph).

## 1. Getting the demonstrator
The [Demonstrator](https://github.com/IRATI/demonstrator) is command-line tool (gen.py) which allows the user to easily try and test the IRATI stack in a multi-node scenario. Each node is implemented using a light Virtual Machine (VM), run under the control of the QEMU hypervisor. All the VMs are run locally without any risk for your PC, so you don't need a dedicated machine or multiple physical machines.

To install the demonstrator you need a **physical Linux machine with support for QEMU and KVM**. To obtain the demonstrator, just clone its repository:

    git clone https://github.com/IRATI/demonstrator.git

After that cd into the _demonstrator_ directory.

## 2. Creating the DC scenario demonstrator configuration file
Enter the _examples_ directory and create a file called _dcvpns.conf_, with the following contents.