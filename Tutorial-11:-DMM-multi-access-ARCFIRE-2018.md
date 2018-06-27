## Introduction
Figure 1 shows a view of the physical systems involved in the experiment. Three Raspberry Pis play the role of WiFi Access Routers (ARs) of the mobile provider network. The three ARs are connected to an Edge Router (ER), which is connected to a Core Router (CR). The CR which connects the service provider network to the Internet via an ISP router. The ER is connected to a Data Centre (DC) gateway, which provides access to a small service-provider owner DC with two servers. The bottom of the Figure shows a fixed provider network, that provides fixed connectivity to the customer CPE router. The fixed provider network is connected to the Internet via ISP2. Both ISP1 and ISP2 are connected to ISP3, which provides access to Server3. All these systems (except for the Raspberry Pis) have been deployed as KVM/QEMU Virtual Machines (VMs). 

![Tutorial 11 scenario: physical systems](https://github.com/IRATI/stack/wiki/images/tutorial11-systems.png)

The DIF structure in the mobile network provider is similar to the one shown in Tutorials 9 or 10, the only difference being that there are less access and edge routers. Figure 2 shows the DIF structure at the fixed provider network. The _fixed network DIF_ connects the UE to the core router of the provider, which provides access to the _Internet DIF_. When doing the handover, the UE is multi-homed to the core routers of the mobile access and the fixed access providers.

![Tutorial 11 scenario: DIFs](https://github.com/IRATI/stack/wiki/images/tutorial11-layers.png)

## 1. Configuration of the Raspberry Pis
TODO

## 2. Configuration of the VLAN-aware Ethernet Switch
TODO

## 3. Configuration of the machine that runs the Demonstrator
TODO

## 4. Configuration of the UE machine (Mobile Host)
TODO