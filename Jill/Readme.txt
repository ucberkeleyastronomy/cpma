Here is an example Utility that uses the read and write utilities provided
by GadgetUtilities.h and GadgetUtilities.c.

It is a small command line utility to read in a multi-part Gadget snapshot
and write it out as a new single file.  The arguments to the program once
you have built it (by typing 'make' in this directory) are: first, the
name of the multipart snapshot excluding the trailing '.nn', second, the
name of the stiched together one part snapshot file.

Example:  Say there was a snapshot that was in 64 parts called snapshot_120
 (so that there are snapshot_000.00 through snapshot_000.63) you would
 type
 
 'Stitch snapshot_000 WhateverYouWantToCallTheOutputFile'
 
Hopefully the code in Stich.cpp will make the usage of the reading and
writing utilities clear.  But if you have questions, feel free to ask me.
