#ifndef LIBTINYFS_H
#define LIBTINYFS_H
#include <stdio.h>
#include "libDisk.h"
#include "tinyFS.h"

typedef int fileDescriptor;

int tfs_mkfs(char *filename, int nBytes);
int tfs_mount(char *diskname);
int tfs_unmount(void);
fileDescriptor tfs_openFile(char *name);
int tfs_closeFile(fileDescriptor FD);
int tfs_writeFile(fileDescriptor FD,char *buffer, int size);
int tfs_deleteFile(fileDescriptor FD);
int tfs_readByte(fileDescriptor FD, char *buffer);
int tfs_seek(fileDescriptor FD, int offset);


void tfs_displayFragments(); 
void tfs_defrag();
void tfs_rename(fileDescriptor FD, char* newName);
void tfs_readdir();

#endif