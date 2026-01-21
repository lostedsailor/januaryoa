#include"gm_time.h"

void GmTime::begin(enum_Time t)
{
    if(status[t] == 1)
    {
      printf("[time] fatal error! time %d is going\n", t);
      getchar();
    }
    struct timeval start;
    gettimeofday(&start, NULL);
    double moment = start.tv_sec + start.tv_usec / 1000000.0;
    timemid[t] = moment;
    status[t] = 1;

    return;
}

void GmTime::end(enum_Time t)
{
   if(status[t] == 0)
   {
      printf("[time] fatal error! no record of time  %d \n", t);
      getchar();
   }
   struct timeval start;
   gettimeofday(&start, NULL);
   double moment = start.tv_sec + start.tv_usec / 1000000.0;

   timesum[t] += (moment - timemid[t]);
   status[t] = 0;

   return;
}

double GmTime::get(enum_Time t)
{
   if(status[t] == 0)
   {
      return timesum[t];
   }
   else
   {
      struct timeval start;
      gettimeofday(&start, NULL);
      double moment = start.tv_sec + start.tv_usec / 1000000.0;
      return timesum[t] + moment - timemid[t];
   }

}

void GmTime::number_add(enum_Time t, int num)
{
   number_added[t] += num;
   return;
}

int GmTime::number_get(enum_Time t)
{
   return number_added[t]; 
}












