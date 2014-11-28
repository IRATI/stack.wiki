![dd](https://github.com/IRATI/stack/wiki/images/irati-logo.png)

IRATI is an open source implementation of the [RINA architecture](http://irati.eu/education) targeted to the OS/Linux systems initially developed by the [FP7 IRATI project](http://irati.eu). The following wiki pages provide information on using the IRATI stack and understanding its design:

* [Software Architecture Overview](https://github.com/IRATI/stack/wiki/Software-architecture-overview): Explanation of the different components of the IRATI implementation.
* [Getting Started](https://github.com/IRATI/stack/wiki/Getting-Started): How to install and run the IRATI stack.
* [Tutorials](https://github.com/IRATI/stack/wiki/Tutorials): Step-by-step experimentation scenarios.

The current implementation is mature enough to allow small/mid scale experimentation (up to 30 systems, with each system having up to 4/5 IPC Processes instantiated), during relatively short periods of time (few hours). We are working on improving the stability and robustness of the IRATI implementation in future releases.

### License
**librina**: See [librina/LICENSE](https://github.com/IRATI/stack/blob/master/librina/LICENSE) for the main license. See [librina/LICENSE-protobuf](https://github.com/IRATI/stack/blob/master/librina/LICENSE-protobuf) for the protocol buffers license.

**linux**: See [linux/COPYING](https://github.com/IRATI/stack/blob/master/linux/COPYING) for the Linux kernel license.

**rina-tools**: See [rina-tools/LICENSE](https://github.com/IRATI/stack/blob/master/rina-tools/LICENSE) for the license.

**rinad**: See [rinad/LICENSE](https://github.com/IRATI/stack/blob/master/rinad/LICENSE) for the main license. See [rinad/LICENSE-protobuf](https://github.com/IRATI/stack/blob/master/rinad/LICENSE-protobuf) for the protocol buffers license. See [rinad/LICENSE-jsoncpp](https://github.com/IRATI/stack/blob/master/rinad/LICENSE-jsoncpp) for the jsoncpp license. See [rinad/LICENSE-tclap](https://github.com/IRATI/stack/blob/master/rinad/LICENSE-tclap) for the TCLAP license.

**wireshark**: See [wireshark/COPYING](https://github.com/IRATI/stack/blob/master/wireshark/COPYING) for the license.