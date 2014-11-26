# Introduction

This page provides an overview of the software architecture and components of the IRATI prototype. For a more detailed explanation we direct the reader to [FP7 IRATI's](http://irati.eu) [D3.1](http://irati.eu/wp-content/uploads/2012/07/IRATI-D3.1-v1.0.pdf), [D3.2](http://irati.eu/wp-content/uploads/2012/07/IRATI-D3.2-v1.0.pdf) and [D3.3](http://irati.eu/wp-content/uploads/2012/07/IRATI-D3.3-bundle.zip). The software architecture of the IRATI prototype is shown in Figure 1. 

![Figure 1. Main software components of the RINA implementation by the FP7 IRATI project](http://irati.eu/wp-content/uploads/2013/10/Untitled.png)

The main components of the RINA implementation have been divided into four packages:

1. **Daemons** ([rinad](https://github.com/IRATI/stack/tree/master/rinad)). This package contains two types of daemons (OS Processes that run in the background), implemented in C++.
   * **IPC Manager Daemon** ([rinad/src/ipcm](https://github.com/IRATI/stack/tree/master/rinad/src/ipcm)). The IPC Manager Daemon is the core of IPC Management in the system, acting both as the manager of IPC Processes and a broker between applications and IPC Processes (enforcing access rights, mapping flow allocation or application registration requests to the right IPC Processes, etc.)
   * **IPC Process Daemon**  ([rinad/src/ipcp](https://github.com/IRATI/stack/tree/master/rinad/src/ipcp)). The IPC Process Daemons (one per running IPC Process in the system) implement the layer management components of an IPC Process (enrollment, flow allocation, PDU Forwarding table generation or distributed resource allocation functions).

2. **Librina** ([librina](https://github.com/IRATI/stack/tree/master/librina)). The librina package contains all the IRATI stack libraries that have been introduced to abstract from the user all the kernel interactions (such as syscalls and Netlink details). Librina provides its functionalities to user-space RINA programs via scripting language extensions or statically/dynamically linkable libraries (i.e. for C/C++ programs). Librina is more a framework/middleware than a library: it has its own memory model (explicit, no garbage collection), its execution model is event-driven and it uses concurrency mechanics (its own threads) to do part of its work.

3. **Kernel components** ([linux/net/rina](https://github.com/IRATI/stack/tree/master/linux/net/rina)). The kernel contains the implementation of the data transfer / data transfer control components of normal IPC Processes as well as the implementation of shim DIFs - which usually need to access functionality only available at the kernel. The Kernel IPC Manager (KIPCM) manages the lifetime (creation, destruction, monitoring) of the other component instances in the kernel, as well as its configuration. It also provides coordination at the boundary between the different IPC processes.

4. **Test applications and tools** ([rina-tools](https://github.com/IRATI/stack/tree/master/rina-tools)). This package contains test applications and tools to test and debug the RINA Prototype. Right now the rina-tools package contains the rina-echo-time application, which can work both in “echo” (ping-like behavior between two application instances) or “performance” mode (iperf-like behaviour).

# [RINA Daemons](https://github.com/IRATI/stack/tree/master/rinad)
## [Common parts](https://github.com/IRATI/stack/tree/master/rinad/src/common)
Common functionalities that are used by both the IPC Process Daemon and the IPC Manager Daemon.

### Event Loop
Since both the daemons are event-based distributed applications, a common event-loop class has been developed (_rinad::EventLoop_). The event-loop class currently intercepts only librina events - e.g. events that inform the daemons about flow allocation/deallocation, IPC process enrollment, application registration/deregistration.

The user of the event-loop class can associate a different handler for each possible librina event type, using the _EventLoop::register_event()_ method. When the event-loop intercepts a librina event, it checks if the user has registered a handler for the type of the received event. If a handler is present, it is invoked, passing as arguments the event received and a user-provided pointer to the data model instance of the specific event consumer - e.g. the IPC Manager daemon or the IPC Process daemon.

### Configuration infrastructure
The global configuration for the IRATI stack has a non-trivial nested structure that is reflected in the rinad::RinaConfiguration class. This class has been ported from a Java class (having the same name) defined in the Java IPC Manager code. Since this class contains plenty of information about the stack configuration in general - e.g. information about the IPC processes to be created, configuration of the DIFs - the rinad:RinaConfiguration class has been moved from the IPC Manager to the rinad common functionalities.

## [IPC Manager Daemon](https://github.com/IRATI/stack/tree/master/rinad/src/ipcm)
The _rinad::IPCManager_ class is the main class in the program, which represents the IPC Manager data model and contains all the data and functionalities used by the IPC Manager threads. Since there is only one IPC Manager per processing system, only one rinad::IPCManager object is instantiated. The rinad::IPCManager class exposes a set of methods that can be used to perform configuration operations on the IRATI stack. The most important methods are used for: creation of IPC Processes, destruction of IPC Processes, assigning IPC Processes to DIFs, registering IPC Processes to DIFs and triggering the enrollment of an IPC Process to a DIF.

The first step the IPC Manager has to perform is the parsing of the JSON file that contains the configuration of the RINA prototype for that system. This is done at the very beginning of the program execution, before the script thread, the console thread and the event-loop are started. The purpose of the configuration parsing module is to fill the _rinad::RinaConfiguration_ instance contained in the _rinad::IPCManager_ instance, using the information contained in the configuration file. 

The IPC Manager implements a CLI console via a dedicated thread. The currently available commands - which roughly resemble the rinad::IPCManager methods - are the following:

* **help**: Show the list of available commands or the usage of a specific command.
* **exit or quit**: Exit the console.
* **create-ipcp**: Create a new IPC process.
* **destroy-ipcp**: Destroy an existing IPC process.
* **list-ipcps**: List the existing IPC processes with associated information.
* **list-ipcp-types**: List the IPC process types currently available in the system.
* **assign-to-dif**: Assign an IPC process to a DIF.
* **register-at-dif**: Register an IPC process within a DIF. 
* **unregister-from-dif**: Unregister an IPC process from a DIF.
* **enroll-to-dif**: Enroll an IPC process to a DIF.
* **query-rib**. Display the information of the objects present at RIB of an IPC Processs.
