#include <iostream>
#include <fcntl.h>
using namespace std;
#include <sys/mman.h>
#include <unistd.h>
#include "fb.h"
int *fb::p_fb=NULL;
int fb::_h=600;
int fb::_w=1024;
fb::fb(int w,int h,const char* path)
{
    _w=w;_h=h;
    fd=open(path,O_RDWR);
    p_fb=(int*)mmap(NULL,_w*_h*4,PROT_READ|PROT_WRITE,MAP_SHARED,fd, 0);
}
int* fb::get_pfb()
{
    return p_fb;
}
fb::~fb()
{
    munmap(p_fb,_w*_h*4);
    close(fd);
}