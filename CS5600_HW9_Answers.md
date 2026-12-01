CS5600 Homework 9
Chapters 39 and 40

Chapter 39 (code)

I wrote four small C programs in chapter39/: mystat, myls, mytail, myfind. They were compiled on the Ubuntu VM with gcc -Wall. They use the calls from the chapter, not the real ls/stat/tail/find binaries.

1. mystat

mystat calls stat() on one path and prints size, blocks, inode, link count, mode, uid, gid, and whether it is a file or a directory.

On the VM I made an empty directory, then a subdirectory:

./mystat /tmp/hw9dir          Links: 2
mkdir /tmp/hw9dir/sub
./mystat /tmp/hw9dir          Links: 3
./mystat /tmp/hw9dir/sub      Links: 2
./mystat mystat.c             Links: 1  Type: regular file

A directory starts with two links: "." and the parent's "..". Each new subdirectory adds one link on the parent, because the child's ".." points at it. A regular file has one link unless someone ran link(). Mode 40775 was the directory; 100644 was the file.

2. myls

No flags: opendir/readdir and print names, including "." and "..". With -l: lstat each name and print type+perms, link count, owner, group, size. If there is no directory argument, getcwd() is used.

./myls
./myls -l
./myls -l /tmp/hw9dir

The long listing of /tmp/hw9dir showed sub as a directory with 2 links. That matches mystat.

3. mytail

Usage: ./mytail -n file. It open()s the file, fstat()s the size, lseek()s near the end, and reads a block at a time going backwards until it has seen n newlines. Then it prints from that point to EOF. It does not scan from byte 0.

printf '1\n2\n3\n4\n5\n6\n7\n8\n9\n10\n' > /tmp/hw9lines
./mytail -3 /tmp/hw9lines     printed 8 9 10
./mytail -1 /tmp/hw9lines     printed 10

4. myfind

Starts at cwd, or at the directory you pass. Prints that path, then opendir/readdir. For each name that is not "." or "..", it prints the path, lstat()s it, and if S_ISDIR it recurses. Skipping "." and ".." is what stops a loop.

./myfind /tmp/hw9dir
printed /tmp/hw9dir then /tmp/hw9dir/sub

./myfind
walked the chapter39 folder (the .c files and the binaries).


Chapter 40 (vsfs.py)

The simulator prints inode bitmap, inodes, data bitmap, and data. d is a directory, f is a file, a:-1 means no data block, r is the link count. A directory block looks like (.,0) (..,0) (name,inum). Empty creat does not take a data block. mkdir and write do. New inodes and data blocks are always the lowest numbered free slot.

1. Seeds 17-20, guess the operation

I ran seed 17 without -c, then with -c. The six ops were:

mkdir("/u");
creat("/a");
unlink("/a");
mkdir("/z");
mkdir("/s");
creat("/z/x");

mkdir("/u") allocated inode 1 and data block 1, and bumped the root link count from 2 to 3. creat("/a") was an empty file (a:-1), no new data block. unlink("/a") freed inode 2, which mkdir("/z") then reused. creat("/z/x") put the name (x,4) in /z's directory, not in root.

2. Reverse mode, seeds 21-24

python3 vsfs.py -n 6 -s 21 -r

You see the op and fill in the bitmaps. Seed 21:

mkdir("/o")           inode 1, data 1, root r:3
creat("/b")           inode 2, empty
creat("/o/q")         inode 3, name lives in /o, still empty
write to /b           lowest free data block 2, inode a:2, contents [m]
write to /o/q         data block 3, inode a:3, contents [j]
creat("/o/j")         inode 4, empty, listed in /o

Same allocation rule as Q1: lowest free inode, lowest free data block. I did not need all four seeds for that.

3. Very few data blocks

python3 vsfs.py -n 100 -s 1 -d 2 -p -c

Root already uses data block 0. mkdir("/n") takes the last data block, then the simulator prints "File system out of data blocks" and stops. So the file system only ever has tiny directories or empty files. mkdir and write/append that need a new block fail. Empty creat could still work; this sim just exits when data is full.

4. Very few inodes

python3 vsfs.py -n 100 -s 1 -i 2 -p -c

Root uses inode 0. mkdir("/n") needs another inode, there is none, so it prints "File system out of inodes" and stops. creat and mkdir fail. unlink could free an inode, but this run never gets that far. The tree stays basically just /.
