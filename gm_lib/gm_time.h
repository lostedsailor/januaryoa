#ifndef TIME_HHH_H
#define TIME_HHH_H

#include"systemHeader.h"

#define TimeTotal 1000

enum enum_Time{
   time_total_time,
   time_lazy_sc,
   time_lazy_oa,
   time_lazy_oa2,
   time_lazy_benders,
   time_usrcut_sc,
   time_usrcut_oa,
   time_usrcut_oa2,
   time_usrcut_benders,
   //time_total_time,
   //time_addcons_usrdemand, 
   //time_addcons_usrdemand_split,

   //time_lazy_usrdemand,
   //time_lazy_usrdemand_split,
   //time_lazy_usrdemand_split2,
   //time_lazy_cover_1,
   //time_lazy_cover_2,
   //time_lazy_cover_3,
   //time_lazy_benders_1,
   //time_lazy_benders_2,

   //time_usrcut_usrdemand,
   //time_usrcut_usrdemand_split,
   //time_usrcut_usrdemand_split2,
   //time_usrcut_cover_1,
   //time_usrcut_cover_2,
   //time_usrcut_cover_3,
   //time_usrcut_benders_1,
   //time_usrcut_benders_2,

   //time_cover_2_lifting_1, 
};

class GmTime{
   public:
      double* timemid;
      int* status;
      double* timesum;

      int* number_added;

      void begin(enum_Time t);
      void end(enum_Time t);
      double get(enum_Time t);

      void number_add(enum_Time t, int num);
      int number_get(enum_Time t);

      GmTime()
      {
         timemid = new double[TimeTotal];
         timesum = new double[TimeTotal];
         status = new int[TimeTotal];
         number_added = new int[TimeTotal];
         for(int i=0; i<TimeTotal; i++)
         {
            timemid[i] = 0.0;
            timesum[i] = 0.0;
            status[i] = 0;
            number_added[i] = 0;
         }
      }

      ~GmTime()
      {
         delete[] timemid;
         delete[] timesum;
         delete[] status;
         delete[] number_added;
      }

};

#endif
