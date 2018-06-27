## Introduction
Figure 1 shows a detailed overview of the physical systems involved in the RINA mobility experiment. The deployment features 2 mobile networks - each one with 3 base stations, 2 edge routers and 1 core router. 6 Raspberry Pi Model 3B are used as base stations (WiFi Access Points), three for each mobile network. Each base station broadcasts a different SSID. Each mobile net is connected to a different ISP router, which in turn provide connectivity to two servers. All the edge, core and ISP routers, as well as the servers are deployed as QEMU-KVM virtual machines running within a laptop. Finally, a laptop with two WiFi interfaces acts as the Mobile Host (MH). All the physical and virtual systems are running the IRATI RINA implementation.

![Tutorial 10 scenario: physical systems](https://github.com/IRATI/stack/wiki/images/tutorial10-systems.png)

The different layers that are present in the experimental scenario are depicted in Figure 2. Each mobile network is composed by a _mobile network DIF _layer, which provides communication flows between the MH and the mobile network core router. Mobility through the operator's network is managed via this layer, which operates over point-to-point Ethernet links (between base stations and edge routers, and edge routers and the core router) and multi-access WiFi links (between the MH and the base stations). Each _mobile network DIF_ layer is modelled as a single subnet which runs a link-state routing policy, therefore MHs do not need to obtain a new address when attaching to different access points. On top of both _mobile network DIF_, the mobile operators and the ISPs are operating a common layer that we have labelled _Internet DIF_. This layer allows applications running in the MH to communicate with applications running at the servers. The _Internet DIF_ layer is only aware of mobility events across both operators; changes of access point within the same operator remain hidden to it.

![Tutorial 10 scenario: DIFs](https://github.com/IRATI/stack/wiki/images/tutorial10-difs.png)

## 1. Configuration of the Raspberry Pis
TODO

## 2. Configuration of the VLAN-aware Ethernet Switch
TODO

## 3. Configuration of the machine that runs the Demonstrator
TODO

## 4. Configuration of the UE machine (Mobile Host)
TODO