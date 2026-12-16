#include <stdio.h>
#include "libTinyFS.h"
#include "libDisk.h"
#include "TinyFS_errno.h"

#define TABLE_ENTRIES 16
static int mounted_disk = -1;
static char curr_FS;
static int table[TABLE_ENTRIES];

/* Makes a blank TinyFS file system of size nBytes on the unix file specified by
‘filename’. This function should use the emulated disk library to open the
specified unix file, and upon success, format the file to be a mountable disk. This
includes initializing all data to 0x00, setting magic numbers, initializing and
writing the superblock and free blocks. Must return a specified success/error code.
*/

int tfs_mkfs(char *filename, int nBytes){
    //open, if successful then format it onto mounted disk w/ write
    char block[BLOCKSIZE];
    if(mounted_disk != -1){
        return ERROR_PREMOUNTED;
    }

    int disk = openDisk(filename, nBytes);
    if(disk < 0){
        return disk;
    }

    if(readBlock(disk, nBytes, block) < 0){
        closeDisk(disk);
        return ERROR_RW;
    }
    if(block[0] != 1 || block[1] != 0x44){
        closeDisk(disk);
        return ERROR_BADFS;
    }
    mounted_disk = disk;
    return 0;
}

/* tfs_mount(char *diskname) “mounts” a TinyFS file system located within
‘diskname’. tfs_unmount(void) “unmounts” the currently mounted file system. As part
of the mount operation, tfs_mount should verify the file system is the correct
type. In TinyFS, only one file system may be mounted at a time. Use tfs_unmount to
cleanly unmount the currently mounted file system. Must return a specified
success/error code. */
int tfs_mount(char *diskname){
    if(mounted_disk != -1){
        return ERROR_PREMOUNTED;
    }
    if(tfs_unmount() < 0){
        return ERROR_NOUNMOUNT;
    }
    curr_FS = diskname;
    
    return 0;
}
int tfs_unmount(void){
    curr_FS = "";
    mounted_disk = -1;
    return 0;
}

/* Creates or Opens a file for reading and writing on the currently mounted file
system. Creates a dynamic resource table entry for the file, and returns a file
descriptor (integer) that can be used to reference this entry while the filesystem
is mounted. */
fileDescriptor tfs_openFile(char *name){
    int disk = openDisk(name, 0);
    if(disk < 0){
        return disk;
    }

    return 0; 
}

/* Closes the file, de-allocates all system resources, and removes table entry */
int tfs_closeFile(fileDescriptor FD){
    close(FD);
    table[FD] = -1;
}

/* Writes buffer ‘buffer’ of size ‘size’, which represents an entire file’s
content, to the file system. Previous content (if any) will be completely lost.
Sets the file pointer to 0 (the start of file) when done. Returns success/error
codes. */
int tfs_writeFile(fileDescriptor FD,char *buffer, int size){
    int write_disk = writeBlock(FD, size, buffer);
    if(write_disk < 0){
        return write_disk;
    }
    return 0;
}

/* deletes a file and marks its blocks as free on disk. */
int tfs_deleteFile(fileDescriptor FD){
    //overwrite it with nothing?
}

/* reads one byte from the file and copies it to buffer, using the current file
pointer location and incrementing it by one upon success. If the file pointer is
already past the end of the file then tfs_readByte() should return an error and not
increment the file pointer. */
int tfs_readByte(fileDescriptor FD, char *buffer){

}

/* change the file pointer location to offset (absolute). Returns success/error
codes.*/
int tfs_seek(fileDescriptor FD, int offset){

}

void tfs_displayFragments(){

}
void tfs_defrag(){

}
void tfs_rename(fileDescriptor FD, char* newName){

}
void tfs_readdir(){

}

