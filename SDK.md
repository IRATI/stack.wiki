## Table of contents                                                        

 1. Introduction
 2. User-space plugins tutorial
    * 2.1 Server-side operations
    * 2.2 Client-side operations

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
* _<implementation>.cc_. A number of .cc and .h files containing the implementation of the
policy-sets contributed by the plugin.
* _<plugin-name>.manifest_. A text file in JSON format that provides information on the
policy-sets contributed by the plugin (see Section 4.3).
* _<makefiles>_. A build system to compile, link and install the plugin. For example, it may be
a single Makefile, or more files for autoconf/automake ([autoconf],[autoconf]) or CMake.