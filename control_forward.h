#ifndef CONTROL_FORWARD
#define CONTROL_FORWARD
#include <iostream>
#include <mutex>
using namespace std;
class touch{
public:
        static mutex mtx;
        touch(string name="/dev/input/event6");
        ~touch();
        void up_forword();
        static int get_forward();
        static void set_forword(int a);
private:
    int _fd;
    string _name;  
    static int _forward;
};


#endif
