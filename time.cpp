#include <iostream>
using namespace std;
#include <sys/time.h>
#include "time.h"
linux_time::linux_time()
{
    gettimeofday(&tv,NULL);
    time_t t=tv.tv_sec;
    localtime_r(&t,&stru_t);
}
long long linux_time::get_ms()
{
    gettimeofday(&tv,NULL);
    return tv.tv_sec*1000+tv.tv_usec/1000;
}
int linux_time::get_year()
{
    return stru_t.tm_year+1900;
}
int linux_time::get_mom()
{
    return stru_t.tm_mon+1;
}
int linux_time::get_day()
{
    return stru_t.tm_mday;
}
int linux_time::get_hour()
{
    return stru_t.tm_hour+8;
}
int linux_time::get_min()
{
    return stru_t.tm_min;
}
int linux_time::get_sec()
{
    return stru_t.tm_sec;
}
