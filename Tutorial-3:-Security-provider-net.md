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

If everything went ok, you should see the "DIF enrollment successfully ..." statements. Now from the provider border router 1, open the IPCM console and type the following commands

    telnet localhost 32766
    IPCM >>> enroll-to-dif 4 access.DIF 300 A.IRATI 1
    DIF enrollment successfully completed in 117 ms
    
   IPCM >>> enroll-to-dif 5 multi-provider.DIF access.DIF E.IRATI 1
   DIF enrollment successfully completed in 124 ms

As you have seen the enrollment takes much more time now, because both IPCPs have used the SSH2-based authentication policy, and encrypt all the traffic with the SDU Protection policy that uses AES128.

## Trying some applications

### rina-echo-time
Open a rina-echo-time server at the provider border router 2

    cd <stack installation path>/bin
    ./rina-echo-time -l
    18924(1445007262)#librina.logs (DBG): New log level: INFO
    18924(1445007262)#librina.nl-manager (INFO): Netlink socket connected to local port 18924 

If everything went ok, you should see the log statements. Now, at the customer border router open a rina-echo-time client, which will be sending 10.000 SDUs of 1400 bytes and maximum speeds, and compute some statistics from the replies.

    cd <stack installation path>/bin
    ./rina-echo-time -w 0 -c 10000 -s 1400
    4063(1445007376)#librina.logs (DBG): New log level: INFO
    4063(1445007376)#librina.nl-manager (INFO): Netlink socket connected to local port 4063 
    Flow allocation time = 8.332 ms
    SDU size = 1400, seq = 0, RTT = 1.2622 ms
    SDU size = 1400, seq = 1, RTT = 2.5178 ms
    SDU size = 1400, seq = 2, RTT = 2.1021 ms
    SDU size = 1400, seq = 3, RTT = 1.6331 ms
    SDU size = 1400, seq = 4, RTT = 1.5633 ms
    SDU size = 1400, seq = 5, RTT = 3.3219 ms
                       ...
    SDU size = 1400, seq = 9996, RTT = 0.53697 ms
    SDU size = 1400, seq = 9997, RTT = 0.43168 ms 
    SDU size = 1400, seq = 9998, RTT = 0.48405 ms
    SDU size = 1400, seq = 9999, RTT = 0.52331 ms
    SDUs sent: 10000; SDUs received: 10000; 0% SDU loss
    Minimum RTT: 0.3724 ms; Maximum RTT: 4.3496 ms; Average RTT:0.55281 ms; Standard deviation: 0.27377 ms

### rina-tgen
Open a rina-tgen server at the customer router

    cd <rina-tgen installation path>/bin
    ./rina-tgen -l
    22845(1445007650)#librina.logs (DBG): New log level: INFO
    22845(1445007650)#librina.nl-manager (INFO): Netlink socket connected to local port 22845  

If everything went ok, you should see the log statements. Now, at the provider border router 2 open a rina-tgen client, which will be sending SDUs of 1400 bytes for 20 seconds at maximum speed (the speed that can be handled by the DIF).

    cd <rina-tgen installation path>/bin
    ./rina-tgen --duration 20 -s 1400
    8008(1445007768)#librina.logs (DBG): New log level: INFO
    8008(1445007768)#librina.nl-manager (INFO): Netlink socket connected to local port 8008 
    8008(1445007768)#traffic-generator (INFO): starting test
          (after 20 seconds)
    25131(1445007897)#traffic-generator (INFO): sent statistics:    292605 SDUs,    409647000 bytes in  19999663 us, 163.8616 Mb/s

