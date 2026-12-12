#include <stdio.h>
#include <stdbool.h>
#include "libDisk.h"


//check that read,write are all 256 bytes passed in

/* This functions opens a regular UNIX file and designates the first nBytes
of it as space for the emulated disk. If nBytes is not exactly a multiple
of BLOCKSIZE then the disk size will be the closest multiple of BLOCKSIZE
that is lower than nByte (but greater than 0) If nBytes is less than
BLOCKSIZE failure should be returned. If nBytes > BLOCKSIZE and there is
already a file by the given filename, that file’s content may be
overwritten. If nBytes is 0, an existing disk is opened, and the content
must not be overwritten in this function. There is no requirement to
maintain integrity of any file content beyond nBytes. The return value is
negative on failure or a disk number on success. */

bool file_exists(char *filename){
    //check if filename exists
}

int openDisk(char *filename, int nBytes){

    int disk_size = 0;
    int disk_num = 0;
    int fd = open(filename, o_RDONLY);
    if(fd < 0){
        return -1;
    }
    //not a multiple, round down
    if(nBytes%BLOCKSIZE != 0)}{
        int remainder = nBytes%BLOCKSIZE;
        disk_size = nBytes - remainder;
    }
    //if nbytes < blocksize
    if(nBytes < BLOCKSIZE){
        return -1;
    }
    //if nbytes > blocksize && file name exists, overwrite
    if(nBytes > BLOCKSIZE && file_exists(filename)){
        //open the file, overwrite curren contents
        write(fd, " ", nBytes);
    }
    //if nybtes == 0, existing disk is open, no overwriting
    if(nBytes == 0){
        //open existing disk, make sure no overwritten content
        
    }
    return disk_num;
}

 /* self explanatory */
int closeDisk(int disk){
    //if success, 0; if fail, -1
    if([disk fail to close]){
        return -1;
    }

    return 0;
}


/* readBlock() reads an entire block of BLOCKSIZE bytes from the open disk
(identified by ‘disk’) and copies the result into a local buffer (must be
at least of BLOCKSIZE bytes). The bNum is a logical block number, which
must be translated into a byte offset within the disk. The translation from
logical to physical block is straightforward: bNum=0 is the very first byte
of the file. bNum=1 is BLOCKSIZE bytes into the disk, bNum=n is n*BLOCKSIZE
bytes into the disk. On success, it returns 0. -1 or smaller is returned if
disk is not available (hasn’t been opened) or any other failures. You must
define your own error code system. */
int readBlock(int disk, int bNum, void *block){

}


/* writeBlock() takes disk number ‘disk’ and logical block number ‘bNum’
and writes the content of the buffer ‘block’ to that location. ‘block’ must
PA5.md 2026-11-24
1 / 6
be a buffer of BLOCKSIZE bytes long. Just as in readBlock(), writeBlock()
must translate the logical block bNum to the correct byte position in the
file. On success, it returns 0. -1 or smaller is returned if disk is not
available (i.e. hasn’t been opened) or any other failures. You must define
your own error code system. */
int writeBlock(int disk, int bNum, void *block);