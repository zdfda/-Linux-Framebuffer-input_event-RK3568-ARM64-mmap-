#ifndef TIME_H
#define TIME_H
class linux_time{
public:
    struct timeval tv;
    struct tm stru_t;
    linux_time();
    long long get_ms();
    int get_year();
    int get_mom();
    int get_day();
    int get_hour();
    int get_min();
    int get_sec();
private:
    int ms;
    int year,mom,day,hour,min,sec;
};
#endif