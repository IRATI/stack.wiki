## Introduction
The goal of this tutorial is to experiment with authentication and SDU protection policies. The scenario to be setup is illustrated in the figure below. This scenario has been tested with the **pristine-1.3 branch**, using 3 XEN Virtual Machines running in the same Host.

![Tutorial 3 scenario](https://github.com/IRATI/stack/wiki/images/tutorial3-scenario.png)

## Configuration
Configuration files must be copied to the stack's installation path "etc" folder (e.g. if you installed it in /usr/local/irati, config files must be in /usr/local/irati/etc).

### Customer border router
Copy the following files into <installation_path>/etc. The configuration assumes that this system will communicate via the Ethernet interface "eth1", configured with VLAN "300".

* [IPCM config file](https://github.com/IRATI/stack/wiki/configurations/tutorial3/customer/ipcm.conf)
* [DIF (shim) 300 template](https://github.com/IRATI/stack/wiki/configurations/tutorial3/customer/shim-eth-vlan.dif)
* [Default DIF template](https://github.com/IRATI/stack/wiki/configurations/tutorial3/customer/default.dif)
* [Access DIF template](https://github.com/IRATI/stack/wiki/configurations/tutorial3/customer/access.dif)
* [Multi-provider DIF template](https://github.com/IRATI/stack/wiki/configurations/tutorial3/customer/multi-provider.dif)
* [Access DIF RSA key](https://github.com/IRATI/stack/wiki/configurations/tutorial3/customer/private_key.pem)
* [Multi-provider DIF RSA key](https://github.com/IRATI/stack/wiki/configurations/tutorial3/customer/private_key2.pem)

### Provider border router 1
Copy the following files into <installation_path>/etc. The configuration assumes that this system will communicate via the Ethernet interface "eth1", configured with VLAN "300" and via the Ethernet interface "eth2", configured with VLAN 310.

* [IPCM config file](https://github.com/IRATI/stack/wiki/configurations/tutorial3/providerb1/ipcm.conf)
* [DIF (shim) 300 template](https://github.com/IRATI/stack/wiki/configurations/tutorial3/providerb1/shim-eth-vlan.dif)
* [DIF (shim) 310 template](https://github.com/IRATI/stack/wiki/configurations/tutorial3/providerb1/shim-eth-vlan2.dif)
* [Default DIF template](https://github.com/IRATI/stack/wiki/configurations/tutorial3/providerb1/default.dif)
* [Access DIF template](https://github.com/IRATI/stack/wiki/configurations/tutorial3/providerb1/access.dif)
* [Regional DIF template](https://github.com/IRATI/stack/wiki/configurations/tutorial3/providerb1/regional.dif)
* [Multi-provider DIF template](https://github.com/IRATI/stack/wiki/configurations/tutorial3/providerb1/multi-provider.dif)
* [Access DIF RSA key](https://github.com/IRATI/stack/wiki/configurations/tutorial3/providerb1/private_key.pem)
* [Multi-provider DIF RSA key](https://github.com/IRATI/stack/wiki/configurations/tutorial3/providerb1/private_key2.pem)

### Provider border router 2
Copy the following files into <installation_path>/etc. The configuration assumes that this system will communicate via the Ethernet interface "eth1", configured with VLAN "310".

* [IPCM config file](https://github.com/IRATI/stack/wiki/configurations/tutorial3/providerb2/ipcm.conf)
* [DIF (shim) 310 template](https://github.com/IRATI/stack/wiki/configurations/tutorial3/providerb2/shim-eth-vlan.dif)
* [Default DIF template](https://github.com/IRATI/stack/wiki/configurations/tutorial3/providerb2/default.dif)
* [Regional DIF template](https://github.com/IRATI/stack/wiki/configurations/tutorial3/providerb2/regional.dif)
* [Multi-provider DIF template](https://github.com/IRATI/stack/wiki/configurations/tutorial3/providerb2/multi-provider.dif)

## System initialization

### Customer border router
Configure the VLAN 300 on the eth1 interface

    modprobe 8021q
    ip link add link eth1 name eth1.300 type vlan id 300
    ip link set dev eth1 up
    ip link set dev eth1.300 up

Load the RINA kernel modules

    modprobe shim-eth-vlan
    modprobe rina-default-plugin
    modprobe normal-ipcp

Startup the IPC Manager in the background

    cd <installation_path>/bin
    ./ipcm -c ../etc/ipcm.conf -l DEBUG &

Log into the IPCM console

    telnet localhost 32766

If everything went ok, you should see the following output when typing the "list-ipcps" command

    IPCM >>> list-ipcps
    Current IPC processes (id | name | type | state | Registered applications | Port-ids of flows provided)
        1 | test-eth-vlan:1:: | shim-eth-vlan | ASSIGNED TO DIF 300 | A.IRATI-1-- | -
        2 | A.IRATI:1:: | normal-ipc | ASSIGNED TO DIF access.DIF | E.IRATI-1-- | -
        3 | E.IRATI:1:: | normal-ipc | ASSIGNED TO DIF multi-provider.DIF | - | -

### Provider 1 border router
Configure the VLAN 300 on the eth1 interface and VLAN 310 on the eth2 interface

    modprobe 8021q
    ip link add link eth1 name eth1.300 type vlan id 300
    ip link set dev eth1 up
    ip link set dev eth1.300 up
    ip link add link eth2 name eth2.310 type vlan id 310
    ip link set dev eth2 up
    ip link set dev eth2.310 up

Load the RINA kernel modules

    modprobe shim-eth-vlan
    modprobe rina-default-plugin
    modprobe normal-ipcp

Startup the IPC Manager in the background

    cd <installation_path>/bin
    ./ipcm -c ../etc/ipcm.conf -l DEBUG &

Log into the IPCM console

    telnet localhost 32766

If everything went ok, you should see the following output when typing the "list-ipcps" command

    IPCM >>> list-ipcps
    Current IPC processes (id | name | type | state | Registered applications | Port-ids of flows provided)
        1 | test-eth-vlan:1:: | shim-eth-vlan | ASSIGNED TO DIF 300 | B.IRATI-1-- | -
        2 | test-eth-vlan2:1:: | shim-eth-vlan | ASSIGNED TO DIF 310 | C.IRATI-1-- | -
        3 | C.IRATI:1:: | normal-ipc | ASSIGNED TO DIF regional.DIF | F.IRATI-1-- | -
        4 | B.IRATI:1:: | normal-ipc | ASSIGNED TO DIF access.DIF | F.IRATI-1-- | -
        5 | F.IRATI:1:: | normal-ipc | ASSIGNED TO DIF multi-provider.DIF | - | -

### Provider 2 border router
Configure the VLAN 310 on the eth1 interface

    modprobe 8021q
    ip link add link eth1 name eth1.310 type vlan id 310
    ip link set dev eth1 up
    ip link set dev eth1.310 up

Load the RINA kernel modules

    modprobe shim-eth-vlan
    modprobe rina-default-plugin
    modprobe normal-ipcp

Startup the IPC Manager in the background

    cd <installation_path>/bin
    ./ipcm -c ../etc/ipcm.conf -l DEBUG &

Log into the IPCM console

    telnet localhost 32766

If everything went ok, you should see the following output when typing the "list-ipcps" command

    IPCM >>> list-ipcps
    Current IPC processes (id | name | type | state | Registered applications | Port-ids of flows provided)
        1 | test-eth-vlan:1:: | shim-eth-vlan | ASSIGNED TO DIF 310 | D.IRATI-1-- | -
        2 | D.IRATI:1:: | normal-ipc | ASSIGNED TO DIF regional.DIF | G.IRATI-1-- | -
        3 | G.IRATI:1:: | normal-ipc | ASSIGNED TO DIF multi-provider.DIF | - | -

## Enrollment
From the provider border router 2, open the IPCM console and type the following commands

    telnet localhost 32766
    IPCM >>> enroll-to-dif 2 regional.DIF 310 C.IRATI 1
    DIF enrollment successfully completed in 12 ms

    IPCM >>> enroll-to-dif 3 multi-provider.DIF regional.DIF F.IRATI 1
    DIF enrollment successfully completed in 16 ms



