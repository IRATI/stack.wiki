## Introduction
The goal of this tutorial is to experiment with authentication and SDU protection policies. The scenario to be setup is illustrated in the figure below. This scenario has been tested with the **pristine-1.3 branch**, using 3 XEN Virtual Machines running in the same Host.

![Tutorial 3 scenario](https://github.com/IRATI/stack/wiki/images/tutorial3-scenario.png)

## Configuration
Configuration files must be copied to the stack's installation path "etc" folder (e.g. if you installed it in /usr/local/irati, config files must be in /usr/local/irati/etc).

### Customer border router.
Copy the following files into <installation_path>/etc. The configuration assumes that this system will communicate via the Ethernet interface "eth1", configured with vlan "300".

* [IPCM config file](https://github.com/IRATI/stack/wiki/configurations/tutorial3/customer/ipcm.conf)
* [DIF (shim) 300 template](https://github.com/IRATI/stack/wiki/configurations/tutorial3/customer/shim-eth-vlan.dif)
* [Default DIF template](https://github.com/IRATI/stack/wiki/configurations/tutorial3/customer/default.dif)
* [Access DIF template](https://github.com/IRATI/stack/wiki/configurations/tutorial3/customer/access.dif)
* [Multi-provider DIF template](https://github.com/IRATI/stack/wiki/configurations/tutorial3/customer/multi-provider.dif)
* [Access DIF RSA key](https://github.com/IRATI/stack/wiki/configurations/tutorial3/customer/private_key.pem)
* [Multi-provider DIF RSA key](https://github.com/IRATI/stack/wiki/configurations/tutorial3/customer/private_key2.pem)