The server has produced the following logs

    22845(1445007768)#traffic-generator (INFO): New flow allocated [port-id = 40]
    22845(1445007768)#traffic-generator (INFO): Starting test from client traffic.generator.client-1 on port-id 40
    22845(1445007768)#traffic-generator (INFO): Duration: 20 s, count: 0 sdus, sdu size: 1400 bytes, reporting interval: 1000 ms
    22845(1445007769)#traffic-generator (INFO): Port   40:       332 SDUs (      464800 bytes) in      1516904 us =>  218.8668 p/s,    2.4513 Mb/s
    22845(1445007770)#traffic-generator (INFO): Port   40:       488 SDUs (      683200 bytes) in      1140225 us =>  427.9857 p/s,    4.7934 Mb/s
    22845(1445007771)#traffic-generator (INFO): Port   40:       910 SDUs (     1274000 bytes) in      1096334 us =>  830.0390 p/s,    9.2964 Mb/s
    22845(1445007772)#traffic-generator (INFO): Port   40:       183 SDUs (      256200 bytes) in      1000202 us =>  182.9630 p/s,    2.0492 Mb/s
    22845(1445007773)#traffic-generator (INFO): Port   40:       738 SDUs (     1033200 bytes) in      1240283 us =>  595.0255 p/s,    6.6643 Mb/s
    22845(1445007774)#traffic-generator (INFO): Port   40:       259 SDUs (      362600 bytes) in      1148250 us =>  225.5606 p/s,    2.5263 Mb/s
    22845(1445007775)#traffic-generator (INFO): Port   40:       184 SDUs (      257600 bytes) in      1044257 us =>  176.2018 p/s,    1.9735 Mb/s
    22845(1445007776)#traffic-generator (INFO): Port   40:      1301 SDUs (     1821400 bytes) in      1020195 us => 1275.2464 p/s,   14.2828 Mb/s
    22845(1445007777)#traffic-generator (INFO): Port   40:       724 SDUs (     1013600 bytes) in      1260261 us =>  574.4842 p/s,    6.4342 Mb/s
    22845(1445007778)#traffic-generator (INFO): Port   40:       816 SDUs (     1142400 bytes) in      1200207 us =>  679.8827 p/s,    7.6147 Mb/s
    22845(1445007779)#traffic-generator (INFO): Port   40:       247 SDUs (      345800 bytes) in      1112441 us =>  222.0342 p/s,    2.4868 Mb/s
    22845(1445007780)#traffic-generator (INFO): Port   40:       518 SDUs (      725200 bytes) in      1040376 us =>  497.8969 p/s,    5.5764 Mb/s
    22845(1445007781)#traffic-generator (INFO): Port   40:       624 SDUs (      873600 bytes) in      1276657 us =>  488.7765 p/s,    5.4743 Mb/s
    22845(1445007782)#traffic-generator (INFO): Port   40:       814 SDUs (     1139600 bytes) in      1212772 us =>  671.1896 p/s,    7.5173 Mb/s
    22845(1445007783)#traffic-generator (INFO): Port   40:       173 SDUs (      242200 bytes) in      1120774 us =>  154.3576 p/s,    1.7288 Mb/s
    22845(1445007784)#traffic-generator (INFO): Port   40:       352 SDUs (      492800 bytes) in      1036321 us =>  339.6631 p/s,    3.8042 Mb/s
    22845(1445007785)#traffic-generator (INFO): Port   40:       641 SDUs (      897400 bytes) in      1276200 us =>  502.2724 p/s,    5.6255 Mb/s
    22845(1445007786)#traffic-generator (INFO): Port   40:      1907 SDUs (     2669800 bytes) in      1288169 us => 1480.3958 p/s,   16.5804 Mb/s
    22845(1445007787)#traffic-generator (INFO): Port   40:       326 SDUs (      456400 bytes) in      1200267 us =>  271.6062 p/s,    3.0420 Mb/s
    22845(1445007788)#traffic-generator (INFO): Port   40:       604 SDUs (      845600 bytes) in      1136288 us =>  531.5554 p/s,    5.9534 Mb/s
    22845(1445007788)#traffic-generator (INFO): Port   40:     12141 SDUs,     16997400 bytes in     20136 ms, 6.7530 Mb/s
    22845(1445007788)#traffic-generator (INFO): Flow torn down remotely [port-id = 40]

