## Table of contents                                                        

 1. Introduction
 2. User-space plugins tutorial
    * 2.1 Plugin.cc
    * 2.2 sm-example.cc
    * 2.3 sm-example.manifest
    * 2.4 Makefile
 3. Kernel-space plugins tutorial
    * 3.1 plugin.c

## 1. Introduction
The purpose of this section is to present some simple but complete examples that illustrate how
to write user-space and kernel-space plugins. These tutorials are aligned to the current version of 
the SDK.

## 2. User-space plugins tutorial
Although it is possible to develop user-space plugins within the _rinad/ipcp_ source code tree,
the preferred way of contributing custom plugins to the IPC Process user-space implementation
is to develop them outside of the _rinad/ipcp_ source tree. Consequently, this tutorial will focus
on this case.

A user-space plugin contains the implementation of one or more policy-sets that will be made
available to the IPC Process Daemon at runtime by dynamically linking the shared object
containing the plugin. The recommended structure of a plugin consists of the following files,
that are usually contained in a directory dedicated to the plugin:

* _plugin.cc_. The source file containing code that exports the policy-set factories for all the
policy-sets contributed by the plugin.
* _implementation.cc_. A number of .cc and .h files containing the implementation of the
policy-sets contributed by the plugin.
* _plugin-name.manifest_. A text file in JSON format that provides information on the
policy-sets contributed by the plugin (see Section 4.3).
* _makefiles_. A build system to compile, link and install the plugin. For example, it may be
a single Makefile, or more files for autoconf/automake ([autoconf],[autoconf]) or CMake.

In order to understand better how all pieces works together, this section will walk through
an example of a simple plugin that contributes a single policy-set to the Security-Manager
component of the IPCP Daemon. The plugin, which can be found in the _plugins/example-smplugin_
directory of the IRATI repository, is made of the following files:

* _plugin.cc_
* _sm-example.cc_
* _sm-example.manifest_
* _Makefile_

### 2.1 Plugin.cc
    #include <string>
    #include <sstream>
    #define IPCP_MODULE "security-manager-example-ps"
    #include "ipcp-logging.h"
    #include "components.h"

    namespace rinad {

    extern "C" rina::IPolicySet * createSecurityManagerExamplePs(rina::ApplicationEntity * ctx);
    extern "C" void destroySecurityManagerExamplePs(rina::IPolicySet * ps);
    extern "C" int get_factories(std::vector<struct rina::PsFactory>& factories)
    {
        struct rina::PsFactory factory;
        factory.info.name = "example";
        factory.info.app_entity = rina::ApplicationEntity::SECURITY_MANAGER_AE_NAME;
        factory.create = createSecurityManagerExamplePs;
        factory.destroy = destroySecurityManagerExamplePs;
        factories.push_back(factory);
        return 0;
    }

    } // namespace rinad

This file carries out the following important tasks:

* Inclusion of _components.h_, which contains the definitions of several IPC Process Daemon base classes and data structures. Among the others, there are the definitions of the base class for the Security Manager policy-sets, and the base class for all IPCP components.
* For each policy-set that the plugin contributes (one in this example), plugin.cc declares one function to create an instance of the policy-set.
* For each policy-set that the plugin contributes (one in this example), plugin.cc declares one function to destroy an instance of the policy-set.
* The definition of a get_factories function to export the policy-set factories. For each factory to be exported (in this case only one), a _rina::PsFactory_ object instance is added to the output array passed as argument. Each entry in the array is built with the policy-set name, the IPC Process component (Application Entity) the policy set is part of (Security Manager in this case), and the references to the factory’s create and destroy functions.

### 2.2 sm-example.cc
    #include <string>
    #include <sstream>

    #define IPCP_MODULE "security-manager-example-ps"
    #include "ipcp-logging.h"
    #include "components.h"

    namespace rinad {

    class SecurityManagerExamplePs: public ISecurityManagerPs {
    public:
        SecurityManagerExamplePs(IPCPSecurityManager * dm);
        bool isAllowedToJoinDIF(const rina::Neighbor& newMember);
        bool acceptFlow(const Flow& newFlow);
        int set_policy_set_param(const std::string& name, const std::string& value);
        virtual ~SecurityManagerExamplePs() {}
    private:
        // Data model of the security manager component.
        IPCPSecurityManager * dm;
        int max_retries;
    };

    // [...]

    extern "C" rina::IPolicySet * createSecurityManagerExamplePs(rina::ApplicationEntity * ctx)
    {
        IPCPSecurityManager * sm = dynamic_cast<IPCPSecurityManager *>(ctx);

        if (!sm) {
            return NULL;
        }

        return new SecurityManagerExamplePs(sm);
    }

    extern "C" void destroySecurityManagerExamplePs(rina::IPolicySet * ps)
    {
        if (ps) {
            delete ps;
        }
    }

    } // namespace rinad

This file carries out the following tasks:

* Definition of a class that inherits from the abstract class _ISecurityManagerPS_, which is the base class for all the Security Manager policy-sets. Such a class needs to provide an implementation for the _isAllowedToJoinDIF_ and _acceptFlow_ operations. We have omitted those dummy implementations from the listing since it is not important for the purpose of illustrating the SDK usage.
* Definition of the policy factory’s create function, declared in _plugin.cc_. An IPCP component (or application entity) is passed as a parameter, and is downcasted to the object of type _IPCPSecurityManager_. Then a new instance of the _SecurityManagerExamplePs_ class is created and returned to the caller.
* Definition of the destroy operation that deletes the instance of the policy set.

