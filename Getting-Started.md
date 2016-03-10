# How to install IRATI
IRATI should run on all GNU/Linux OS platforms, if it does not, please file a [bug report](https://github.com/IRATI/stack/issues/new).

## How to install IRATI in Debian/Linux 7.0 (wheezy)
For the kernel parts, the following packages are required:
* kernel-package
* libncurses5-dev (needed for `make menuconfig`)

For the user-space parts, the following packages from the default repository are required:
* autoconf
* automake
* libtool
* pkg-config
* git
* g++
* openjdk-6-jdk
* maven
* libssl-dev

Required packages from the testing repository:
* Add the testing repository
   * Add `deb http://ftp.de.debian.org/debian jessie main` in /etc/apt/sources.list
   * Run `apt-get update`
* protobuf-compiler, libprotobuf-dev (version >= 2.5.0 required)
* libnl-genl-3-dev and libnl-3-dev (version >= 3.2.14 required):

Required packages to be build from source:
* SWIG (version >= 2.0.8 required, 2.0.12 is known to be working fine)
   * From http://swig.org 
   * Depending on your intended setup, libpcre3-dev might be required. If you don’t want its support, just configure SWIG without it by passing the –without-pcre option to its configure script.

To use the shim-eth-vlan module you also need to install the ‘vlan’ package.

To install IRATI, start by cloning the repository 
    `git clone https://github.com/IRATI/stack.git`

Now make sure you have the latest tags of the repository by typing
    `git pull --tags`

Then run `make menuconfig` in the [linux directory](https://github.com/IRATI/stack/tree/master/linux). The IRATI parts can be found at:

* Networking support
   * RINA support 

To get a functioning stack, at least the ‘Default Personality Support’ has to be built as a module, and one or more IPC processes as well. If you are using the shim Ethernet IPC process, it is also required to build the RFC-826 ARP compliant implementation and the RINA ARP implementation. In order to fully be able to use IRATI, we advise to also build the normal IPC process.

To install both the kernel and userspace, you can use the `install-from-scratch` script. The script takes one parameter, the location where to install the user-space parts; if left empty, they will be installed in the root of the filesystem. Installation will take a while, since a Linux kernel has to be compiled and the user-space parts have to be installed as well. After IRATI has been installed, reboot the machine. You can use `uname -a` to check if the new kernel was loaded, and you can browse to the folder where you installed the user-space parts to verify they are there.

Alternatively, you can install the kernel manually. To compile and install the kernel (and its headers), do the following:

* `make headers_install`
* `make bzImage modules`
* `make modules_install install`

Afterwards, run the `install-user-from-scratch` script to install the user-space parts.

# Running IRATI
First the appropriate kernel space components have to be modprobed. If you want to use a normal IPC process use:

`modprobe normal-ipcp`

Currently, there are 4 shim IPC processes available in IRATI:

* The shim IPC process for 802.1Q (VLANs), which requires a virtual interface to be created on a VLAN before being inserted as a Linux kernel module. The VLAN id is a synonym for the DIF name.
_**NOTE**: If you are installing IRATI in a VirtualBox VM, please do not use the Intel PRO/1000 net card adaptor since it strips the VLAN tags._
* The shim IPC process for TCP/UDP.
* The shim dummy IPC process, which should be used only for debugging purposes. It acts as a local loopback DIF. The normal IPC process should also support this kind of behaviour, but it is currently not yet supported.
* The shim IPC process for Hypervisors, which supports communication between a virtual machine and its host.

Each one can be loaded with the correct command:

* `modprobe shim-eth-vlan`
* `modprobe shim-tcp-udp`
* `modprobe shim-dummy`
* `modprobe shim-hv`

_**NOTE**: Please notice that before loading the `shim-eth-vlan` module, the VLAN interface must be created and up._

Next, the IPC Manager (IPCM) has to be started in userspace, which is the local management agent. The IPCM needs some configuration information.

## Configuring IRATI via the IPC Manager
There are two ways of configuring the IPC Manager, either by using a configuration file, which is written in JSON, or by telnetting to a console after the IPCM has started. The configuration file has to be ready before instantiating the IPC Manager. To run the IPC Manager Daemon go to the `INSTALLATION_PATH/bin` folder and type:

`ipcm -c ../etc/ipcmanager.conf`

### The JSON configuration files

#### Main configuration file (ipcmanager.conf)
The main configuration file is located in your `INSTALLATION_PATH/etc/ipcmanager.conf`. It contains instructions to optionally instantiate and configure a number of IPC Processes when the IPC Manager Daemon starts its execution.

**Local configuration**. The first part of the configuration file contains the settings for IRATI, such as the port the telnet console will be listening on or the paths where to search for user-space or kernel plugins

    "localConfiguration" : {
        "installationPath" : "/usr/local/irati/bin",
        "libraryPath" : "/usr/local/irati/lib",
        "logPath" : "/usr/local/irati/var/log",
        "consolePort" : 32766,
        "pluginsPaths" : ["/usr/local/irati/lib/rinad/ipcp", "/lib/modules/4.1.16/extra/"]
    },

**IPC Processes to create**. The next section specifies which IPC processes should be created. It requires for each IPC process the type, which can be either a normal IPC process, or a certain shim IPC process. Here, the shim
IPC process is always the shim IPC process for 802.1Q. The names of the IPC process and the DIF then have to be specified. The name of the DIF the IPC process should register with is also supplied. Enrollment however, will have to be done manually from the telnet console.

    "ipcProcessesToCreate": [
        {
            "apName": "test-eth",
            "apInstance": "1",
            "difName": "300"
        },
        {
            "apName": "test1.IRATI",
            "apInstance": "1",
            "difName": "normal.DIF",
            "difsToRegisterAt": [
                "300"
            ]
        }
    ],

**DIF Configurations**. This only specifies what DIFs to create, but it does not yet provide how the DIFs should be configured. Thats why there is a section called difConfigurations, which specifies what is the DIF template file for each of the DIF names in the main configuration file (the same template file can be used for multiple DIFs). DIF template files contain the actual configuration of the DIF, including its policies.

    "difConfigurations" : [ {
        "name" : "300",
        "template" : "shim-eth-vlan.dif"
    }, {
        "name" : "normal.DIF",
        "template" : "default.dif"
    } ]

#### Application to DIF mappings (da.map)
The da.map file contains the preferences for which DIFs should be used to register and to allocate flows to/from specific applications. If no mapping is provided by a certain application, it will try to randomly select a _normal DIF_ first; if there is non available a _shim DIF_ and if there is none it will fail. The contents of the da.map file can be modified while the IPC Manager Daemon is running.

    "applicationToDIFMappings": [
        {
            "encodedAppName": "rina.apps.echotime.server-1--",
            "difName": "test1.IRATI"
        },
        {
            "encodedAppName": "rina.apps.echotime.client-1--",
            "difName": "test2.IRATI"
        },
        {
            "encodedAppName": "rina.apps.echotime-2--",
            "difName": "fantastic.DIF"
        },
        {
            "encodedAppName": "rina.apps.echotime.client-2--",
            "difName": "fantastic.DIF"
        }
    ],

#### One or more DIF template configuration files (*.dif)

    "difConfigurations": [
        {
            "difName": "300",
            "difType": "shim-eth-vlan",
            "configParameters": {
                "interface-name": "eth1"
            }
        },
        {
            "difName": "normal.DIF",
            "difType": "normal-ipc",
            "dataTransferConstants": {
                "addressLength": 2,
                "cepIdLength": 2,
                "lengthLength": 2,
                "portIdLength": 2,
                "qosIdLength": 2,
                "sequenceNumberLength": 4,
                "maxPduSize": 10000,
                "maxPduLifetime": 30
            },
            "qosCubes": [
                {
                    "name": "reliable",
                    "id": 1,
                    "partialDelivery": false,
                    "orderedDelivery": true
                },
                {
                    "name": "unreliable",
                    "id": 2,
                    "partialDelivery": true,
                    "orderedDelivery": false
                }
            ],
            "knownIPCProcessAddresses": [
                {
                    "apName": "test1.IRATI",
                    "apInstance": "1",
                    "address": 16
                },
                {
                    "apName": "test2.IRATI",
                    "apInstance": "1",
                    "address": 17
                }
            ],
            "addressPrefixes": [
                {
                    "addressPrefix": 0,
                    "organization": "N.Bourbaki"
                },
                {
                    "addressPrefix": 16,
                    "organization": "IRATI"
                }
            ],
            "pdufTableGeneratorConfiguration": {
                "pduFtGeneratorPolicy": {
                    "name": "LinkState",
                    "version": "0"
                },
                "linkStateRoutingConfiguration": {
                    "objectMaximumAge": 10000,
                    "waitUntilReadCDAP": 5001,
                    "waitUntilError": 5001,
                    "waitUntilPDUFTComputation": 103,
                    "waitUntilFSODBPropagation": 101,
                    "waitUntilAgeIncrement": 997,
                    "routingAlgorithm": "Dijkstra"
                }
            }
        }
    ]

For an example of different JSON configuration files, you can take a look in [tests/conf](https://github.com/IRATI/stack/tree/master/tests/conf).

### The telnet console
A different way is to use the telnet console, which allows the same flexibility in configuring. After starting the IPC Manager Daemon, type

    telnet localhost <port number specified in JSON config, deafult is 32766>

Type `help` to get an overview of all available commands:

* **help**: Show the list of available commands or the usage of a specific command.
* **exit or quit**: Exit the console.
* **create-ipcp**: Create a new IPC process.
* **destroy-ipcp**: Destroy an existing IPC process.
* **list-ipcps**: List the existing IPC processes with associated information.
* **list-ipcp-types**: List the IPC process types currently available in the system.
* **assign-to-dif**: Assign an IPC process to a DIF.
* **register-at-dif**: Register an IPC process within a DIF. 
* **unregister-from-dif**: Unregister an IPC process from a DIF.
* **enroll-to-dif**: Enroll an IPC process to a DIF.
* **query-rib**. Display the information of the objects present at RIB of an IPC Processs.

Now applications can be run that use the IPC API. Look at the [Tutorials](https://github.com/IRATI/stack/wiki/Tutorials) section for some step-by-step examples on how to use the _rina-echo-time_ test application to experiment with IRATI.