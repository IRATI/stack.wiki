# Introduction
This tutorial will lead you in the usage and evaluation of performance isolation policies for multiple Tenants in Datacenters. This experiment make use of [iMinds testbed no.1](https://www.wall1.ilabt.iminds.be/), which allows users to deploy experiments in an isolated network on a real environment (not simulations). Once swapped-in, the experiment must be set up in order to run the IPCM and the bootstrapping configuration, which will ultimately create a DC-wide DIF. Policies will be introduced at this level, leaving the Tenant organization free to arrange their own network as desired.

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

**Local scripts**

To prepare these scripts you need to:
* Edit the access.txt text file and modify the user name and IP addresses of the various machines which are part of the experiment. The syntax of such file is: `<machine_name> <machine_ip> <user_name>`. **Note** that no password is present there because I assume you are authenticated with such machine with a mechanism like `ssh-copy-id`, which avoid the insertion of the password every time you issue a command.
* As for the remote scripts, you will need to adjust the variables which points to mine configuration with the values which are specific to your setup. The values requested usually are: *KVER*, the version of the kernel which is running the IRATI stack; *RDIR*, the directory on the remote equipment where the user space part of IRATI is installed (again, if you sandboxed it); *TDIR*, local directory where you saved scripts and configuration generated.
