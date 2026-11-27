#include <iostream>
#include <fcntl.h>
using namespace std;
#include <sys/mman.h>
#include <unistd.h>
#include "env.h"
#include "fb.h"
#include "control_forward.h"
#include <thread>
#include <sys/stat.h>
#include "time.h"
bool run_fun1=true;
FILE* fp;
void fun1()
{
    touch touch1("/dev/input/event6");
    while(run_fun1)
    {
        touch1.up_forword();
    }
}
int flag=0;
void fun2_ctrol()
{
    int a;
    while(1)
    {
        cout<<"8-上 4-左 2-下 6-右 0-退出 5-暂停"<<endl;
        scanf("%d",&a);
        while(getchar()!='\n');
        switch (a)
        {
            case 8:
                if(flag==3){break;}
                touch::set_forword(1);
                flag=1;
                break;
            case 4:
                if(flag==4){break;}
                touch::set_forword(2);
                flag=2;
                break;     
            case 2:
                if(flag==1){break;}
                touch::set_forword(3);
                flag=3;
                break;
            case 6:
                if(flag==2){break;}
                touch::set_forword(4);
                flag=4;
                break; 
            case 5:
                if(touch::get_forward()!=5)
                {
                    flag=touch::get_forward();
                    touch::set_forword(5);
                }
                else{touch::set_forword(flag);flag=0;}
                break;
            case 0:
                return;
            default:
            cout<<"输入错误"<<endl;
            break;    
        }
    }
}
void fun2()
{
    int a;
  
    while(1)
    {
        cout<<"1-暂停 2-终端控制 3-查看历史记录 4-清空记录"<<endl;  
        scanf("%d",&a);
        while(getchar()!='\n');
        switch (a)
        {
        case 1:
            if(touch::get_forward()!=5)
            {
                flag=touch::get_forward();
                touch::set_forword(5);
            }
            else{touch::set_forword(flag);flag=0;}
            break;
        case 2:
            run_fun1=false;
            fun2_ctrol();
            run_fun1=true;
            break;
        case 3: 
            while(1)
            {
                 char buf[256]={0};
                if(fscanf(fp,"%255s",buf)==-1){break;}
                cout<<buf<<endl;
            }
            break;
        case 4:
            fclose(fp);
            fp=fopen("snap.log/score","w+");
            break;
        default:
            cout<<"输入错误"<<endl;
            break;
        }
    }
}
int main()
{
    mkdir("snap.log",0755);
    fp=fopen("snap.log/score","a+");
    fb fb0(1024,600,"/dev/fb0");
    std::thread t(fun1);
    std::thread t2(fun2);
    env a;
    while(a.env_updata()==0)
    {
        
    }
    cout<<"game end"<<endl;
    fprintf(fp,"%d/%d/%d~~~%d:%d:%dscore:%d\n",linux_time().get_year(),linux_time().get_mom(),linux_time().get_day(),
    linux_time().get_hour(),linux_time().get_min(),linux_time().get_sec(),a.get_score());
    pthread_cancel(t.native_handle());
    t.join();
    pthread_cancel(t2.native_handle());
    t2.join();
    fclose(fp);
}