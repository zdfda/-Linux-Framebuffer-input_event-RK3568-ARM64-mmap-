#ifndef FB_H
#define FB_H

class fb{
public:
    static int* p_fb;
    static int _w,_h;
    fb(int w=1024,int h=600,const char* path="/dev/fb0");
    int* get_pfb();
    ~fb();
private:
    int fd;
};
#endif