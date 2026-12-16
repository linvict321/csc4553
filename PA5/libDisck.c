#include <stdio.h>
#include <stdbool.h>
#include <unistd.h>
#include <fcntl.h>
#include "libDisk.h"
#include "TinyFS_errno.h"

#define DISK_ARR_SIZE 256
static int disk_blocks[DISK_ARR_SIZE];
static int disk_files[DISK_ARR_SIZE];
static bool table_init = false;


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
    if(access(filename, F_OK) == 0){
        return true;
    }
    return false;
}
static void init_table(void){ //fill array w/ -1
    if(!table_init){
        for(int i = 0; i < DISK_ARR_SIZE; i++){
            disk_files[i] = -1;
        }
        table_init = true;
    }
}

int openDisk(char *filename, int nBytes){

    int disk_size = 0;
    int disk_num = 0;
    int fd = -1;
    init_table();

    //if nybtes == 0, existing disk is open, no overwriting
    if(nBytes == 0){
        //open existing disk, make sure no overwritten content
        if(!file_exists(filename)){
            return ERROR_FILEOPEN;
        }
        fd = open(filename, ORDWR);
        if(fd < 0){
            return ERROR_FILEOPEN;
        }
        //offset
        int offset = lseek(fd, 0, SEEK_END);
        disk_size = offset - (offset% BLOCKSIZE);
        if(disk_size < BLOCKSIZE){
            close(fd);
            return NBYTES_TOO_SMALL_FAIL;
        }
    }
    //if nbytes < blocksize
    else if(nBytes < BLOCKSIZE){
        return NBYTES_TOO_SMALL_FAIL;
    } 
    //if nbytes > blocksize , overwrite
    else{
        //not a multiple, round down
        if(nBytes%BLOCKSIZE != 0){
            int remainder = nBytes%BLOCKSIZE;
            disk_size = nBytes - remainder;
        } else {
            disk_size = nBytes;
        }
        //open the file, overwrite curren contents
        fd = open(filename, O_RDWR | O_CREAT | O_TRUNC, 0644);
        if(fd < 0){
            return ERROR_FILEOPEN;
        }
        char zero_arr[BLOCKSIZE] = {0};
        for(int i = 0; i < disk_size/BLOCKSIZE; i++){
            if(write(fd, zero_arr, BLOCKSIZE) != BLOCKSIZE){
                close(fd);
                return ERROR_RW;
            }
        }
    }

    //write to the next free slot, idx = disk_num
    for(disk_num = 0; disk_num < DISK_ARR_SIZE; disk_num++){
        if(disk_files[disk_num] == -1){
            disk_files[disk_num] = fd;
            disk_blocks[disk_num] = disk_size/BLOCKSIZE;
            return disk_num;
        }
    }
    close(fd);

    return ERROR_TOOMANYDISKS;
}

 /* self explanatory */
int closeDisk(int disk){

    table_init(); //makes sure it was set up
    //if disk num out of bounds or there's nothing to close, then return error
    if(disk < 0 || disk >= DISK_ARR_SIZE || disk_files[disk] == -1){
        return ERROR_NODISK;
    }

    close(disk_files[disk]);
    disk_files[disk] = -1;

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

    //reads entire block of blocksize bytes
    ssize_t bytes_read;
    int offset;
    init_table();
    if(disk < 0 || disk >= DISK_ARR_SIZE || disk_files[disk] == -1){
        return ERROR_NODISK;
    }
    if(bNum < 0 || bNum >= disk_blocks[disk]){ //bnum not in range, bnum doesn't match up with value
        return ERROR_MISMATCHBLOCK;
    }
    //bNum = logical block number, translate into byte offset
    offset = bNum*BLOCKSIZE;
    
    //seek to the offset number
    if(lseek(disk_files[disk], offset, SEEK_SET) < 0){
        perror("Seek failed");
        return ERROR_RW;
    }

    if(bytes_read = read(disk_files[disk], block, BLOCKSIZE) != BLOCKSIZE){
        return ERROR_RW;
    }

    return 0;

}

/* writeBlock() takes disk number ‘disk’ and logical block number ‘bNum’
and writes the content of the buffer ‘block’ to that location. ‘block’ must
be a buffer of BLOCKSIZE bytes long. Just as in readBlock(), writeBlock()
must translate the logical block bNum to the correct byte position in the
file. On success, it returns 0. -1 or smaller is returned if disk is not
available (i.e. hasn’t been opened) or any other failures. You must define
your own error code system. */
int writeBlock(int disk, int bNum, void *block){

    int offset;
    init_table();
    if(disk < 0 || disk >= DISK_ARR_SIZE || disk_files[disk] == -1){
        return ERROR_NODISK;
    }
    if(bNum < 0 || bNum >= disk_blocks[disk]){ //bnum not in range, bnum doesn't match up with value
        return ERROR_MISMATCHBLOCK;
    }
    //seek to the right location
    //bNum = logical block number, translate into byte offset
    offset = bNum*BLOCKSIZE;
    
    //seek to the offset number
    if(lseek(disk_files[disk], offset, SEEK_SET) < 0){
        perror("Seek failed");
        return ERROR_RW;
    }

    ssize_t written = write(disk_files[disk], block, BLOCKSIZE);
    if(!written){
        return ERROR_RW;
    }
    return 0;
        
}