## Introduction
Figure 1 shows a detailed overview of the physical systems involved in the RINA mobility experiment. The deployment features 2 mobile networks - each one with 3 base stations, 2 edge routers and 1 core router. 6 Raspberry Pi Model 3B are used as base stations (WiFi Access Points), three for each mobile network. Each base station broadcasts a different SSID. Each mobile net is connected to a different ISP router, which in turn provide connectivity to two servers. All the edge, core and ISP routers, as well as the servers are deployed as QEMU-KVM virtual machines running within a laptop. Finally, a laptop with two WiFi interfaces acts as the Mobile Host (MH). All the physical and virtual systems are running the IRATI RINA implementation.

![Tutorial 10 scenario: physical systems](https://github.com/IRATI/stack/wiki/images/tutorial10-systems.pdf)

## 1. Configuration of the Raspberry Pis
TODO

## 2. Configuration of the VLAN-aware Ethernet Switch
TODO

## 3. Configuration of the machine that runs the Demonstrator
TODO

## 4. Configuration of the UE machine (Mobile Host)
TODO