# Introduction
This tutorial will lead you in the usage and evaluation of performance isolation policies for multiple Tenants in Datacenters. This experiment make use of [iMinds testbed no.1](https://www.wall1.ilabt.iminds.be/), which allows users to deploy experiments in an isolated network on a real environment (not simulations). Once swapped-in, the experiment must be set up in order to run the IPCM and the bootstrapping configuration, which will ultimately create a DC-wide DIF. Policies will be introduced at this level, leaving the Tenant organization free to arrange their own network as desired.

![DC network](https://github.com/IRATI/stack/wiki/images/irati-tutorial5-dc-network.jpg)

![DC organization with multi tenancy](https://github.com/IRATI/stack/wiki/images/irati-tutorial5-dc-org.jpg)

# Pre-requisites
We assume that the machines swapped-in to be used in this scenario have a working pristine-1.5 IRATI stack already installed and tested as working. See the 'Getting started' tutorial for additional information on how to clone, setup, compile and install the stack on a Linux machine.

In addition of this, vWall allow you to create OS images of the whole machine, so experiments can be swapped-out and in without repeating every time the installation of the software on the Linux distribution. I personally advise to install the stack, test it to be sure that it works and then create a backup image that can be used on all the other nodes to bootstrap machines that are ready-to-use.

The use of such testbed is not mandatory, so you can use your own machines on your desk and still try such configuration. What is ultimately necessary is the possibility to login to such machine with SSH terminals.

# Scripting to accelerate the configuration
During the description of the experiment I will make use of scripts that have been built in order to simplify all the operations. Some of this scripts are vWall specific, since they interrogate such system to obtain the necessary information that are later use to craft the .dif files necessary to run the experiment. If you use a system which is different from Virtual Wall you will need to adjust such files by hand, and it will take some time to do. Some of this scripts are testbed-independent and can be used on whatever machine (if it has SSH access).

The scripts are organized in two group; one must be shipped on every node in order to provide a local support, while the other must reside on the controller machine, where you issue commands to all the nodes in the network under your control.

**Remote scripts**

To prepare the scripts which have to be copied on the remote nodes you must open and modify the various variable that you encounter at the begin of each file. Such variables allow to abstract over the folder where the scripts reside, where the user space components of the IRATI stack are (if you sandboxed the installation) and which kernel version you are currently use.

If you take the script `launch-ipcm-generic.sh`, for example, you can see at the file beginning the following variables set:

    SANDBOX=/pristine/userspace
    SCRIPTS=/pristine/scripts

Such variables point to the area where IRATI user space components are saved and the folder where you saved the remote scripts. Adjust them according to your necessities.

**Local scripts**

To prepare these scripts you need to:
* Edit the access.txt text file and modify the user name and IP addresses of the various machines which are part of the experiment. The syntax of such file is: `<machine_name> <machine_ip> <user_name>`. **Note** that no password is present there because I assume you are authenticated with such machine with a mechanism like `ssh-copy-id`, which avoid the insertion of the password every time you issue a command.
* As for the remote scripts, you will need to adjust the variables which points to mine configuration with the values which are specific to your setup. The values requested usually are: **KVER**, the version of the kernel which is running the IRATI stack; **RDIR**, the directory on the remote equipment where the user space part of IRATI is installed (again, if you sandboxed it); **TDIR**, local directory where your saved the local scripts and where configuration files will be generated.

**No scripts?**

You can also proceed with configuration and bootstrap without the given scripts, but prepare to dedicate lot of time on configuration setup and check. Especially for not-trivial setup, this can take some time.

# Configuration
The setup will be configure to use RINA over Ethernet. Once you have access to the testbed and the scripts have been adjusted to your setup, just invoke from your machine the command: `./net-resolution.sh <machine_name>`. This will investigate the experiment network and save the necessary data to setup the configuration files later.

**NOTE:** This script heavily depends on vWall, but generate an intermediate text file which will be used later by the scripts. An example of such file is `network.txt` text file. If you generate a file with such a syntax, while maintaining the same name, you can use the automatic configuration generator even if you are not using vWall.

Once the network resolution has been successfully performed, invoke `./conf-generation.sh` to automatically generate configuration files which organize a Shim over Ethernet layer and a DC DIF on its top for every node. Remember to copy also the `dc.dif` file which is present in the script folder with the other configuration files: this will be the DC DIF profile. 

**Datacenter DIF configuration**

This DIF file is already setup to use the policies for Congestion Control, along with ECMP routing strategies. Two QoS are actually present there, which are reliable and unreliable communication: the Unreliable one is configured to use the Congestion Control policies, while traffic with Reliable behavior is maintained as default. This means that, in order to use the CC policies, you must require an unreliable communication between two hosts. You can always decide to change this behavior at any time by editing the QoS settings.

	{
		"name" : "unreliablewithflowcontrol",
		"id" : 1,
		"partialDelivery" : false,
		"orderedDelivery" : false,
		"efcpPolicies" : 
		{
			"dtpPolicySet" : 
			{
				"name" : "default",
				"version" : "0"
			},
			"initialATimer" : 0,
			"dtcpPresent" : true,
			"dtcpConfiguration" : 
			{
				"dtcpPolicySet" : 
				{
					"name" : "cdrr",
					"version" : "1"
				},
				"rtxControl" : false,
				"flowControl" : true,
				"flowControlConfig" : 
				{
					"rateBased" : true,
					"rateBasedConfig" : 
					{
						"sendingRate" : 95000,
						"timePeriod" : 10
					},
					"windowBased" : false	
				}
			}
		} 
	},

To use the ECN marking policy needed by the CDRR flow control one, you need to setup your RMT as follows (notice that I also selected the use of a custom ECMP forwarding policy):

	"rmtConfiguration" : 
	{
		"pffConfiguration" : 
		{     
			"policySet" : 
			{
				"name" : "pffb",
				"version" : "1"
			}
		},
		"policySet" : 
		{
			"name" : "ecn",
			"version" : "1"
		}
	},

Next modification of the DIF profile will be to adopt a custom flow allocation policy which allows application to specify the MGB required for their communication.

	"flowAllocatorConfiguration" : 
	{ 
		"policySet" : 
		{ 
			"name" : "fare",
			"version" : "1" 
		}
	},

The last restriction is that, to use ECMP forwarding policy, you also have to set the routing one. Instead of the classical Dijkstra, you should select the ECMPDijkstra embedded in the default ones.

	{
		"name"  : "routingAlgorithm",
		"value" : "ECMPDijkstra"
	}]

**Resume**

If you correctly followed the instruction until here, you should have a bunch of dif files which will be used by your shim-IPC processes that abstract over Ethernet, and one dc.dif file which set the behavior of the DC DIF. What is left is to copy all these information on the remote nodes using the `./conf-to-node.sh` script. Since the scripts copy the folder containing such files on the remote nodes, remember to put there also your dc.dif file.

# Bootstrapping the testbed
Bootstrapping the system is quite quick now:
* Run `./prepare-interfaces.sh` if you need to do some operation on the network interfaces before running the IPCP process on it. This is necessary to prepare the Ethernet interfaces to work with the shim IPC Process.
* Run `./prepare-nodes.sh` will run the IPCM with the given configuration file. For shims this file is already named as `<vlan>.<machine_name>.dif`, while for DC DIF the file is fixed to `dc.dif`.
* Run `./enroll-nodes.sh` to perform the necessary enrollment operations. Note that enrollments orders are listed in `enroll.txt` file in the local scripts. The syntax for such file is `<machine_name> <ipcp id> <dif_name> <supporting_dif_name> <target_ipcp_name> <target_ipcp_instance>`.

When there three operation finish successfully, you will have your experiment enrolled and ready to go. Test it using one of the utilities offered by IRATI to be sure that the communication has been established. If error occurs, you will have to investigate in the IPCM log or in `kern.log` file to trace the error messages.

# Starting to experiment with DC
You can use the tools provided with the IRATI stack if you desire to perform some operation on such network, but only if you require a Reliable flow; this is because of the specialized policies bound to unreliable QoS we setup earlier. The Flow Allocation Rate Enforcement FA policy in fact translates the `avgBandwidth` field of the QoS in the `Minimum Granted Bandwidth`, and since for the normal tools it's zero, your flow will not allow any byte to pass through.

To overcome this behavior you have two chooses:
* Modify the tools like `rina-tgen` (the traffic generator) to accept an additional parameter which will be put in the QoS average bandwidth field.
* Use [rping](https://github.com/IRATI/stack/wiki/rping.zip) software provided by Create-Net, which has been specifically crafted for this setup. Invoke this utility without any arguments to trigger the help and see the options which are available.

**Trivial tenant**

To simulate a flow coming from a Tenant you have to run a server and client instance of the desired software.  

To run a server instance of the `rping` software, for example, you should run:

`./rping t1_srv 1 dc --listen`

This will create a application named `t1_srv` on such node which will register on the DC dif and will wait for incoming connection to occurs. What is left now is running the client instance which will connect with such server. 

To run the client instance, which will also require a certain MGB, you need to run:

`./rping t1_clt 1 dc t1_srv 1 1 30 125000`

which will run a *Flood test* (continue transmission of data) for 30 seconds while requiring a MGB of 125.000 bytes for every time frame of the policy (if you see the DC.dif the default is 10ms).

What will happens now is that such clients will start to achieve the full speed, because is not in competing with any other tenant. If you run again a similar client instance (with a different MGB) with a different application name but terminating at the same server, you will notice that the rate begins to split the resources, while never going under the requested MGB. This because both will attempt to go at full rate at the begin, and will be pushed back due congestion happening along one of the switches used to reach the server. This will generate ECN marked PDU, which are received by the flow on the destination node, which will eventually start to lower the rate while maintaining the Minimum Granted Bandwidth.