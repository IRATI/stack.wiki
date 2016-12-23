## Introduction
The goal of this tutorial is to setup a small RINA-based service provider network which hides most of its DIFs from customers or peer providers. The tutorial illustrates the isolation that DIFs provide, showing that rogue customers / peers can only compromise e-mall DIFs and to do that they would need access to the key material providing authentication and SDU Protection policies are in place. This scenario, demonstrated at the [SDN World Congress 2016](https://tnc16.geant.org/core/event/53), has been setup with the demonstrator, using an IRATI image with a pristine-1.5 branch snapshot.

![Tutorial 7 scenario: Systems view](https://github.com/IRATI/stack/wiki/images/tutorial7-scenario2.png)

![Tutorial 7 scenario: DIF structure view](https://github.com/IRATI/stack/wiki/images/tutorial7-scenario.png)