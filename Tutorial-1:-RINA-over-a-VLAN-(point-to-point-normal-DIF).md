## Introduction

This tutorial explains how to configure the IRATI stack to instantiate a normal DIF spanning two machines (systems) interconnected by a VLAN, as illustrated in Figure 1.

![Tutorial 1 scenario](https://github.com/IRATI/stack/wiki/images/irati-tutorial1-scenario.png)

## Configuration of System 1
Assumptions: the IRATI prototype has been successfully installed in the system as explained in [How to install the IRATI stack.](https://github.com/IRATI/stack/wiki/Getting-Started#how-to-install-the-irati-stack) The software is assumed to have been installed in `$INSTALLATION_PATH`.

### Configuring the VLAN
In order to configure the VLAN, we will first load the _8021q_ kernel module to add VLAN support to the machine.

    modprobe 8021q

After that we will create _VLAN 100_ and assign it to the _eth1_ interface.

    ifconfig eth1 up
    vconfig add eth1 100
    ifconfig eth1.100 up

### Loading the RINA kernel modules
For this simple experiment we will use the _shim DIF over 802.1q_ and the _normal DIF_, therefore we need to load the modules that provide kernel support for these functionalities.

    modprobe shim-eth-vlan
    modprobe normal-ipcp

### Editing the configuration file
The IPC Manager configuration file is located at `$INSTALLATION_PATH/etc/ipcmanager.conf`. Edit the file with your preferred editor and look for the section _ipcProcessesToCreate_.

    "ipcProcessesToCreate" : [ {
      "type" : "shim-eth-vlan",
      "apName" : "test-eth-vlan",
      "apInstance" : "1",
      "difName" : "100"
     }, {
      "type" : "normal-ipc",
      "apName" : "test1.IRATI",
      "apInstance" : "1",
      "difName" : "normal.DIF",
      "difsToRegisterAt" : ["100"]
     } ],

Here we have instructed the configuration file to create two IPC Processes:
* The first one of type _shim-eth-vlan_, to be assigned to the DIF _100_.
* The second one of type _normal_ipc_, named "test1.IRATI", to be asssigned to the DIF _normal.DIF_ and to be registered at the DIF _100_.

Now we have to define the configuration of these two DIFs, so that the IPC Processes can be properly assigned to them. To do so, you have to look for the section _difConfigurations_. Let's look first at the configuration of the DIF _100_.

    "difName" : "100",
    "difType" : "shim-eth-vlan",
    "configParameters" : {
       "interface-name" : "eth1"
     }

The only configuration parameter required by this DIF is the _interface-name_ where the VLAN _100_ has **already** been configured (_eth1_ in this case). Now let's take a look at the configuration of the _normal.DIF_, which is more complex. Since it is very long, we will look at it step by step, starting with the _dataTransferConstants_ section.

    "difName" : "normal.DIF",
    "difType" : "normal-ipc",
    "dataTransferConstants" : {
    	"addressLength" : 2,
    	"cepIdLength" : 2,
    	"lengthLength" : 2,
    	"portIdLength" : 2,
    	"qosIdLength" : 2,
    	"sequenceNumberLength" : 4,
    	"maxPduSize" : 10000,
    	"maxPduLifetime" : 30
    },

This section is used to configure the constants of the Error and Flow Control Protocol used in the DIF, like the length of the fields in the PCI of DTP PDUs (address, cepId, length, qosId, sequence numbers) or some DIF constants like the maximum PDU Size or the Maximum PDU lifetime (currently not enforced by the IRATI implementation yet). Now let's go to the _qosCubes_ section:

    "qosCubes" : [ {
         "name" : "unreliablewithflowcontrol",
         "id" : 1, 
         "partialDelivery" : false,
         "orderedDelivery" : false,
         "efcpPolicies" : {
           "dtcpPresent" : true,
           "dtcpConfiguration" : {
             "rtxControl" : false,
             "flowControl" : true,
             "flowControlConfig" : {
               "rateBased" : false,
               "windowBased" : true,
               "windowBasedConfig" : {
                 "maxClosedWindowQueueLength" : 200,
                 "initialCredit" : 50
               }
             }
           }
         } 
       }, { 
     	 "name" : "reliablewithflowcontrol",
         "id" : 2, 
         "partialDelivery" : false,
         "orderedDelivery" : false,
         "efcpPolicies" : {
           "dtcpPresent" : true,
           "dtcpConfiguration" : {
             "rtxControl" : true,
             "rtxControlConfig" : {
               "dataRxmsNmax" : 5,
               "initialRtxTime" : 20
             },
             "flowControl" : true,
             "flowControlConfig" : {
               "rateBased" : false,
               "windowBased" : true,
               "windowBasedConfig" : {
                 "maxClosedWindowQueueLength" : 200,
                 "initialCredit" : 50
               }
             }
           }
         } 
     } ],

Each DIF can provide one or more QoS cubes that define the different classes of service a DIF can provide. When an application requests the allocation of a flow it provides a high-level specification of the characteristics the flow must honour. When the DIF receives the allocation request, it matches the application requirements against the QoS cubes the DIF supports. If there is one or more that can fulfill the request, the DIF chooses one of them, and uses the EFCP policies associated to that particular QoS cube in order to instantiate and configure the EFCP connection supporting the flow. 

In the above example there are two QoS cubes, labelled _unreliableWithFlowControl_ and _reliableWithFlowControl_ respectively. The first one doesn't ensure that data written to the flow will not be lost or arrive in order at the other end of the flow. It configures EFCP connections with _window-based flow control_. The second QoS cube supports reliable and in-order-delivery of data; to do so it needs to configure EFCP connections with _retransmission control_ (**NOTE: the retransmission control functionality is still being debugged and can produce errors**). We're ready to move to the section where the addressing of IPC Processes is configured: _knownIPCProcessAddresses_.

    "knownIPCProcessAddresses" : [ {
    	 "apName" : "test1.IRATI",
    	 "apInstance" : "1",
    	 "address" : 16
  	  }, {
    	 "apName" : "test2.IRATI",
    	 "apInstance" : "1",
    	 "address" : 17
  	} ],  

The IRATI stack only supports static address assignment, meaning that the IPC Process needs to be configured with the mapping of IPC Process Name to address for all the IPC Processes in the system (obviously this limits scalability of a DIF considerably and makes configuration cumbersome, we are working on more dynamic addressing policies within the [FP7 PRISTINE](http://ict-pristine.eu)). In the case of this tutorial only two entries are required: one for _test1.IRATI_ (assigned address 16) and another one for _test2.IRATI_ (assigned address 17). 

Finally, let's look at the _pduForwardingTableConfiguration_ section of the configuration file. This section is used to configure the routing policy that the DIF uses as input to generate the PDU Forwarding Table. IRATI currently supports a link-state based routing policy, described in [Deliverable D2.4.](http://irati.eu/wp-content/uploads/2012/07/IRATI-D2.4-bundle.zip).

    "pdufTableGeneratorConfiguration" : {
        "pduFtGeneratorPolicy" : {
          "name" : "LinkState",
          "version" : "0"
        },
        "linkStateRoutingConfiguration" : {
          "objectMaximumAge" : 10000,
          "waitUntilReadCDAP" : 5001,
          "waitUntilError" : 5001,
          "waitUntilPDUFTComputation" : 103,
          "waitUntilFSODBPropagation" : 101,
          "waitUntilAgeIncrement" : 997, 
          "routingAlgorithm" : "Dijkstra"
        }
     }

### Instantiating the IPC Manager
Once the configuration file has the adequate contents, we can start the IPC Manager Daemon, which will trigger the creation of the two IPC Processes and assignment to its respective DIF as specified in the configuration file. To do so, we have to enter the following command in the `$INSTALLATION_PATH/bin` folder.

    ipcm -c ../etc/ipcmanager.conf

If everything went well you should be able to open a telnet session to the IPC Manager console like this:

    telnet localhost 32766

And once inside, type the `list-ipcps` command, the following output should be shown:

    IPCM >>> list-ipcps
    Current IPC processes:
        1: test-eth-vlan:1::
        2: test1.IRATI:1::


