![dd](https://github.com/IRATI/stack/wiki/images/irati-logo.png)

IRATI is an open source implementation of the [RINA architecture](http://irati.eu/education) targeted to the OS/Linux system, initially developed by the [FP7-IRATI project](http://irati.eu). The following wiki pages provide information on using IRATI and understanding its design:

* [Software Architecture Overview](https://github.com/IRATI/stack/wiki/Software-architecture-overview): Explanation of the different components of IRATI.
* [IRATI in depth](https://github.com/IRATI/stack/wiki/IRATI-in-depth): Detailed explanation of how specific aspects of the IRATI implementation work.
* [Tutorials](https://github.com/IRATI/stack/wiki/Tutorials): Step-by-step experimentation scenarios.

A public mailing list, is available here: http://www.freelists.org/list/irati. The list is to be used as a means for communication with the IRATI open source development community. Another way to interact with the IRATI developers is to join the #IRATI slack channel at the PSOC (Pouzin Society) workspace: https://join.slack.com/t/psoc-workspace/signup.

The current implementation is mature enough to allow small/mid scale experimentation (up to 30 systems, with each system having up to 4/5 IPC Processes instantiated), during relatively short periods of time (few hours). We are working on improving the stability and robustness of IRATI in future releases.

### License
**librina**: See [librina/LICENSE](https://github.com/IRATI/stack/blob/master/librina/LICENSE) for the main license. See [librina/LICENSE-protobuf](https://github.com/IRATI/stack/blob/master/librina/LICENSE-protobuf) for the protocol buffers license.

**linux**: See [linux/COPYING](https://github.com/IRATI/stack/blob/master/linux/COPYING) for the Linux kernel license.

**rina-tools**: See [rina-tools/LICENSE](https://github.com/IRATI/stack/blob/master/rina-tools/LICENSE) for the license.

**rinad**: See [rinad/LICENSE](https://github.com/IRATI/stack/blob/master/rinad/LICENSE) for the main license. See [rinad/LICENSE-protobuf](https://github.com/IRATI/stack/blob/master/rinad/LICENSE-protobuf) for the protocol buffers license. See [rinad/LICENSE-jsoncpp](https://github.com/IRATI/stack/blob/master/rinad/LICENSE-jsoncpp) for the jsoncpp license. See [rinad/LICENSE-tclap](https://github.com/IRATI/stack/blob/master/rinad/LICENSE-tclap) for the TCLAP license.

**wireshark**: See [wireshark/COPYING](https://github.com/IRATI/stack/blob/master/wireshark/COPYING) for the license.