#include <string>
#include <iostream>
#include <exception>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <linux/input.h>
#include "control_forward.h"
#include <mutex>
using namespace std;
std::mutex touch::mtx;
int touch::_forward=4;
touch::touch(string name):_name{name}
{
    _fd=open(_name.c_str(),O_RDWR);
}
touch::~touch()
{
    close(_fd);
}
void touch::up_forword()
{
    struct input_event event;
    int start_x=-1,start_y=-1;
    int end_x=-1,end_y=-1;
    while(1)
    {
        int r=read(_fd,&event,sizeof(event));
        if(event.type==EV_ABS&&event.code==ABS_X)
        {
            if(start_x==-1)
            start_x=event.value;
            end_x=event.value;
        }else if(event.type==EV_ABS&&event.code==ABS_Y)
        {
            if(start_y==-1)
            start_y=event.value;
            end_y=event.value;
        }else if(event.type==EV_KEY&&event.code==BTN_TOUCH&&event.value==0)
        {
            break;
        }
    }
    int xz=start_x-end_x,yz=start_y-end_y;
    mtx.lock();
    if(abs(xz)>abs(yz))
    {
        if(xz<0){if(_forward!=2)_forward=4;}
        else{if(_forward!=4)_forward=2;}
    }else
    {
        if(yz<0){if(_forward!=1)_forward=3;}
        else{if(_forward!=3)_forward=1;}   
    }
    mtx.unlock();
}
int touch::get_forward()
{
    mtx.lock();
    int a=_forward;
    mtx.unlock();
    return a;
}
void touch::set_forword(int a)
{
    mtx.lock();
   _forward=a;
   mtx.unlock();
}