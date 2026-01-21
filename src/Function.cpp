#include"Function.h"

void ReadFile(Instance *Inst)
{
   //default

   ifstream infile(Inst->File);
   if(!infile)
   {
      cout << "Cannot open the file!" << endl;
      exit(1);
   }
   infile >> Inst->num_cases;
   infile >> Inst->num_towers;
   infile >> Inst->num_users;
   infile >> Inst->num_pick;

   // infile >> Inst->mapx;
   // infile >> Inst->mapy;
   // infile >> Inst->R;
   // infile >> Inst->K;

   Inst->cases_weight.resize(Inst->num_cases);
   Inst->cases_baseprofit.resize(Inst->num_cases);
   // Inst->users_weight.resize(Inst->num_users);
   Inst->users_weight.resize(Inst->num_cases);
   for (int i = 0; i < Inst->num_cases; i++) {
      Inst->users_weight[i].resize(Inst->num_users);
   }

   for (int c = 0; c < Inst->num_cases; c++)
   {
      infile >> Inst->cases_weight[c];
      // cout << "**** 2 :" << Inst->cases_weight[c] << endl;
      infile >>Inst->cases_baseprofit[c];
      for (int j = 0; j < Inst->num_users; j++)
      {
         infile >> Inst->users_weight[c][j];
      }

   }

   // 用户和塔的系数
   Inst->towers_coef.resize(Inst->num_towers);
   Inst->users_coverage.resize(Inst->num_users);

   for (int i = 0; i < Inst->num_towers; i++)
   {
      infile >> Inst->towers_coef[i];
   }
   for (int i = 0; i < Inst->num_users; i++)
   {
      infile >> Inst->users_coverage[i];
   }

   Inst->towers.resize(Inst->num_towers);
   Inst->users.resize(Inst->num_users);
   // 获取用户和塔的坐标
   for(int i = 0; i< Inst->num_towers; i++)
   {
      infile >> Inst->towers[i].x;  
      infile >> Inst->towers[i].y;
      //  cout<< Inst->towers[i].x << " " <<Inst->towers[i].y << " "<< endl;
   }

   for(int i = 0; i< Inst->num_users; i++)
   {
      infile >> Inst->users[i].x;  
      infile >> Inst->users[i].y;
      //  infile >> Inst->users_weight[i];
      //  //TODO use 1.0
      //  Inst->users_weight[i] = 1.0;
   }

   auto compute_dist = [](double x1, double y1, double x2, double y2) {
      return std::sqrt((x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2));
   };

   int nt = Inst->num_towers;
   int nu = Inst->num_users;
   double radius = Inst->radius;//5.0;

   Inst->trans_t.resize(nt);
   Inst->trans_u.resize(nu);

   for(int i = 0; i< nt; i++)
   {
      for (int j = 0; j < nu; j++)
      {
         double dist = compute_dist(Inst->towers[i].x, Inst->towers[i].y,
               Inst->users[j].x, Inst->users[j].y);
         if (dist <= radius){
            Inst->trans_t[i].NbV.push_back(j);
            Inst->trans_u[j].NbV.push_back(i);
         }
      }
   }
   // for (int t = 0; t < nt; t++)
   // {
   //    cout << t << " "<< Inst->trans_t[t].NbV.size() <<": ";
   //    for (int i = 0; i < Inst->trans_t[t].NbV.size(); i++)
   //    {
   //       cout << Inst->trans_t[t].NbV[i] << " ";
   //    }
   //    cout<<endl;
   // }
   // for (int u = 0; u < nu; u++)
   // {
   //    cout <<u << " " << Inst->trans_u[u].NbV.size() << "[" << Inst->users_coverage[u]<<  "] : ";
   //    for (int i = 0; i < Inst->trans_u[u].NbV.size(); i++)
   //    {
   //       cout << Inst->trans_u[u].NbV[i] << " ";
   //    }
   //    cout<<endl;      
   // }
   //


   //debug check
   Inst->obj_ub = 0.0;
   Inst->obj_lb = 0.0;
   for (int c = 0; c < Inst->num_cases; c++)
   {
      double innerval = Inst->cases_baseprofit[c];
      for (int j = 0; j < nu; j++)
      {
         innerval += Inst->users_weight[c][j]; 
      }
      Inst->obj_ub += Inst->cases_weight[c] * (1.0  - exp(-innerval));
      Inst->obj_lb += Inst->cases_weight[c] * (1.0  - exp(-Inst->cases_baseprofit[c]));
   }
   
   return;
}







