## Introduction
This tutorial explains how to configure IRATI to instantiate a normal DIF spanning three machines (systems) interconnected by two VLANs, as illustrated in Figure 1.

![Tutorial 2 scenario](https://github.com/IRATI/stack/wiki/images/irati-tutorial2-scenario.png)

## Configuration of System 1
Configuration of System 1 is exactly the same as [here](https://github.com/IRATI/stack/wiki/Tutorial-1:-DIF-over-a-VLAN-(point-to-point-DIF)#configuration-of-system-1).

## Configuration of System 2
Configuration of System 2 is the same as of System 1, except for the following changes.

### VLAN configuration

    ip link add link eth1 name eth1.100 type vlan id 100
    ip link add link eth2 name eth2.101 type vlan id 101

### IPC Manager configuration
The _ipcProcessesToCreate_ section has the following contents.

    "ipcProcessesToCreate" : [ {
      "type" : "shim-eth-vlan",
      "apName" : "test-eth-vlan",
      "apInstance" : "1",
      "difName" : "100"
     }, {
      "type" : "shim-eth-vlan",
      "apName" : "test-eth-vlan2",
      "apInstance" : "1",
      "difName" : "101"
     }, {
      "type" : "normal-ipc",
      "apName" : "test2.IRATI",
      "apInstance" : "1",
      "difName" : "normal.DIF",
      "difsToRegisterAt" : ["100", "101"]
     } ],

The following DIF configuration has to be added in the _difConfigurations_ section.

    "difName" : "101",
    "difType" : "shim-eth-vlan",
    "configParameters" : {
       "interface-name" : "eth2"
     }

The _knownIPCProcessAddresses_ section needs to be expanded with the address mapping for _test3.IRATI_.

    "knownIPCProcessAddresses" : [ {
    	 "apName" : "test1.IRATI",
    	 "apInstance" : "1",
    	 "address" : 16
  	  }, {
    	 "apName" : "test2.IRATI",
    	 "apInstance" : "1",
    	 "address" : 17
  	  }, {
    	 "apName" : "test3.IRATI",
    	 "apInstance" : "1",
    	 "address" : 18
  	} ],  

## Configuration of System 3
Configuration of System 3 is the same as of System 1, except for the following changes.

### VLAN configuration

    ip link add link eth1 name eth1.101 type vlan id 101

### IPC Manager configuration
The _ipcProcessesToCreate_ section has the following contents.

    "ipcProcessesToCreate" : [ {
      "type" : "shim-eth-vlan",
      "apName" : "test-eth-vlan",
      "apInstance" : "1",
      "difName" : "101"
     }, {
      "type" : "normal-ipc",
      "apName" : "test3.IRATI",
      "apInstance" : "1",
      "difName" : "normal.DIF",
      "difsToRegisterAt" : ["101"]
     } ],

The shim DIF configuration in the _difConfigurations_ section is the following.

    "difName" : "101",
    "difType" : "shim-eth-vlan",
    "configParameters" : {
       "interface-name" : "eth1"
     }

The _knownIPCProcessAddresses_ section needs to have the following contents.

    "knownIPCProcessAddresses" : [ {
    	 "apName" : "test2.IRATI",
    	 "apInstance" : "1",
    	 "address" : 17
  	  }, {
    	 "apName" : "test3.IRATI",
    	 "apInstance" : "1",
    	 "address" : 18
  	} ], 

## Enrollment of IPC Processes in the normal DIF
Log in the IPC Manager console of System 1 and enter the following commands:

    telnet localhost 32766
    IPCM >>> enroll-to-dif 2 normal.DIF 100 test2.IRATI 1
    DIF enrollment succesfully completed

Log in the IPC Manager console of System 3 and enter the following commands:

    telnet localhost 32766
    IPCM >>> enroll-to-dif 2 normal.DIF 101 test2.IRATI 1
    DIF enrollment succesfully completed

Now test1.IRATI can reach test3.IRATI via IPC Process test2.IRATI. If we check the RIB of IPC Process test2.IRATI we'll see that it has two neighbors and two N-1 flows over the different N-1 shim DIFS (100 and 110).

    ...

    Name: /daf/management/neighbors/test1.IRATI; Class: neighbor; Instance: 19
    Value: Name: test1.IRATI-1-Management-; Address: 16; Enrolled: 1
    ; Supporting DIF Name: 100; Underlying port-id: 1; Number of enroll. attempts: 0

    Name: /daf/management/neighbors/test3.IRATI; Class: neighbor; Instance: 23
    Value: Name: test3.IRATI-1-Management-; Address: 18; Enrolled: 1
    ; Supporting DIF Name: 110; Underlying port-id: 2; Number of enroll. attempts: 0
 
    ...

    Name: /dif/resourceallocation/nminusoneflowmanager/nminusoneflows/1; Class: nminusone flow; Instance: 18
    Value: Local app name: test2.IRATI-1--Remote app name: test1.IRATI-1--
    N-1 DIF name: 100; port-id: 1
    Flow characteristics: Jitter: 0; Delay: 0
    In oder delivery: 0; Partial delivery allowed: 1
    Max allowed gap between SDUs: -1; Undetected bit error rate: 0
    Average bandwidth (bytes/s): 0; Average SDU bandwidth (bytes/s): 0
    Peak bandwidth duration (ms): 0; Peak SDU bandwidth duration (ms): 0

    Name: /dif/resourceallocation/nminusoneflowmanager/nminusoneflows/2; Class: nminusone flow; Instance: 22
    Value: Local app name: test2.IRATI-1--Remote app name: test3.IRATI-1--
    N-1 DIF name: 110; port-id: 2
    Flow characteristics: Jitter: 0; Delay: 0
    In oder delivery: 0; Partial delivery allowed: 1
    Max allowed gap between SDUs: -1; Undetected bit error rate: 0
    Average bandwidth (bytes/s): 0; Average SDU bandwidth (bytes/s): 0
    Peak bandwidth duration (ms): 0; Peak SDU bandwidth duration (ms): 0

