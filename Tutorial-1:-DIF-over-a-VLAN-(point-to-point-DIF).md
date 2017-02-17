## Introduction

This tutorial explains how to configure IRATI to instantiate a normal DIF spanning two machines (systems) interconnected by a VLAN, as illustrated in Figure 1.

![Tutorial 1 scenario](https://github.com/IRATI/stack/wiki/images/irati-tutorial1-scenario.png)

## Configuration of System 1
Assumptions: IRATI has been successfully installed in the system as explained in [How to install the IRATI stack.](https://github.com/IRATI/stack/wiki/Getting-Started#how-to-install-the-irati-stack) The software is assumed to have been installed in `$INSTALLATION_PATH`.

### Configuring the VLAN
In order to configure the VLAN, type the following command

    ip link add link eth1 name eth1.100 type vlan id 100
    ip link set dev eth1 up
    ip link set dev eth1.100 up

_**NOTE**: If you are installing IRATI in a VirtualBox VM, please do not use the Intel PRO/1000 net card adaptor since it strips the VLAN tags._

### Loading the RINA kernel modules
For this simple experiment we will use the _shim DIF over 802.1q_ and the _normal DIF_, therefore we need to load the modules that provide kernel support for these functionalities.

    modprobe shim-eth-vlan
    modprobe rina-default-plugin
    modprobe normal-ipcp

### Configuration files
Copy the following files to the `$INSTALLATION_PATH`/etc folder (ipcm.conf file assumes INSTALLATION_PATH=/usr/local/irati)

* [IPCM config file](https://github.com/IRATI/stack/wiki/configurations/tutorial1/system1/ipcm.conf)
* [DIF (shim) 100 template](https://github.com/IRATI/stack/wiki/configurations/tutorial1/system1/shimeth.system1.100.dif)
* [Default DIF template](https://github.com/IRATI/stack/wiki/configurations/tutorial1/system1/normal.dif)

### Instantiating the IPC Manager
Once the configuration file has the adequate contents, we can start the IPC Manager Daemon, which will trigger the creation of the two IPC Processes and assignment to its respective DIF as specified in the configuration file. To do so, we have to enter the following command in the `$INSTALLATION_PATH/bin` folder.

    ./ipcm -c ../etc/ipcm.conf

If everything went well you should be able to open a telnet session to the IPC Manager console like this:

    telnet localhost 32766

And once inside, type the `list-ipcps` command, the following output should be shown:

    IPCM >>> list-ipcps
    Current IPC processes:
        1: test-eth-vlan:1::
        2: test1.IRATI:1::

You can obtain more information about a **NORMAL** IPC Process by using the `query-rib` command (not supported by shim IPC Processes yet).

    IPCM >>> query-rib 2
    Name: /daf/management/enrollment; Class: enrollment information; Instance: 2
    Value: -

    Name: /daf/management/naming/address; Class: address; Instance: 4
    Value: Address: 0

    Name: /daf/management/naming/whatevercastnames; Class: whatname set; Instance: 8
    Value: -

    Name: /daf/management/neighbors; Class: neighbor set; Instance: 1
    Value: -

    Name: /daf/management/operationalStatus; Class: operationstatus; Instance: 3
    Value: Assigned to DIF

    Name: /dif/ipc/datatransfer/constants; Class: datatransfercons; Instance: 11
    Value: Address length (bytes): 2; CEP-id length (bytes): 2; Length length (bytes): 2
    Port-id length (bytes): 2; Qos-id length (bytes): 2; Seq number length(bytes): 4
    Max PDU lifetime: 30; Max PDU size: 10000; Integrity?: 0; Initialized?: 1

    Name: /dif/management/flowallocator/directoryforwardingtableentries; Class: directoryforwardingtableentry set;       Instance: 7
    Value: -

    Name: /dif/management/flowallocator/qoscubes; Class: qoscube set; Instance: 10
    Value: -

    Name: /dif/management/flowallocator/qoscubes/reliablewithflowcontrol; Class: qoscube; Instance: 13
    Value: Name: /dif/management/flowallocator/qoscubes/reliablewithflowcontrol; Id: 2; Jitter: 0; Delay: 0
    In oder delivery: 0; Partial delivery allowed: 0
    Max allowed gap between SDUs: -1; Undetected bit error rate: 0
    Average bandwidth (bytes/s): 0; Average SDU bandwidth (bytes/s): 0
    Peak bandwidth duration (ms): 0; Peak SDU bandwidth duration (ms): 0
    EFCP policies: Sder time inactivity policy (name/version): /; Rcvr time inactivity policy (name/version): /
    DTCP present: 1; Initial A-timer: 300; Seq. num roll. threshold: 0; Initial seq. num policy (name/version): /
    ; Partial delivery: 0; In order delivery: 0; Max allowed SDU gap: 0
    DTCP Configuration: Flow control? 1; Retx control? 1; Lost control PDU policy (name/version): /
    RTT estimator policy (name/version): /
    Retx control config: Max time to retry the transmission of a PDU (R)0; Max number of retx attempts: 5; Initial     retx time: 700
    ; Rtx timer expiry policy (name/version): /
    Sender ACK policy (name/version): /; Receiving ACK list policy (name/version): /
    Reciver ACK policy (name/version): /; Sending ACK list policy (name/version): /
    Reciver Control ACK policy (name/version): /
    Flow control config: Sent bytes threshold: 0; Sent bytes percent threshold: 0; Sent buffers threshold: 0
    Received bytes threshold: 0; Received bytes percent threshold: 0; Received buffers threshold: 0
    Closed window policy (name/version): /; Flow control overrun policy (name/version): /
    Reconcile flow control policy (name/version): /; Window based? 1; Rate based? 0
    Receiving flow control policy (name/version): /
    Window based flow control config: Max closed window queue length: 200; Initial credit (PDUs): 50
    Receiver flow control policy (name/version): /; Transmission control policy (name/version): /

    Name: /dif/management/pduforwardingtable/linkstate/flowstateobjectgroup; Class: flowstateobject set; Instance: 12
    Value: -

    Name: /dif/resourceallocation/flowallocator/flows; Class: flow set; Instance: 9
    Value: -

    Name: /dif/resourceallocation/nminusoneflowmanager/difregistrations; Class: DIF registration set; Instance: 5
    Value: -

    Name: /dif/resourceallocation/nminusoneflowmanager/difregistrations/100; Class: DIF registration; Instance: 15
    Value: N-1 DIF name: 100

    Name: /dif/resourceallocation/nminusoneflowmanager/nminusoneflows; Class: nminusone flow set; Instance: 6
    Value: -

    Name: /difmanagement/watchdog; Class: watchdog timer; Instance: 14
    Value: -

By examining this information we can look at the naming and addressing properties of the IPC Process, the configuration of the DIF policies, its neighbors, the registrations to N-1 DIFs, the N-1 Flows it currently relies on, the N-flows it provides to applications, etc. You can exit the IPC Manager console via the ´exit´ or ´quit´ commands.

## Configuration of System 2
The configuration of system 2 is dual to the system 1 configuration, with only a minimal change in the IPC Manager configuration file:

    "ipcProcessesToCreate" : [ {
      "type" : "shim-eth-vlan",
      "apName" : "test-eth-vlan",
      "apInstance" : "1",
      "difName" : "100"
     }, {
      "type" : "normal-ipc",
      "apName" : "test2.IRATI",
      "apInstance" : "1",
      "difName" : "normal.DIF",
      "difsToRegisterAt" : ["100"]
     } ],

The name of the normal IPC Process to create is **test2.IRATI** instead of **test1.IRATI**.

## Enrollment of IPC Processes in the normal DIF
Now we have two IPC Processes in two systems that belong to the _normal DIF_ but they don't know about the existence of each other. In order to so, we have to trigger the _enrollment_ procedure, which will make both IPC Processes to discover each other and to become neighbours in the _normal DIF_. We will trigger the enrollment procedure via the IPC Manager console of System 1 (could also be done from System 2 with a dual procedure). 

    telnet localhost 32766

The usage of the ´enroll-to-dif´ command is the following: ´USAGE: enroll-to-dif <ipcp-id> <dif-name> <supporting-dif-name> <neighbor-process-name><neighbor-process-instance>´. For our case:

    IPCM >>> enroll-to-dif 2 normal.DIF 100 test2.IRATI 1
    DIF enrollment succesfully completed

If we know query the RIB of the normal IPC Processes we will see three differences: i) there is a new neighbor; ii) there is a new supporting N-1 flow; iii) there are two entries in the "Flow state database" used by the routing algorithm to compute the shortest path.

    Name: /daf/management/neighbors/test2.IRATI; Class: neighbor; Instance: 17
    Value: Name: test2.IRATI-1--; Address: 17; Enrolled: 1
    ; Supporting DIF Name: 100; Underlying port-id: 1; Number of enroll. attempts: 0

    Name: /dif/resourceallocation/nminusoneflowmanager/nminusoneflows/1; Class: nminusone flow; Instance: 16
    Value: Local app name: test1.IRATI-1--Remote app name: test2.IRATI-1--
    N-1 DIF name: 100; port-id: 1
    Flow characteristics: Jitter: 0; Delay: 0
    In oder delivery: 0; Partial delivery allowed: 1
    Max allowed gap between SDUs: -1; Undetected bit error rate: 0
    Average bandwidth (bytes/s): 0; Average SDU bandwidth (bytes/s): 0
    Peak bandwidth duration (ms): 0; Peak SDU bandwidth duration (ms): 0

    Name: /dif/management/pduforwardingtable/linkstate/flowstateobjectgroup/16-17; Class: flowstateobject; Instance: 18
    Value: -

    Name: /dif/management/pduforwardingtable/linkstate/flowstateobjectgroup/17-16; Class: flowstateobject; Instance: 19
    Value: -

## Running the rina-echo-time application in 'ping' mode
We will now use the rina-echo-time application in 'ping' mode to test a flow over the normal DIF. This application consists in two types of processes: servers and clients. In the 'ping' mode, the client sends a configurable number of packets (SDUs) at a configurable rate to the server, which echoes them back. The client reports the latency it perceives.

### Running the rina-echo-time server
In System 2, go to the `$INSTALLATION_PATH/bin` folder and type:

    ./rina-echo-time -l

Now the server application has registered to the normal DIF. You can see it has done so by inspecting the RIB of the IPC Process _test2.IRATI_ in System 2 via the IPC Manager console, the following new entry should appear:

    Name: /dif/management/flowallocator/directoryforwardingtableentries/rina.apps.echotime.server-1--; Class: directoryforwardingtableentry; Instance: 20
    Value: App name: rina.apps.echotime.server-1--; Address: 17; Timestamp: 0

Note that the IPC Process _test2.IRATI_ has disseminated the registration of this application through the DIF, therefore the RIB of _test1.IRATI_ will also contain this entry.

### Running the rina-echo-time client
In System 1, go to the `$INSTALLATION_PATH/bin` folder and type:

    ./rina-echo-time -c 100

If the command is successful, you will see the following output:

    Flow allocation time = 147ms 
    SDU size = 20, seq = 0, RTT = 17ms
    SDU size = 20, seq = 1, RTT = 4605us
    SDU size = 20, seq = 2, RTT = 2724us
    SDU size = 20, seq = 3, RTT = 33ms
    SDU size = 20, seq = 4, RTT = 1682us
    SDU size = 20, seq = 5, RTT = 4270us
    SDU size = 20, seq = 6, RTT = 13ms
    SDU size = 20, seq = 7, RTT = 2721us
    SDU size = 20, seq = 8, RTT = 5776us
    SDU size = 20, seq = 9, RTT = 3319us
    SDU size = 20, seq = 10, RTT = 1637us
    SDU size = 20, seq = 11, RTT = 37ms
    SDU size = 20, seq = 12, RTT = 1950us
    SDU size = 20, seq = 13, RTT = 1631us
    ...

If you inspect the RIB of any of the two IPC Processes, you will be able to see a new entry describing the flow supported by the _normal DIF_.

    Name: /dif/resourceallocation/flowallocator/flows/16-2; Class: flow; Instance: 21
    Value: * State: 2
    * Is this IPC Process the requestor of the flow? 1
    * Max create flow retries: 1
    * Hop count: 3
    * Source AP Naming Info: rina.apps.echotime.client:1::
    * Source address: 16
    * Source port id: 2
    * Destination AP Naming Info: rina.apps.echotime.server:1::res: 
    Destination port id: 
    * Connection ids of the connection supporting this flow: +
    Src CEP-id 0; Dest CEP-id 0; Qos-id 1
    * Index of the current active connection for this flow: 0
