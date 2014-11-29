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
The _IPCProcessesToCreate_ section has the following contents.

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

The  