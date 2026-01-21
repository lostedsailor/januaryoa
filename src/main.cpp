#include"../gm_lib/lgm.h"
#include"../gm_lib/gm_color.h"
#include"mcl_data.h"
#include"Function.h"
#include <chrono>
#include"MCL.h"
#include <cassert>

int main(int argc, char** argv)
{
   if (argc <= 2) 
   {
      printf("Input file\n");
      return 0;
   };

   GmColor pcolor;
   GmTime gm_time;


   pcolor.yellow("argc = %d", argc);
   for(int i=0; i<argc; i++)
   {
      cout << argv[i] <<endl;
   }

   Instance Inst;
   Inst.pcolor = &pcolor;
   Inst.gm_time = &gm_time;
   Inst.File = new char[1000];

   Inst.pcolor->yellow("Strcpy ....");
   // strcpy(Inst.File, argv[1]); /* File name */
   // std::cout << "Generated filename: " << Inst.File << std::endl;

   string file_name = argv[1];
   int nc = atoi(argv[2]);
   int nt = atoi(argv[3]);
   int nu = atoi(argv[4]);
   int npick = atoi(argv[5]);
   int seed  = atoi(argv[6]);
   int flag = atoi(argv[7]);
   int lazy_eps = atof(argv[8]);
   int user_eps  = atof(argv[9]);
   int user_max  = atoi(argv[10]);
   int radius = atof(argv[11]);

   Inst.lazy_eps = lazy_eps;
   Inst.user_eps = user_eps;
   Inst.user_max = user_max;
   Inst.radius = radius;


   cout << Inst.lazy_eps << " " << Inst.user_eps << " " << Inst.user_max << " " << Inst.radius << endl;

   cout << "# "<< file_name <<endl;

   ostringstream filename;
   filename << file_name;
   //filename << "_" << nc;
   //filename << "_" << nt;
   //filename << "_" << nu;
   //filename << "_" << npick;
   //filename << "_" << seed;

   strcpy(Inst.File, filename.str().c_str());
   std::cout << "Generated filename: " << Inst.File << std::endl;
   std::cout << "method: " << flag << std::endl;
   Inst.pcolor->yellow("Readfile ....");
   ReadFile(&Inst);
   
   Inst.gm_time->begin(time_total_time);
   if (flag == 1) // 1 sm
   {
      Inst.pcolor->yellow("Build SM model ....");
      // BuildsmModel(&Inst);
      BuildoaModel(&Inst);
      pcolor.yellow("Solve MCL model ....");
      SolvesmModel(&Inst);
   }
   else if (flag == 2) // 2 oa
   {
      pcolor.yellow("Build MCL model ....");
      Inst.pcolor->yellow("Build OA model ....");
      // BuildsmModel(&Inst);
      BuildoaModel(&Inst);

      pcolor.yellow("Solve MCL model ....");
      // SolvesmModel(&Inst);
      SolveoaModel(&Inst);
   }
   else if (flag == 3) // 3 oa2
   {
      pcolor.yellow("Build MCL model ....");
      Inst.pcolor->yellow("Build OA2 model ....");
      Buildoa2Model(&Inst);

      pcolor.yellow("Solve MCL model ....");
      Solveoa2Model(&Inst);
   }
   else if (flag == 4) // 4 oa+benders
   {
      pcolor.yellow("Build MCL model ....");
      Inst.pcolor->yellow("Build OA2 benders model ....");
      Buildoa2BendersModel(&Inst);

      pcolor.yellow("Solve MCL model ....");
      Solveoa2BendersModel(&Inst);

   }
   Inst.gm_time->end(time_total_time);

   printf("[main] obj lbub = %.6f %.6f\n", Inst.obj_lb, Inst.obj_ub);

   printf("[main] sc  addnum = %d\n", Inst.gm_time->number_get(time_lazy_sc));
   printf("[main] oa1 addnum = %d\n", Inst.gm_time->number_get(time_lazy_oa));
   printf("[main] oa2 addnum = %d\n", Inst.gm_time->number_get(time_lazy_oa2));
   printf("[main] ben addnum = %d\n", Inst.gm_time->number_get(time_lazy_benders));

   printf("[main] uc_sc  addnum = %d\n", Inst.gm_time->number_get(time_usrcut_sc));
   printf("[main] uc_oa1 addnum = %d\n", Inst.gm_time->number_get(time_usrcut_oa));
   printf("[main] uc_oa2 addnum = %d\n", Inst.gm_time->number_get(time_usrcut_oa2));
   printf("[main] uc_ben addnum = %d\n", Inst.gm_time->number_get(time_usrcut_benders));

   printf("[main] Total time = %.2f s\n", Inst.gm_time->get(time_total_time));

   printf("hashnfe %.6f %.2f %.2f %.2f %.2f %.2f %.2f %.2f %.2f %.2f %d %d %d %d %d %d %d %d\n",
      Inst.obj_ub,
      Inst.gm_time->get(time_total_time),
      Inst.gm_time->get(time_lazy_sc),
      Inst.gm_time->get(time_lazy_oa),
      Inst.gm_time->get(time_lazy_oa2),
      Inst.gm_time->get(time_lazy_benders),
      Inst.gm_time->get(time_usrcut_sc),
      Inst.gm_time->get(time_usrcut_oa),
      Inst.gm_time->get(time_usrcut_oa2),
      Inst.gm_time->get(time_usrcut_benders),
      Inst.gm_time->number_get(time_lazy_sc),
      Inst.gm_time->number_get(time_lazy_oa),
      Inst.gm_time->number_get(time_lazy_oa2),
      Inst.gm_time->number_get(time_lazy_benders),
      Inst.gm_time->number_get(time_usrcut_sc),
      Inst.gm_time->number_get(time_usrcut_oa),
      Inst.gm_time->number_get(time_usrcut_oa2),
      Inst.gm_time->number_get(time_usrcut_benders)
   );

   pcolor.yellow("Clean MCL model ....");
   CleansmModel(&Inst);


   delete[] Inst.File;
   return 0;
}

