### 2.3 sm-example.manifest
    {
        "PluginName": "sm-example",
        "PluginVersion": "1",
        "PolicySets" : [ {
            "Name": "example",
            "Component": "security-manager",
            "Version" : "1"
        } ]
    }

The plugin manifest contains the name and version of the plugin as well as the name, component
and version of all the policy-sets contributed by the plugin (just one in this case).

### 2.4 Makefile
    # Set INSTALLDIR environment variable to the directory containing
    # the IRATI installation

    ifndef INSTALLDIR
    $(error The INSTALLDIR environment variable is not set)
    endif

    PLUGIN_NAME = sm-example
    SOURCES = \
     plugin.cc \
     sm-example.cc

    CXX = g++
    CXXFLAGS = -Wall -Werror -fPIC
    LDFLAGS = -shared -L $(INSTALLDIR)/lib
    LIBS = -lrina

    CXXFLAGS += -I $(INSTALLDIR)/include/rinad/ipcp
    CXXFLAGS += -I $(INSTALLDIR)/include/rinad
    CXXFLAGS += -I $(INSTALLDIR)/include

    OBJECTS = $(SOURCES:.cc=.o)

    all: $(PLUGIN_NAME).so

    $(PLUGIN_NAME).so: $(OBJECTS)
     $(CXX) $(LDFLAGS) $(OBJECTS) -o $@

    .cc.o:
     $(CXX) -c $(CXXFLAGS) $< -o $@

    clean:
     rm -f $(OBJECTS)

    install:
     install $(PLUGIN_NAME).so $(INSTALLDIR)/lib/rinad/ipcp
     install -m 0644 $(PLUGIN_NAME).manifest $(INSTALLDIR)/lib/rinad/ipcp

    uninstall:
     -rm $(INSTALLDIR)/lib/rinad/ipcp/$(PLUGIN_NAME).so $(INSTALLDIR)/lib/rinad/ipcp/$(PLUGIN_NAME).manifest

When invoking make in the plugin directory, the INSTALLDIR environment variable must be set to the absolute path of the IRATI installation (could be "/", if IRATI is installed systemwide). The PLUGIN_NAME variable contains the name of the plugin to be built, while the SOURCES variable contains the list of the C++ sources that are to be compiled and linked together in order to build the shared object.

## 3. Kernel-space plugins tutorial
Custom plugins for the kernel-space part of the IPC Process are developed as out-of-tree loadable Linux kernel modules. A kernel-space plugin contains the implementation of one or more policy-sets that can be published to the kernel-space SDK at runtime by dynamically loading the associated kernel module.

The recommended structure of a kernel-space plugin contains the following files, that are usually put in a same directory dedicated to the plugin:

* _plugin.c_. The source file that contains the module init() and exit() functions that are in charge of respectively publishing and un-publishing the policy-set factories for all the policy-sets contributed by the plugin.
* _implementation.c_. A number of .c and .h files containing the implementation of the policy-sets hooks (methods), and the implementation of the constructor and destructor factory callbacks.
* _plugin-name.manifest_. A text file in JSON format that provides information about the plugin itself and the list of the policy-sets contributed by the plugin.
* _Makefile_. A makefile to build the plugin as an out-of-tree kernel module.

Similarly to what presented in Section 2, this section will walk through a concrete example of a simple plugin that contributes a single policy-set to the PDU Forwarding Function (PFF) component of the IPCP Daemon. The plugin, which can be found in the plugins/lfa directory of IRATI repositoru, is made up of the following files:

* _plugin.c_
* _lfa-ps.c_
* _pff-lfa.manifest_
* _Makefile_

### 3.1 plugin.c
    #include <linux/export.h>
    #include <linux/module.h>
    #include <linux/string.h>

    #define RINA_PREFIX "pff-lfa"

    #include "logs.h"
    #include "rds/rmem.h"
    #include "rds/rtimer.h"
    #include "pff-ps.h"
    #include "debug.h"

    #define RINA_PFF_LFA_NAME "lfa"

    extern struct ps_factory pff_factory;

    static int __init mod_init(void)
    {
        int ret;

        strcpy(pff_factory.name, RINA_PFF_LFA_NAME);

        ret = pff_ps_publish(&pff_factory);
        if (ret) {
            LOG_ERR("Failed to publish policy set factory");
            return -1;
        }
        LOG_INFO("PFF LFA policy set loaded successfully");

        return 0;
    }

    static void __exit mod_exit(void)
    {
        int ret;

        ret = pff_ps_unpublish(RINA_PFF_LFA_NAME); 
        if (ret) {
            LOG_ERR("Failed to unpublish policy set factory");
            return;
        }

        LOG_INFO("PFF LFA policy set unloaded successfully");
    }

    module_init(mod_init);
    module_exit(mod_exit);
    MODULE_DESCRIPTION("PFF LFA policy set");
    MODULE_LICENSE("GPL");

This file carries out the following tasks:

* Inclusion of _pff-ps.h_, which contains the declaration of struct pff_ps , that is the base class for all PFF policy-sets.
* For each policy-set that the plugin contributes (one in this example), plugin.c declares the corresponding policy-set factory, which is defined in one of the implementation files, in this case _lfa-ps.c_.
* In the module loading function, the plugin publishes all the factories to the kernel-space SDK. In this case, there is only one policy-set, for the PFF component, and so the PFFspecific publishing routine is used.
* In the module unloading function, the plugin un-publishes all the factories published to the kernel-space SDK (only one in this case).