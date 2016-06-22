## Introduction
The goal of this tutorial is to experiment with the configuration of a small RINA-based data centre network using the Network Management System DAF (NMS-DAF) developed in the PRISTINE project. This experiment was demonstrated live at the [TNC 2016 conference](https://tnc16.geant.org/core/event/53). This scenario has been tested with the **pristine-1.5 branch**, using 12 XEN Virtual Machines running in the same Host.

![Tutorial 4 scenario: top view](https://github.com/IRATI/stack/wiki/images/tutorial4-scenario.png)

The image above shows the top view of the DCN scenario, except for the Management DIF (not shown to not overcomplicate the picture). In the demo configuration the NMS-DAF was running over a dedicated DIF - to better enforce separation of user and management traffic - but this is just a possible configuration: the NMS-DAF can use any underlying DIF. The image below shows a side view of the different levels of DIFs in the DC.

![Tutorial 4 scenario: side view](https://github.com/IRATI/stack/wiki/images/tutorial4-scenario3.png)

## 1. Bootstrapping the systems
Configuration files must be copied to the stack's installation path "etc" folder (e.g. if you installed it in /usr/local/irati, config files must be in /usr/local/irati/etc). The configuration files only create the shim IPCPs in each system as well the IPCP in the _NMS DIF_, all the other DIFs will be created via the Manager.

### M1
#### 1.1 M1 system configuration
Copy the following files into <installation_path>/etc.

* [IPCM config file](https://github.com/IRATI/stack/wiki/configurations/tutorial4/m1/ipcm-t4.conf)
* [DIF (shim) 12 template](https://github.com/IRATI/stack/wiki/configurations/tutorial4/m1/shim-eth-vlan.dif)
* [DIF (shim) 13 template](https://github.com/IRATI/stack/wiki/configurations/tutorial4/m1/shim-eth-vlan2.dif)
* [DIF (shim) 14 template](https://github.com/IRATI/stack/wiki/configurations/tutorial4/m1/shim-eth-vlan3.dif)
* [DIF (shim) 15 template](https://github.com/IRATI/stack/wiki/configurations/tutorial4/m1/shim-eth-vlan4.dif)
* [DIF (shim) 16 template](https://github.com/IRATI/stack/wiki/configurations/tutorial4/m1/shim-eth-vlan5.dif)
* [DIF (shim) 17 template](https://github.com/IRATI/stack/wiki/configurations/tutorial4/m1/shim-eth-vlan6.dif)
* [DIF (shim) 18 template](https://github.com/IRATI/stack/wiki/configurations/tutorial4/m1/shim-eth-vlan7.dif)
* [DIF (shim) 19 template](https://github.com/IRATI/stack/wiki/configurations/tutorial4/m1/shim-eth-vlan8.dif)
* [DIF (shim) 110 template](https://github.com/IRATI/stack/wiki/configurations/tutorial4/m1/shim-eth-vlan9.dif)
* [DIF (shim) 111 template](https://github.com/IRATI/stack/wiki/configurations/tutorial4/m1/shim-eth-vlan10.dif)
* [DIF (shim) 112 template](https://github.com/IRATI/stack/wiki/configurations/tutorial4/m1/shim-eth-vlan11.dif)
* [NMS DIF template](https://github.com/IRATI/stack/wiki/configurations/tutorial4/m1/nms.dif)
