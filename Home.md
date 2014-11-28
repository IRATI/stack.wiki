![dd](https://github.com/IRATI/stack/wiki/images/irati-logo.png)

IRATI is an open source implementation of the [RINA architecture](http://irati.eu/education) targeted to the OS/Linux systems. The following wiki pages provide information on using the IRATI stack and understanding its design:

* [Software Architecture Overview](https://github.com/IRATI/stack/wiki/Software-architecture-overview): Explanation of the different components of the IRATI implementation.
* [Getting Started](https://github.com/IRATI/stack/wiki/Getting-Started): How to install and run the IRATI stack.
* [Tutorials](https://github.com/IRATI/stack/wiki/Tutorials): Step-by-step experimentation scenarios.

IRATI was initially developed by the [FP7 IRATI project](http://irati.eu) and is still under active development. The contributing members of the project are (alphabetical order):

* Addy Bombeke ([@PaddyWan](http://github.com/PaddyWan)) - Ghent University/iMinds, BE
* Bernat Gaston ([@bernatgaston](http://github.com/bernatgaston)) - Fundacio i2CAT, ES
* Dimitri Staessens ([@dstaesse](http://github.com/dstaesse)) - Ghent University/iMinds, BE
* Douwe De Bock ([@douwedb26](http://github.com/douwedb26)) - Ghent University/iMinds, BE
* Eduard Grasa ([@edugrasa](http://github.com/edugrasa)) - Fundacio i2CAT, ES
* Francesco Salvestrini ([@salvestrini](http://github.com/salvestrini)) - Nextworks s.r.l., IT
* Leonardo Bergesio ([@lbergesio](http://github.com/lbergesio)) - Fundacio i2CAT, ES
* Miquel Tarzan ([@miqueltarzan](http://github.com/miqueltarzan)) - Fundacio i2CAT, ES
* Sander Vrijders ([@sandervrijders](http://github.com/sandervrijders)) - Ghent University/iMinds, BE
* Vincenzo Maffione ([@vmaffione](http://github.com/vmaffione)) - Nextworks s.r.l., IT

The current implementation is mature enough to allow small/mid scale experimentation (up to 30 systems, with each system having up to 4/5 IPC Processes instantiated), during relatively short periods of time (few hours). We are working on improving the stability and robustness of the IRATI implementation in future releases.

### License
**librina**: See [librina/LICENSE](https://github.com/IRATI/stack/blob/master/librina/LICENSE) for the main license. See [librina/LICENSE-protobuf](https://github.com/IRATI/stack/blob/master/librina/LICENSE-protobuf) for the protocol buffers license.

**linux**: See [linux/COPYNG](https://github.com/IRATI/stack/blob/master/linux/COPYING) for the Linux kernel license.

**rina-tools**: See [rina-tools/LICENSE](https://github.com/IRATI/stack/blob/master/rina-tools/LICENSE) for the license.

**rinad**: See [rinad/LICENSE](https://github.com/IRATI/stack/blob/master/rinad/LICENSE) for the main license. See [rinad/LICENSE-protobuf](https://github.com/IRATI/stack/blob/master/rinad/LICENSE-protobuf) for the protocol buffers license. See [rinad/LICENSE-jsoncpp](https://github.com/IRATI/stack/blob/master/rinad/LICENSE-jsoncpp) for the jsoncpp license. See [rinad/LICENSE-tclap](https://github.com/IRATI/stack/blob/master/rinad/LICENSE-tclap) for the TCLAP license.

**wireshark**: See [wireshark/COPYING](https://github.com/IRATI/stack/blob/master/wireshark/COPYING) for the license.