#include"MCL.h"
#include"../gm_lib/gm_time.h"

using namespace std;

bool compare(const Pos& a, const Pos& b) {
   if (a.x != b.x) {
      return a.x < b.x; // 按照 x 从小到大排序
   }
   return a.y < b.y; // 如果 x 相同，按照 y 从小到大排序
}


void BuildsmModel(Instance *Inst)
{ 
   int nc = Inst->num_cases;
   int nt = Inst->num_towers;
   int nu = Inst->num_users; 
   int NumVar = nt + nu + nc; // 先塔后人, 最后case

   GmColor pcolor; 
   Inst->RelaxSol = new double[NumVar];
   Inst->OptSol = new double[ NumVar];/* The optimal solution within timelimit */

   pcolor.red("[MCL]buildmodel 1 ");

   // for(int j=0; j<nu; j++)
   // {
   //    //Inst->trans_u[j].value = Inst->users_weight[j];
   //    Inst->trans_u[j].value = 1.0;
   // }

   pcolor.red("[MCL]buildmodel 2 ");
   /* Open the environment */
   Inst->CPXEnvMCL=CPXopenCPLEX(&(Inst->CPXStatus));
   if(Inst->CPXStatus)
   {
      cout << "[CEP] Open CPX error" <<endl;
   }
   /* Open the pointer to the problem */
   Inst->CPXLpMCL=CPXcreateprob(Inst->CPXEnvMCL,&(Inst->CPXStatus),"MCL");
   if(Inst->CPXStatus)
   {
      cout << "Open CPX error" <<endl;
   }

   pcolor.red("[sm]buildmodel 3 ");
   
   // cout<< nc << " "<< nt << " " << nu << " " << NumVar  << endl;

   double* Obj = new double[NumVar];
   double* Lb = new double[NumVar];
   double* Ub = new double[NumVar];
   char* TypeVar = new char[NumVar];
   char** NameVar = new char*[NumVar];

   for(int i = 0; i < NumVar; i++)
   {
      if(i < nt+nu){
         TypeVar[i] = 'B';
         NameVar[i]=new char[100];
         Lb[i] = 0.0;
         Ub[i] = 1.0;
      }

      if(i < nt)
      {
         sprintf(NameVar[i], "t_%d", i);
         Obj[i] = 0;
      }
      else if (i < nt+nu)
      {
         sprintf(NameVar[i], "u_%d", i - nt);
         Obj[i] = 0;
         // Obj[i] = 1;
         //Obj[i] = Inst->users_weight[i];
      }
      else
      {
         TypeVar[i] = 'C';
         NameVar[i]=new char[100];
         Lb[i] = 0.0;
         Ub[i] = 1e16;
         sprintf(NameVar[i], "w_%d", i);
         Obj[i] = Inst->cases_weight[i-nt-nu];
      }
   }

   Inst->CPXStatus=CPXnewcols(Inst->CPXEnvMCL, Inst->CPXLpMCL, NumVar, Obj, Lb, Ub, TypeVar, NameVar);
   assert(!Inst->CPXStatus);

   pcolor.red("[MCL]buildmodel 4 ");

   delete []Obj;
   delete []Lb;
   delete []Ub;
   delete []TypeVar;

   for(int i = 0; i < NumVar; i++)
   {
      delete []NameVar[i];
   }
   delete []NameVar;


   /* Set the objective function in the minimization form */
   CPXchgobjsen(Inst->CPXEnvMCL,Inst->CPXLpMCL,CPX_MAX);

   //基数约束
   char Sense = 'L'; /* Set the constraint sense ">=" */
   int BeginPos = 0; // 直接用0以后
   int* ConsInd = new int[nt];
   double* ConsVal = new double[nt];
   double Lrhs = Inst->num_pick;

   for(int i=0; i < nt; i++)
   {
      ConsInd[i] = i;
      ConsVal[i] = 1.0;
   }
   // ...
   // 0 需要添加新 列 的数量
   // 1 需要添加新 行 的数量
   // Inst->NumEdge2 指定添加行的非零元总数
   // ...
   Inst->CPXStatus=CPXaddrows(Inst->CPXEnvMCL,Inst->CPXLpMCL,0,1,nt,&Lrhs,&Sense,&BeginPos,ConsInd,ConsVal,NULL,NULL);
   delete[] ConsInd;
   delete[] ConsVal;

   // 覆盖约束: 次模割不需要
   // for(int user = 0; user < nu; user++)
   // {
   //    Sense  = 'G';
   //    BeginPos = 0;
   //    int nzero = Inst->trans_u[user].NbV.size() + 1;
   //    //pcolor.purple("[buildmclmodel] nzero = %d", nzero);
   //    int* ConsInd = new int[nzero];
   //    double* ConsVal = new double[nzero];
   //    double Lrhs = 0;
   //    for(int i=0; i < nzero -1; i++)
   //    {
   //       ConsInd[i] = Inst->trans_u[user].NbV[i]; 
   //       ConsVal[i] = 1.0;
   //    }
   //    ConsInd[nzero - 1] = nt  + user;
   //    // ConsVal[nzero - 1] = -1.0; // yff
   //    ConsVal[nzero - 1] = -Inst->users_coverage[user]; 
   //    Inst->CPXStatus=CPXaddrows(Inst->CPXEnvMCL,Inst->CPXLpMCL,0,1,nzero,&Lrhs,&Sense,&BeginPos,ConsInd,ConsVal,NULL,NULL);
   //    delete[] ConsInd;
   //    delete[] ConsVal;
   // }

   printf("[CEP BuildcepModel] finish set main pro to Cplex\n");
   CPXwriteprob(Inst->CPXEnvMCL, Inst->CPXLpMCL, "qwer.lp", "LP");

}

void BuildoaModel(Instance *Inst)
{ 
   Inst->pcolor->pink("   BuildoaModel");
   int nc = Inst->num_cases;
   int nt = Inst->num_towers;
   int nu = Inst->num_users; 
   int NumVar = nt + nu + nc; // 先塔后人, 最后case

   GmColor pcolor; 
   Inst->RelaxSol = new double[NumVar];
   Inst->OptSol = new double[ NumVar];/* The optimal solution within timelimit */

   pcolor.red("[MCL]buildmodel 1 ");

   // for(int j=0; j<nu; j++)
   // {
   //    //Inst->trans_u[j].value = Inst->users_weight[j];
   //    Inst->trans_u[j].value = 1.0;
   // }

   pcolor.red("[MCL]buildmodel 2 ");
   /* Open the environment */
   Inst->CPXEnvMCL=CPXopenCPLEX(&(Inst->CPXStatus));
   if(Inst->CPXStatus)
   {
      cout << "[CEP] Open CPX error" <<endl;
   }
   /* Open the pointer to the problem */
   Inst->CPXLpMCL=CPXcreateprob(Inst->CPXEnvMCL,&(Inst->CPXStatus),"MCL");
   if(Inst->CPXStatus)
   {
      cout << "Open CPX error" <<endl;
   }

   pcolor.red("[sm]buildmodel 3 ");
   
   // cout<< nc << " "<< nt << " " << nu << " " << NumVar  << endl;

   double* Obj = new double[NumVar];
   double* Lb = new double[NumVar];
   double* Ub = new double[NumVar];
   char* TypeVar = new char[NumVar];
   char** NameVar = new char*[NumVar];

   for(int i = 0; i < NumVar; i++)
   {
      if(i < nt+nu){
         TypeVar[i] = 'B';
         NameVar[i]=new char[100];
         Lb[i] = 0.0;
         Ub[i] = 1.0;
      }

      if(i < nt)
      {
         sprintf(NameVar[i], "t_%d", i);
         Obj[i] = 0;
      }
      else if (i < nt+nu)
      {
         sprintf(NameVar[i], "u_%d", i - nt);
         Obj[i] = 0;
         // Obj[i] = 1;
         //Obj[i] = Inst->users_weight[i];
      }
      else
      {
         // cout << "******** " << Inst->cases_weight[i-nt-nu] << endl;
         TypeVar[i] = 'C';
         NameVar[i]=new char[100];
         Lb[i] = 0.0;
         Ub[i] = 1e16;
         sprintf(NameVar[i], "w_%d", i);
         Obj[i] = Inst->cases_weight[i-nt-nu];

      }
   }

   Inst->CPXStatus=CPXnewcols(Inst->CPXEnvMCL, Inst->CPXLpMCL, NumVar, Obj, Lb, Ub, TypeVar, NameVar);
   assert(!Inst->CPXStatus);

   pcolor.red("[MCL]buildmodel 4 oa");

   delete []Obj;
   delete []Lb;
   delete []Ub;
   delete []TypeVar;

   for(int i = 0; i < NumVar; i++)
   {
      delete []NameVar[i];
   }
   delete []NameVar;


   /* Set the objective function in the minimization form */
   CPXchgobjsen(Inst->CPXEnvMCL,Inst->CPXLpMCL,CPX_MAX);

   //基数约束
   char Sense = 'L'; /* Set the constraint sense ">=" */
   int BeginPos = 0; // 直接用0以后
   int* ConsInd = new int[nt];
   double* ConsVal = new double[nt];
   double Lrhs = Inst->num_pick;

   for(int i=0; i < nt; i++)
   {
      ConsInd[i] = i;
      ConsVal[i] = 1.0;
   }
   // ...
   // 0 需要添加新 列 的数量
   // 1 需要添加新 行 的数量
   // Inst->NumEdge2 指定添加行的非零元总数
   // ...
   Inst->CPXStatus=CPXaddrows(Inst->CPXEnvMCL,Inst->CPXLpMCL,0,1,nt,&Lrhs,&Sense,&BeginPos,ConsInd,ConsVal,NULL,NULL);
   delete[] ConsInd;
   delete[] ConsVal;

   // 覆盖约束: 次模割不需要, 纯oa要
   for(int user = 0; user < nu; user++)
   {
      Sense  = 'G';
      BeginPos = 0;
      int nzero = Inst->trans_u[user].NbV.size() + 1;
      //pcolor.purple("[buildmclmodel] nzero = %d", nzero);
      int* ConsInd = new int[nzero];
      double* ConsVal = new double[nzero];
      double Lrhs = 0;
      for(int i=0; i < nzero -1; i++)
      {
         ConsInd[i] = Inst->trans_u[user].NbV[i]; 
         ConsVal[i] = 1.0;
      }
      ConsInd[nzero - 1] = nt  + user;
      // ConsVal[nzero - 1] = -1.0; // yff
      ConsVal[nzero - 1] = -Inst->users_coverage[user]; 
      Inst->CPXStatus=CPXaddrows(Inst->CPXEnvMCL,Inst->CPXLpMCL,0,1,nzero,&Lrhs,&Sense,&BeginPos,ConsInd,ConsVal,NULL,NULL);
      // cout << nzero <<":";
      // for (int i = 0; i < nzero; i++)
      // {
      //    cout << ConsInd[i] << " ";
      // }
      // cout << endl;
      

      delete[] ConsInd;
      delete[] ConsVal;
   }

   printf("[CEP BuildcepModel] finish set main pro to Cplex\n");
   CPXwriteprob(Inst->CPXEnvMCL, Inst->CPXLpMCL, "qwer.lp", "LP");


}

void Buildoa2Model(Instance *Inst)
{ 
   Inst->pcolor->pink("   BuildoaModel");
   int nc = Inst->num_cases;
   int nc2 = Inst->num_cases;
   int nt = Inst->num_towers;
   int nu = Inst->num_users; 
   int NumVar = nt + nu + nc + nc2; // 先塔后人, 最后case_w, case_eta

   GmColor pcolor; 
   Inst->RelaxSol = new double[NumVar];
   Inst->OptSol = new double[ NumVar];/* The optimal solution within timelimit */

   pcolor.red("[MCL]buildmodel 1 ");

   // for(int j=0; j<nu; j++)
   // {
   //    //Inst->trans_u[j].value = Inst->users_weight[j];
   //    Inst->trans_u[j].value = 1.0;
   // }

   pcolor.red("[MCL]buildmodel 2 ");
   /* Open the environment */
   Inst->CPXEnvMCL=CPXopenCPLEX(&(Inst->CPXStatus));
   if(Inst->CPXStatus)
   {
      cout << "[CEP] Open CPX error" <<endl;
   }
   /* Open the pointer to the problem */
   Inst->CPXLpMCL=CPXcreateprob(Inst->CPXEnvMCL,&(Inst->CPXStatus),"MCL");
   if(Inst->CPXStatus)
   {
      cout << "Open CPX error" <<endl;
   }

   pcolor.red("[sm]buildmodel 3 ");
   
   // cout<< nc << " "<< nt << " " << nu << " " << NumVar  << endl;

   double* Obj = new double[NumVar];
   double* Lb = new double[NumVar];
   double* Ub = new double[NumVar];
   char* TypeVar = new char[NumVar];
   char** NameVar = new char*[NumVar];

   for(int i = 0; i < NumVar; i++)
   {
      if(i < nt+nu){
         TypeVar[i] = 'B';
         NameVar[i]=new char[100];
         Lb[i] = 0.0;
         Ub[i] = 1.0;
      }

      if(i < nt)
      {
         sprintf(NameVar[i], "t_%d", i);
         Obj[i] = 0;
      }
      else if (i < nt+nu)
      {
         sprintf(NameVar[i], "u_%d", i - nt);
         Obj[i] = 0;
         // Obj[i] = 1;
         //Obj[i] = Inst->users_weight[i];
      }
      else if (i < nt+nu+nc)
      {
         // cout << "******** " << Inst->cases_weight[i-nt-nu] << endl;
         TypeVar[i] = 'C';
         NameVar[i]=new char[100];
         Lb[i] = 0.0;
         Ub[i] = 1e16;
         sprintf(NameVar[i], "w_%d", i);
         Obj[i] = Inst->cases_weight[i-nt-nu];

      }
      else
      {
         // cout << "******** " << Inst->cases_weight[i-nt-nu] << endl;
         TypeVar[i] = 'C';
         NameVar[i]=new char[100];
         Lb[i] = 0.0;
         Ub[i] = 1e16;
         sprintf(NameVar[i], "eta_%d", i);
         Obj[i] =0;

      }
   }

   Inst->CPXStatus=CPXnewcols(Inst->CPXEnvMCL, Inst->CPXLpMCL, NumVar, Obj, Lb, Ub, TypeVar, NameVar);
   assert(!Inst->CPXStatus);

   pcolor.red("[MCL]buildmodel 4 oa");

   delete []Obj;
   delete []Lb;
   delete []Ub;
   delete []TypeVar;

   for(int i = 0; i < NumVar; i++)
   {
      delete []NameVar[i];
   }
   delete []NameVar;


   /* Set the objective function in the minimization form */
   CPXchgobjsen(Inst->CPXEnvMCL,Inst->CPXLpMCL,CPX_MAX);

   //基数约束
   char Sense = 'L'; /* Set the constraint sense ">=" */
   int BeginPos = 0; // 直接用0以后
   int* ConsInd = new int[nt];
   double* ConsVal = new double[nt];
   double Lrhs = Inst->num_pick;

   for(int i=0; i < nt; i++)
   {
      ConsInd[i] = i;
      ConsVal[i] = 1.0;
   }
   // ...
   // 0 需要添加新 列 的数量
   // 1 需要添加新 行 的数量
   // Inst->NumEdge2 指定添加行的非零元总数
   // ...
   Inst->CPXStatus=CPXaddrows(Inst->CPXEnvMCL,Inst->CPXLpMCL,0,1,nt,&Lrhs,&Sense,&BeginPos,ConsInd,ConsVal,NULL,NULL);
   delete[] ConsInd;
   delete[] ConsVal;

   // 覆盖约束: 次模割不需要, 纯oa要
   for(int user = 0; user < nu; user++)
   {
      Sense  = 'G';
      BeginPos = 0;
      int nzero = Inst->trans_u[user].NbV.size() + 1;
      //pcolor.purple("[buildmclmodel] nzero = %d", nzero);
      int* ConsInd = new int[nzero];
      double* ConsVal = new double[nzero];
      double Lrhs = 0;
      for(int i=0; i < nzero -1; i++)
      {
         ConsInd[i] = Inst->trans_u[user].NbV[i]; 
         ConsVal[i] = 1.0;
      }
      ConsInd[nzero - 1] = nt  + user;
      // ConsVal[nzero - 1] = -1.0; // yff
      ConsVal[nzero - 1] = -Inst->users_coverage[user]; 
      Inst->CPXStatus=CPXaddrows(Inst->CPXEnvMCL,Inst->CPXLpMCL,0,1,nzero,&Lrhs,&Sense,&BeginPos,ConsInd,ConsVal,NULL,NULL);
      // cout << nzero <<":";
      // for (int i = 0; i < nzero; i++)
      // {
      //    cout << ConsInd[i] << " ";
      // }
      // cout << endl;
      

      delete[] ConsInd;
      delete[] ConsVal;
   }


   // eta <= sum akj + dk
   for(int c = 0; c < nc; c++)
   {
      Sense  = 'G';
      BeginPos = 0;
      int nzero = nu + 1;
      //pcolor.purple("[buildmclmodel] nzero = %d", nzero);
      int* ConsInd = new int[nzero];
      double* ConsVal = new double[nzero];
      double Lrhs = -Inst->cases_baseprofit[c];
      for(int i=0; i < nzero -1; i++)
      {
         ConsInd[i] = nt+i; 
         ConsVal[i] = Inst->users_weight[c][i];
      }
      ConsInd[nzero - 1] = nt  +  nu + nc +c;
      ConsVal[nzero - 1] = -1; 
      Inst->CPXStatus=CPXaddrows(Inst->CPXEnvMCL,Inst->CPXLpMCL,0,1,nzero,&Lrhs,&Sense,&BeginPos,ConsInd,ConsVal,NULL,NULL);
      // cout << nzero <<":";
      // for (int i = 0; i < nzero; i++)
      // {
      //    cout << ConsInd[i] << " ";
      // }
      // cout << endl;
      

      delete[] ConsInd;
      delete[] ConsVal;
   }


   printf("[CEP BuildcepModel] finish set main pro to Cplex\n");
   CPXwriteprob(Inst->CPXEnvMCL, Inst->CPXLpMCL, "qwer.lp", "LP");

}


void Buildoa2BendersModel(Instance *Inst)
{ 
   Inst->pcolor->pink("   BuildoaModel");
   int nc = Inst->num_cases;
   int nc2 = Inst->num_cases;
   int nt = Inst->num_towers;
   int nu = Inst->num_users; 
   int NumVar = nt + nu + nc + nc2; // 先塔后人, 最后case_w, case_eta

   GmColor pcolor; 
   Inst->RelaxSol = new double[NumVar];
   Inst->OptSol = new double[ NumVar];/* The optimal solution within timelimit */

   pcolor.red("[MCL]buildmodel 1 ");

   // for(int j=0; j<nu; j++)
   // {
   //    //Inst->trans_u[j].value = Inst->users_weight[j];
   //    Inst->trans_u[j].value = 1.0;
   // }

   pcolor.red("[MCL]buildmodel 2 ");
   /* Open the environment */
   Inst->CPXEnvMCL=CPXopenCPLEX(&(Inst->CPXStatus));
   if(Inst->CPXStatus)
   {
      cout << "[CEP] Open CPX error" <<endl;
   }
   /* Open the pointer to the problem */
   Inst->CPXLpMCL=CPXcreateprob(Inst->CPXEnvMCL,&(Inst->CPXStatus),"MCL");
   if(Inst->CPXStatus)
   {
      cout << "Open CPX error" <<endl;
   }

   pcolor.red("[sm]buildmodel 3 ");
   
   // cout<< nc << " "<< nt << " " << nu << " " << NumVar  << endl;

   double* Obj = new double[NumVar];
   double* Lb = new double[NumVar];
   double* Ub = new double[NumVar];
   char* TypeVar = new char[NumVar];
   char** NameVar = new char*[NumVar];

   for(int i = 0; i < NumVar; i++)
   {
      if(i < nt){
         TypeVar[i] = 'B';
         NameVar[i]=new char[100];
         Lb[i] = 0.0;
         Ub[i] = 1.0;
      }
      else if(i < nt+nu){
         TypeVar[i] = 'C';
         NameVar[i]=new char[100];
         Lb[i] = 0.0;
         Ub[i] = 1.0;
      }

      if(i < nt)
      {
         sprintf(NameVar[i], "t_%d", i);
         Obj[i] = 0;
      }
      else if (i < nt+nu)
      {
         sprintf(NameVar[i], "u_%d", i - nt);
         Obj[i] = 0;
         // Obj[i] = 1;
         //Obj[i] = Inst->users_weight[i];
      }
      else if (i < nt+nu+nc)
      {
         // cout << "******** " << Inst->cases_weight[i-nt-nu] << endl;
         TypeVar[i] = 'C';
         NameVar[i]=new char[100];
         Lb[i] = 0.0;
         Ub[i] = 1e16;
         sprintf(NameVar[i], "w_%d", i);
         Obj[i] = Inst->cases_weight[i-nt-nu];

      }
      else
      {
         // cout << "******** " << Inst->cases_weight[i-nt-nu] << endl;
         TypeVar[i] = 'C';
         NameVar[i]=new char[100];
         Lb[i] = 0.0;
         Ub[i] = 1e16;
         sprintf(NameVar[i], "eta_%d", i);
         Obj[i] =0;

      }
   }

   Inst->CPXStatus=CPXnewcols(Inst->CPXEnvMCL, Inst->CPXLpMCL, NumVar, Obj, Lb, Ub, TypeVar, NameVar);
   assert(!Inst->CPXStatus);

   pcolor.red("[MCL]buildmodel 4 oa");

   delete []Obj;
   delete []Lb;
   delete []Ub;
   delete []TypeVar;

   for(int i = 0; i < NumVar; i++)
   {
      delete []NameVar[i];
   }
   delete []NameVar;


   /* Set the objective function in the minimization form */
   CPXchgobjsen(Inst->CPXEnvMCL,Inst->CPXLpMCL,CPX_MAX);

   //基数约束
   char Sense = 'L'; /* Set the constraint sense ">=" */
   int BeginPos = 0; // 直接用0以后
   int* ConsInd = new int[nt];
   double* ConsVal = new double[nt];
   double Lrhs = Inst->num_pick;

   for(int i=0; i < nt; i++)
   {
      ConsInd[i] = i;
      ConsVal[i] = 1.0;
   }
   // ...
   // 0 需要添加新 列 的数量
   // 1 需要添加新 行 的数量
   // Inst->NumEdge2 指定添加行的非零元总数
   // ...
   Inst->CPXStatus=CPXaddrows(Inst->CPXEnvMCL,Inst->CPXLpMCL,0,1,nt,&Lrhs,&Sense,&BeginPos,ConsInd,ConsVal,NULL,NULL);
   delete[] ConsInd;
   delete[] ConsVal;

   // 覆盖约束: oa+benders 不用
   
   // // eta <= sum akj + dk oa+benders 不用 

   printf("[CEP BuildcepModel] finish set main pro to Cplex\n");
   CPXwriteprob(Inst->CPXEnvMCL, Inst->CPXLpMCL, "qwer.lp", "LP");

}


/*         submodula cut       */

#if 0
double scfunction1(std::vector<bool>* tower_cond, int k,  Instance* Inst)
{
    // Check if vector pointer is null
    if (tower_cond == nullptr) {
        printf("Error: vector pointer is null\n");
        return -1;
    }
    auto tc = *tower_cond;
    int nc = Inst->num_cases;
    int nt = Inst->num_towers;
    int nu = Inst->num_users; 
    int NumVar = nt + nu + nc; // 先塔后人, 最后case
    
    
    // Check if vector length equals nt
    if (tower_cond->size() != nt) {
        printf("Error: vector size %zu does not equal nt (%d)\n", tower_cond->size(), nt);
        return -1;
    }
    vector<bool> isopen = *tower_cond;
   //  vector<bool> isopen(nt, false);
   //  for(int i=0; i< nt; i++)
   //  {
   //     if(tc[i])
   //     {
   //        isopen[i] = true;
   //     }
   //  }
    
    vector<bool> iscovered(nu, false);
    int covered_num = 0;
    for(int usr=0; usr<nu; usr++)
    {
       int opened_num = 0;
       for(int i =0; i< Inst->trans_u[usr].NbV.size(); i++)
       {
          int nbt = Inst->trans_u[usr].NbV[i]; 
          if( isopen[nbt] )
          { opened_num ++; }
       }
       if(opened_num >= Inst->users_coverage[usr])
       {
          iscovered[usr] = true;
          covered_num++;
       }
    }

   double result = Inst->cases_baseprofit[k];
   for(int usr=0; usr<nu; usr++)
   {
      if(iscovered[usr])
      {
         result += Inst->users_weight[k][usr];
      }
   }
       

    // need caculate 1 - 1/ -exp(result) ; buqueding 
   double lambda = 1.0;
   return result;// - exp(- result/lambda);
}

//todo can speed up future
double marginal_rt1(std::vector<bool>* tower_cond, int k, int margin_idx,  Instance* Inst)
{
    int nc = Inst->num_cases;
    int nt = Inst->num_towers;
    int nu = Inst->num_users; 
    auto tc = *tower_cond;
    int NumVar = nt + nu + nc; // 先塔后人, 最后case
    vector<bool> set1 = *tower_cond;
   //  vector<bool> set1(nt, false);
   //  for(int i=0; i< nt; i++)
   //  {
   //     if(std::abs(tc[i]) > 0.5)
   //     {
   //        set1[i] = true;
   //     }
   //  }
    vector<bool> set2 = set1;
    set1[margin_idx] = true;
    return scfunction(&set1, k, Inst ) - scfunction(&set2, k, Inst);

}

int lazycut_sc1(Instance *Inst)
{
   //覆盖约束
   int nc = Inst->num_cases;
   int nt = Inst->num_towers;
   int nu = Inst->num_users; 
   int NumVar = nt + nu + nc; // tower + user + case

   for(int k=0; k<nc; k++)
   {
      double relaxw = Inst->RelaxSol[nt+nu +k];
      printf("# relaxw k = %d sol = %.6lf numvar = %d idx = %d \n", k,  relaxw, NumVar, nt+nu+k);
   }

   //这里不在 scfunction 直接读松弛解是因为将来不一定都是直接按松弛解算的
   vector<bool> all_tower_vec(nt, true);
   vector<bool> empty_tower_vec(nt, false);
   vector<bool> relax_tower_vec(nt);
   // vector<bool> relax_tower_vec_c(nt);
   for(int i=0; i<nt; i++)
   { 
      if (std::abs(Inst->RelaxSol[i]) > 0.5)
      {
         relax_tower_vec[i] = true;
         // relax_tower_vec_c[i] = false; // TODO: maybe more clear
      }
      else
      {
         relax_tower_vec[i] = false;
         // relax_tower_vec_c[i] = true;
      }
      cout << relax_tower_vec[i] << " ";
   }
   cout << endl;

   // scfunction(&relax_tower_vec, 0, Inst);

   // Generate submodular cut with universe set
   for(int k=0; k<nc; k++)
   {  
      char Sense  = 'G';
      // int BeginPos = 0;
      int nzero = Inst->num_towers + 1;
      //pcolor.purple("[buildmclmodel] nzero = %d", nzero);
      int* ConsInd = new int[nzero];
      double* ConsVal = new double[nzero];
      double Lrhs = -scfunction(&relax_tower_vec, k, Inst );
      // cout << -scfunction(&relax_tower_vec, k, Inst ) << endl;
      for(int i=0; i < nzero -1; i++)
      {         
         if (relax_tower_vec[i])
         {
            vector<bool> all_tower_vec_temp = all_tower_vec;
            all_tower_vec_temp[i] = false;
            double marginal_rt_val = marginal_rt(&all_tower_vec_temp, k, i, Inst);

            ConsInd[i] = i; 
            ConsVal[i] = marginal_rt_val;
            Lrhs += marginal_rt_val;
         }
         else
         {
            ConsInd[i] = i; 
            ConsVal[i] = marginal_rt(&relax_tower_vec, k, i, Inst);
         }
      }
      ConsInd[nzero - 1] = nt + nu + k;
      ConsVal[nzero - 1] = -1;
      // ConsVal[nzero - 1] = -Inst->numt_peruser[user];
      for (int i = 0; i < nzero; i++)
      {
         cout << ConsVal[i] << " " << ConsInd[i] <<" + ";
      }
      cout<< " > " << Lrhs <<endl;

      // Inst->CPXStatus=CPXaddrows(Inst->CPXEnvMCL,Inst->CPXLpMCL,0,1,nzero,&Lrhs,&Sense,&BeginPos,ConsInd,ConsVal,NULL,NULL);

      CPXcutcallbackadd(Inst->cpxEnv, Inst->CbData, Inst->WhereFrom,nzero, Lrhs, Sense, ConsInd, ConsVal, 0);
      delete[] ConsInd;
      delete[] ConsVal;
   }

   // Generate submodular cut with empty set
   // for(int k=0; k<nc; k++)
   // {  
   //    char Sense  = 'G';
   //    // int BeginPos = 0;
   //    int nzero = Inst->num_towers + 1;
   //    //pcolor.purple("[buildmclmodel] nzero = %d", nzero);
   //    int* ConsInd = new int[nzero];
   //    double* ConsVal = new double[nzero];
   //    double Lrhs = -scfunction(&relax_tower_vec, k, Inst );
   //    // cout << -scfunction(&relax_tower_vec, k, Inst ) << endl;
   //    for(int i=0; i < nzero -1; i++)
   //    {         
   //       if (relax_tower_vec[i])
   //       {
   //          vector<bool> relax_tower_vec_temp = relax_tower_vec;
   //          relax_tower_vec_temp[i] = false;
   //          double marginal_rt_val = marginal_rt(&relax_tower_vec_temp, k, i, Inst);

   //          ConsInd[i] = i; 
   //          ConsVal[i] = marginal_rt_val;
   //          Lrhs += marginal_rt_val;
   //       }
   //       else
   //       {
   //          ConsInd[i] = i; 
   //          ConsVal[i] = marginal_rt(&empty_tower_vec, k, i, Inst);
   //       }
   //    }
   //    ConsInd[nzero - 1] = nt + nu + k;
   //    ConsVal[nzero - 1] = -1;
   //    // ConsVal[nzero - 1] = -Inst->numt_peruser[user];
   //    // for (int i = 0; i < nzero; i++)
   //    // {
   //    //    cout << ConsVal[i] << " " << ConsInd[i] <<" + ";
   //    // }
   //    // cout<< " > " << Lrhs <<endl;

   //    // Inst->CPXStatus=CPXaddrows(Inst->CPXEnvMCL,Inst->CPXLpMCL,0,1,nzero,&Lrhs,&Sense,&BeginPos,ConsInd,ConsVal,NULL,NULL);
   //    CPXcutcallbackadd(Inst->cpxEnv, Inst->CbData, Inst->WhereFrom,nzero, Lrhs, Sense, ConsInd, ConsVal, 1);
   //    delete[] ConsInd;
   //    delete[] ConsVal;
   // }


   // char Sense  = 'L';
   // int BeginPos = 0;
   // int nzero = 1;
   // //pcolor.purple("[buildmclmodel] nzero = %d", nzero);
   // int* ConsInd = new int[nzero];
   // double* ConsVal = new double[nzero];
   // double Lrhs = 2;
   // ConsInd[0] = 1;
   // ConsVal[0] = 1;
   // CPXcutcallbackadd(Inst->cpxEnv, Inst->CbData, Inst->WhereFrom,nzero, Lrhs, Sense, ConsInd, ConsVal, 1); // 加割
   //下面这个是加行的上面是加割的。这么能跑通，还是对照着看下模式一样不
   //下面的注释可能复杂点，就光看这个加割函数需要的参数都是怎么开的
   //TODO 比如 不需要 beginpos，那直接删掉； 看看还不需要啥
   //另外提醒一下 加行的指针是 Inst->CPXEnvMCL,Inst->CPXLpMCL 加割的是 Inst->cpxEnv, Inst->CbData, Inst->WhereFrom 不一样
   //加割的指针在那个接口函数赋值了一已经。当然这东西直接粘就行了，你自己开OA的时候别忘记就是
   //Inst->CPXStatus=CPXaddrows(Inst->CPXEnvMCL,Inst->CPXLpMCL,0,1,nzero,&Lrhs,&Sense,&BeginPos,ConsInd,ConsVal,NULL,NULL); //加约束（行）
   // delete[] ConsInd;
   // delete[] ConsVal;

   //int add_constraint_usrdemand_split(Instance *Inst, int maxaddnum, int mod)
   //{
   //   int nt = Inst->num_towers;
   //   int nu = Inst->num_users; 
   //   //分裂约束 覆盖约束
   //   int addednum = 0;
   //   for(int user = 0; user < nu; user++)
   //   {
   //      if(addednum >= maxaddnum)
   //      { break; }
   //      int n_neighbor = Inst->trans_u[user].NbV.size();
   //
   //      //printf("user is %d neighbor = %d need = %d\n", user, n_neighbor, Inst->numt_peruser[user]);
   //      //如果临塔数量直接不够，那么该user必为0
   //      //TODO 这个可能上来都要加，这个东西估计在松弛意义下提速很多
   //      if(mod == 0 && n_neighbor < Inst->numt_peruser[user] )
   //      {
   //         //直接continue 这个在前面origin usrdemand 加了
   //         continue;
   //         char Sense  = 'L';
   //         int BeginPos = 0;
   //         int nzero = 1;
   //         int* ConsInd = new int[nzero];
   //         double* ConsVal = new double[nzero];
   //         double Lrhs = 0;
   //         ConsInd[0] = nt  + user;
   //         ConsVal[0] = 1.0;
   //         Inst->CPXStatus=CPXaddrows(Inst->CPXEnvMCL,Inst->CPXLpMCL,0,1,nzero,&Lrhs,&Sense,&BeginPos,ConsInd,ConsVal,NULL,NULL);
   //         addednum ++;
   //         delete[] ConsInd;
   //         delete[] ConsVal;
   //         continue;
   //      }
   //
   //      //1 不用做 3 以上太大太耗时不做
   //      //if(Inst->numt_peruser[user] == 1)
   //      //if(Inst->numt_peruser[user] != 2 && Inst->numt_peruser[user] != 3)
   //      if(Inst->numt_peruser[user] != 2)
   //      {
   //         continue;
   //      }
   //
   //
   //      int* deleted_id = new int[Inst->numt_peruser[user]-1];
   //
   //      //printf("[add constraint userdemand split] usrdemand split ==== user = %d nu = %d neighbor = %d need = %d\n", 
   //      //      user, nu, n_neighbor, Inst->numt_peruser[user]);
   //      for(int i=0; i< n_neighbor; i++)
   //      {
   //         //printf("[gmdebug] i = %d nneighbor = %d\n", i, n_neighbor);
   //         deleted_id[0] = i;
   //         //int maxaddnum = 0;
   //         addednum += usrdemand_split(Inst, user, n_neighbor, Inst->numt_peruser[user], deleted_id , 0, addednum, maxaddnum, mod);
   //        
   //         if(addednum >= maxaddnum)
   //         {
   //            break;
   //         }
   //      }
   //      delete[] deleted_id;
   //   }
   //
   //   return addednum;
   //}
   //

   return 1;
}

#endif

double scfunction(std::vector<bool>* user_cond, int k,  Instance* Inst)
{
    // Check if vector pointer is null
    if (user_cond == nullptr) {
        printf("Error: vector pointer is null\n");
        return -1;
    }
    auto tc = *user_cond;
    int nc = Inst->num_cases;
    int nt = Inst->num_towers;
    int nu = Inst->num_users; 
    int NumVar = nt + nu + nc; // 先塔后人, 最后case
    
    // Check if vector length equals nt
    if (user_cond->size() != nu) {
        printf("Error: vector size %zu does not equal nt (%d)\n", user_cond->size(), nu);
        return -1;
    }
   vector<bool> iscovered = *user_cond;
   double profit = Inst->cases_baseprofit[k];
   for (int j = 0; j < nu; j++)
   {
      if(iscovered[j])
      {
         profit += Inst->users_weight[k][j];
      }
   }

   double lambda = 1.0;
   return 1 - exp(- profit/lambda);
}

//todo can speed up future
double marginal_rt(std::vector<bool>* user_cond, int k, int margin_idx,  Instance* Inst)
{
    int nc = Inst->num_cases;
    int nt = Inst->num_towers;
    int nu = Inst->num_users; 
    auto tc = *user_cond;
    int NumVar = nt + nu + nc; // 先塔后人, 最后case
    vector<bool> set1 = *user_cond;
   //  vector<bool> set1(nt, false);
   //  for(int i=0; i< nt; i++)
   //  {
   //     if(std::abs(tc[i]) > 0.5)
   //     {
   //        set1[i] = true;
   //     }
   //  }
    vector<bool> set2 = set1;
    set1[margin_idx] = true;
    return scfunction(&set1, k, Inst ) - scfunction(&set2, k, Inst);

}

int lazycut_sc(Instance *Inst)
{
   //覆盖约束
   int nc = Inst->num_cases;
   int nt = Inst->num_towers;
   int nu = Inst->num_users; 
   int NumVar = nt + nu + nc; // tower + user + case

   // for(int k=0; k<nc; k++)
   // {
   //    double relaxw = Inst->RelaxSol[nt+nu +k];
   //    printf("# relaxw k = %d sol = %.6lf numvar = %d idx = %d \n", k,  relaxw, NumVar, nt+nu+k);
   // }

   //这里不在 scfunction 直接读松弛解是因为将来不一定都是直接按松弛解算的
   vector<bool> all_user_vec(nu, true);
   vector<bool> empty_user_vec(nu, false);
   vector<bool> relax_user_vec(nu);
   for(int i=0; i<nu; i++)
   { 
      if (std::abs(Inst->RelaxSol[nt+i]) > 0.5)
      {
         relax_user_vec[i] = true;
      }
      else
      {
         relax_user_vec[i] = false;
      }
      // cout << relax_user_vec[i] << " ";
   }
   // cout << endl;

   // scfunction(&relax_user_vec, 0, Inst);

   // Generate submodular cut with universe set
   for(int k=0; k<nc; k++)
   {  
      char Sense  = 'G';
      // int BeginPos = 0;
      int nzero = Inst->num_users + 1;
      //pcolor.purple("[buildmclmodel] nzero = %d", nzero);
      int* ConsInd = new int[nzero];
      double* ConsVal = new double[nzero];
      double Lrhs = -scfunction(&relax_user_vec, k, Inst );
      // cout << -scfunction(&relax_user_vec, k, Inst ) << endl;
      for(int i=0; i < nzero -1; i++)
      {         
         if (relax_user_vec[i])
         {
            vector<bool> all_user_vec_temp = all_user_vec;
            all_user_vec_temp[i] = false;
            double marginal_rt_val = marginal_rt(&all_user_vec_temp, k, i, Inst);

            ConsInd[i] = nt + i; 
            ConsVal[i] = marginal_rt_val;
            Lrhs += marginal_rt_val;
         }
         else
         {
            ConsInd[i] = nt + i; 
            ConsVal[i] = marginal_rt(&relax_user_vec, k, i, Inst);
         }
      }
      ConsInd[nzero - 1] = nt + nu + k;
      ConsVal[nzero - 1] = -1;
      // ConsVal[nzero - 1] = -Inst->numt_peruser[user];
      // for (int i = 0; i < nzero; i++)
      // {
      //    cout << ConsVal[i] << " " << ConsInd[i] <<" + ";
      // }
      // cout<< " > " << Lrhs <<endl;

      // Inst->CPXStatus=CPXaddrows(Inst->CPXEnvMCL,Inst->CPXLpMCL,0,1,nzero,&Lrhs,&Sense,&BeginPos,ConsInd,ConsVal,NULL,NULL);

      CPXcutcallbackadd(Inst->cpxEnv, Inst->CbData, Inst->WhereFrom,nzero, Lrhs, Sense, ConsInd, ConsVal, 0);
      Inst->gm_time->number_add(time_lazy_sc,  1);
      delete[] ConsInd;
      delete[] ConsVal;
   }

   // Generate submodular cut with empty set
   for(int k=0; k<nc; k++)
   {  
      char Sense  = 'G';
      // int BeginPos = 0;
      int nzero = Inst->num_users + 1;
      //pcolor.purple("[buildmclmodel] nzero = %d", nzero);
      int* ConsInd = new int[nzero];
      double* ConsVal = new double[nzero];
      double Lrhs = -scfunction(&relax_user_vec, k, Inst );
      // cout << -scfunction(&relax_user_vec, k, Inst ) << endl;
      for(int i=0; i < nzero -1; i++)
      {         
         if (relax_user_vec[i])
         {
            vector<bool> relax_user_vec_temp = relax_user_vec;
            relax_user_vec_temp[i] = false;
            double marginal_rt_val = marginal_rt(&relax_user_vec_temp, k, i, Inst);

            ConsInd[i] = nt + i; 
            ConsVal[i] = marginal_rt_val;
            Lrhs += marginal_rt_val;
         }
         else
         {
            ConsInd[i] = nt + i; 
            ConsVal[i] = marginal_rt(&empty_user_vec, k, i, Inst);
         }
      }
      ConsInd[nzero - 1] = nt + nu + k;
      ConsVal[nzero - 1] = -1;
      // ConsVal[nzero - 1] = -Inst->numt_peruser[user];
      // for (int i = 0; i < nzero; i++)
      // {
      //    cout << ConsVal[i] << " " << ConsInd[i] <<" + ";
      // }
      // cout<< " > " << Lrhs <<endl;

      // Inst->CPXStatus=CPXaddrows(Inst->CPXEnvMCL,Inst->CPXLpMCL,0,1,nzero,&Lrhs,&Sense,&BeginPos,ConsInd,ConsVal,NULL,NULL);

      CPXcutcallbackadd(Inst->cpxEnv, Inst->CbData, Inst->WhereFrom,nzero, Lrhs, Sense, ConsInd, ConsVal, 0);
      Inst->gm_time->number_add(time_lazy_sc,  1);
      delete[] ConsInd;
      delete[] ConsVal;
   }
   return 1;
}


int CPXPUBLIC MyCallback_lazy_sm(CPXCENVptr Env, void* CbData, int WhereFrom, void* CbHandle, int* Useraction_p)
{
   Instance* Inst = (Instance*) CbHandle;

   int nc = Inst->num_cases;
   int nt = Inst->num_towers;
   int nu = Inst->num_users; 
   int NumVar = nc + nt + nu;
   (*Useraction_p) = CPX_CALLBACK_DEFAULT;
   long long CPXNode;
   Inst->CPXStatus = CPXgetcallbacknodeinfo(Env, CbData, WhereFrom, 0, CPX_CALLBACK_INFO_NODE_SEQNUM_LONG, &CPXNode);
   if(Inst->CPXStatus)
   {
      cout << "Get node solution error" << endl;
      getchar();
   }
   Inst->nodeid = CPXNode;
   /* Get relaxed solution */
   Inst->CPXStatus=CPXgetcallbacknodex(Env, CbData, WhereFrom, Inst->RelaxSol, 0, NumVar - 1);
   if(Inst->CPXStatus)
   {
      cout << "Get node solution error" << endl;
      getchar();
      for(int i=0; i<NumVar; i++) {
         Inst->RelaxSol[i] = 0.0;
      }
   }

   int lazy_addednum = 0;
   Inst->cpxEnv = Env;
   Inst->CbData = CbData;
   Inst->WhereFrom = WhereFrom;
   
   int num_usrdemand = lazycut_sc(Inst );

   // Inst->pcolor->red("finish add usr lazy cut one time");
   
   return 0;
}


void SolvesmModel(Instance *Inst)
{
   int nc = Inst->num_cases;
   int nt = Inst->num_towers;
   int nu = Inst->num_users; 
   GmColor pcolor; 


   CPXsetintparam (Inst->CPXEnvMCL, CPX_PARAM_SCRIND, CPX_ON); //输出cplex求解过程到控制台

   if(Inst->CPXSeed != -1)
   {
      Inst->CPXStatus = CPXsetintparam (Inst->CPXEnvMCL, CPX_PARAM_RANDOMSEED, Inst->CPXSeed);
      assert(!Inst->CPXStatus);
   }

   //使用原模型callback
   CPXsetintparam(Inst->CPXEnvMCL, CPX_PARAM_MIPCBREDLP, CPX_OFF);


   /* Set relative tolerance */
   Inst->CPXStatus = CPXsetdblparam (Inst->CPXEnvMCL, CPX_PARAM_EPAGAP, 0.0); //相对误差
   assert(!Inst->CPXStatus);

   /* Set a tolerance */
   Inst->CPXStatus = CPXsetdblparam (Inst->CPXEnvMCL, CPX_PARAM_EPGAP, 0.0); //绝对误差
   assert(!Inst->CPXStatus);

   /* Set number of CPU*/
   Inst->CPXStatus = CPXsetintparam (Inst->CPXEnvMCL, CPX_PARAM_THREADS, Inst->NumCPU);
   assert(!Inst->CPXStatus);


   // usrcut callback
   //Inst->CPXStatus = CPXsetusercutcallbackfunc(Inst->CPXEnvMCL, MyCallback_cut, Inst);
   //assert(!Inst->CPXStatus);

   // lazy callback
   Inst->CPXStatus = CPXsetlazyconstraintcallbackfunc(Inst->CPXEnvMCL, MyCallback_lazy_sm, Inst);
   assert(!Inst->CPXStatus);

   /* Set time limit */
   Inst->CPXStatus = CPXsetdblparam (Inst->CPXEnvMCL, CPX_PARAM_TILIM, Inst->TimeLimit);
   assert(!Inst->CPXStatus);

   /* CPX optimization process */
   Inst->CPXStatus=CPXmipopt(Inst->CPXEnvMCL,Inst->CPXLpMCL);
   if(Inst->CPXStatus)
   {
      cout << "CPX opt error" <<endl;
   }

   /* Get the best feasible solution within timelimit */
   // 0                                获得解的begin
   // NumVertex_square + Inst->NumEdge 获得解的end

   Inst->CPXStatus=CPXgetmipx(Inst->CPXEnvMCL,Inst->CPXLpMCL,Inst->OptSol,0, nt +nu + nc -1);
   // for(int i=0; i< nt+nu+nc;i++)
   // {
   //    cout <<  Inst->OptSol[i] << " "; 
   // }
   // cout << " 22 " << endl;

   if(Inst->CPXStatus)
   {
      cout << "Get solution error" <<endl;
   }

   /* Get the best feasible objective value within timelimit */
   Inst->CPXStatus=CPXgetmipobjval(Inst->CPXEnvMCL,Inst->CPXLpMCL,&(Inst->OptObj));
   if(Inst->CPXStatus)
   {
      cout << "Get objective error" <<endl;
   }

   //粗略统计先，其他的时间啥的回头再慢慢补

#if false //输出最优可行解

   printf("best sm sol:\n tower \n");
   for(int i=0; i< nt;i++)
   {
      if(Inst->OptSol[i] > 0.1)
      {printf("%.0f[%d] ", Inst->OptSol[i], i); }
   }
   printf("\n user \n");
   for(int i=0; i< nu;i++)
   {
      if(Inst->OptSol[nt+i] > 0.1)
      {printf("%.0f[%d] ", Inst->OptSol[nt+i], i); }
   }
   printf("\n");
   printf("\n case \n");
   for(int i=0; i< nc;i++)
   {
      printf("%.4f[%d] ", Inst->OptSol[nt+nu+i], i); 
   }
   printf("\n");
#endif

   printf("\n  obj = %.9f :\n", Inst->OptObj);
   printf("\n");
   return;
}


/*       OA cut       */

double oa_func(std::vector<bool>* user_cond, int k, Instance* Inst)
{
   // Check if vector pointer is null
   if (user_cond == nullptr) {
      printf("Error: vector pointer is null\n");
      return -1;
   }
   auto uc = *user_cond;
   int nc = Inst->num_cases;
   int nt = Inst->num_towers;
   int nu = Inst->num_users; 
   int NumVar = nt + nu + nc; // 先塔后人, 最后case
   
   // Check if vector length equals nt
   if (user_cond->size() != nu) {
      printf("Error: vector size %zu does not equal nu (%d)\n", user_cond->size(), nu);
      return -1;
   }

   vector<bool> iscovered = *user_cond;
   double profit = Inst->cases_baseprofit[k];
   for (int j = 0; j < nu; j++)
   {
      if(iscovered[j])
      {
         profit += Inst->users_weight[k][j];
      }
   }

   double lambda = 1.0;
   return 1 - exp(- profit/lambda);
}

double oa_grad1(std::vector<bool>* user_cond, int k, Instance* Inst)
{
   // Check if vector pointer is null
   if (user_cond == nullptr) {
      printf("Error: vector pointer is null\n");
      return -1;
   }
   auto uc = *user_cond;
   int nc = Inst->num_cases;
   int nt = Inst->num_towers;
   int nu = Inst->num_users; 
   int NumVar = nt + nu + nc; // 先塔后人, 最后case
   
   // Check if vector length equals nt
   if (user_cond->size() != nu) {
      printf("Error: vector size %zu does not equal nu (%d)\n", user_cond->size(), nu);
      return -1;
   }
   vector<bool> iscovered = *user_cond;
   double profit = Inst->cases_baseprofit[k];
   for (int j = 0; j < nu; j++)
   {
      if(iscovered[j])
      {
         profit += Inst->users_weight[k][j];
      }
   }
   double lambda = 1.0;
   double grad1 = exp(-profit/lambda) / lambda;
   // vector<double> grad(nu);
   // for (int j = 0; j < nu; j++)
   // {
   //    grad[j] = grad1 * Inst->users_weight[k][j];
   // }
   return grad1;
}


int lazycut_oa(Instance *Inst)
{
   //Inst->pcolor->pink("   lazycut_oa:");
   int nc = Inst->num_cases;
   int nt = Inst->num_towers;
   int nu = Inst->num_users; 
   int NumVar = nt + nu + nc; // tower + user + case

   //这里不在 scfunction 直接读松弛解是因为将来不一定都是直接按松弛解算的
   vector<bool> relax_user_vec(nu);
   for(int i=0; i<nu; i++)
   { 
      if (std::abs(Inst->RelaxSol[nt+i]) > 0.5)
      {
         relax_user_vec[i] = true;
      }
      else
      {
         relax_user_vec[i] = false;
      }
   }


   // oa_func(&relax_user_vec, 0, Inst);
   // oa_grad1(&relax_user_vec, 0, Inst);

   // Generate oa cut
   for(int k=0; k<nc; k++)
   {  
      char Sense  = 'G';
      // int BeginPos = 0;
      int nzero = Inst->num_users + 1;
      //pcolor.purple("[buildmclmodel] nzero = %d", nzero);
      int* ConsInd = new int[nzero];
      double* ConsVal = new double[nzero];
      double Lrhs = -oa_func(&relax_user_vec, k, Inst );
      // cout << Lrhs << " <= ";
      double gradk = oa_grad1(&relax_user_vec, k, Inst );
      for(int j=0; j < nzero -1; j++)
      {    
         ConsInd[j] = nt + j;
         ConsVal[j] = gradk*Inst->users_weight[k][j];
         if (relax_user_vec[j])
         {Lrhs += gradk*Inst->users_weight[k][j];}
      }
      ConsInd[nzero - 1] = nt + nu + k;
      ConsVal[nzero - 1] = -1;

      // for (int i = 0; i < nzero; i++)
      // {
      //    cout << ConsVal[i] << " " << ConsInd[i] <<" + ";
      // }
      // cout<< " > " << Lrhs <<endl;
      
      CPXcutcallbackadd(Inst->cpxEnv, Inst->CbData, Inst->WhereFrom,nzero, Lrhs, Sense, ConsInd, ConsVal, 0);
      Inst->gm_time->number_add(time_lazy_oa,  1);
      //Inst->pcolor->pink("add  lazycut_oa1.");
      delete[] ConsInd;
      delete[] ConsVal;
   }

   

   return 1;
}


int CPXPUBLIC MyCallback_lazy_oa(CPXCENVptr Env, void* CbData, int WhereFrom, void* CbHandle, int* Useraction_p)
{
   Instance* Inst = (Instance*) CbHandle;

   //Inst->pcolor->pink("MyCallback_lazy_oa > > > > >");
   int nc = Inst->num_cases;
   int nt = Inst->num_towers;
   int nu = Inst->num_users; 
   int NumVar = nc + nt + nu;
   (*Useraction_p) = CPX_CALLBACK_DEFAULT;
   long long CPXNode;
   Inst->CPXStatus = CPXgetcallbacknodeinfo(Env, CbData, WhereFrom, 0, CPX_CALLBACK_INFO_NODE_SEQNUM_LONG, &CPXNode);
   
   if(Inst->CPXStatus)
   {
      cout << "Get node solution error" << endl;
      getchar();

   }
   
   Inst->nodeid = CPXNode;
   /* Get relaxed solution */
   Inst->CPXStatus=CPXgetcallbacknodex(Env, CbData, WhereFrom, Inst->RelaxSol, 0, NumVar - 1);
   if(Inst->CPXStatus)
   {
      cout << "Get node solution error" << endl;
      getchar();
      for(int i=0; i<NumVar; i++) {
         Inst->RelaxSol[i] = 0.0;
      }
   }

   //printf("# occur callbacklazy OA: node %lld \n", Inst->nodeid);
   double obj = 0.0;
   for(int i=nt+nu; i<nt+nu+nc; i++)
   { 
      int idx_k = i-nt-nu;
      // printf("w[%d] = %.6f\n", i - nt-nu, Inst->RelaxSol[i]); 
      obj += Inst->RelaxSol[i] * Inst->cases_weight[idx_k];
   }
   //printf("#hashnnfe obj = %.6f\n", obj);
   


   int lazy_addednum = 0;
   Inst->cpxEnv = Env;
   Inst->CbData = CbData;
   Inst->WhereFrom = WhereFrom;
   int num_usrdemand = lazycut_oa(Inst );
   

   //Inst->pcolor->red("finish add usr lazy cut one time");
   
   return 0;
}


void SolveoaModel(Instance *Inst)
{
   Inst->pcolor->pink("   SolveoaModel");
   int nc = Inst->num_cases; 
   int nt = Inst->num_towers;
   int nu = Inst->num_users; 
   GmColor pcolor; 


   CPXsetintparam (Inst->CPXEnvMCL, CPX_PARAM_SCRIND, CPX_ON); //输出cplex求解过程到控制台

   if(Inst->CPXSeed != -1)
   {
      Inst->CPXStatus = CPXsetintparam (Inst->CPXEnvMCL, CPX_PARAM_RANDOMSEED, Inst->CPXSeed);
      assert(!Inst->CPXStatus);
   }

   //使用原模型callback
   CPXsetintparam(Inst->CPXEnvMCL, CPX_PARAM_MIPCBREDLP, CPX_OFF);


   /* Set relative tolerance */
   Inst->CPXStatus = CPXsetdblparam (Inst->CPXEnvMCL, CPX_PARAM_EPAGAP, 0.0); //相对误差
   assert(!Inst->CPXStatus);

   /* Set a tolerance */
   Inst->CPXStatus = CPXsetdblparam (Inst->CPXEnvMCL, CPX_PARAM_EPGAP, 0.0); //绝对误差
   assert(!Inst->CPXStatus);

   /* Set number of CPU*/
   Inst->CPXStatus = CPXsetintparam (Inst->CPXEnvMCL, CPX_PARAM_THREADS, Inst->NumCPU);
   assert(!Inst->CPXStatus);


   // usrcut callback
   //Inst->CPXStatus = CPXsetusercutcallbackfunc(Inst->CPXEnvMCL, MyCallback_cut, Inst);
   //assert(!Inst->CPXStatus);

   // lazy callback
   Inst->CPXStatus = CPXsetlazyconstraintcallbackfunc(Inst->CPXEnvMCL, MyCallback_lazy_oa, Inst);
   assert(!Inst->CPXStatus);

   /* Set time limit */
   Inst->CPXStatus = CPXsetdblparam (Inst->CPXEnvMCL, CPX_PARAM_TILIM, Inst->TimeLimit);
   assert(!Inst->CPXStatus);

   /* CPX optimization process */
   Inst->CPXStatus=CPXmipopt(Inst->CPXEnvMCL,Inst->CPXLpMCL);
   if(Inst->CPXStatus)
   {
      cout << "CPX opt error" <<endl;
   }

   /* Get the best feasible solution within timelimit */
   // 0                                获得解的begin
   // NumVertex_square + Inst->NumEdge 获得解的end
   Inst->CPXStatus=CPXgetmipx(Inst->CPXEnvMCL,Inst->CPXLpMCL,Inst->OptSol,0, nt +nu+nc -1);
   if(Inst->CPXStatus)
   {
      cout << "Get solution error" <<endl;
   }

   /* Get the best feasible objective value within timelimit */
   Inst->CPXStatus=CPXgetmipobjval(Inst->CPXEnvMCL,Inst->CPXLpMCL,&(Inst->OptObj));
   if(Inst->CPXStatus)
   {
      cout << "Get objective error" <<endl;
   }

   //粗略统计先，其他的时间啥的回头再慢慢补

#if false //输出最优可行解
   printf("best oa sol:\n tower \n");
   for(int i=0; i< nt;i++)
   {
      if(Inst->OptSol[i] > 0.1)
      {printf("%.0f[%d] ", Inst->OptSol[i], i);}
   }
   printf("\n user \n");
   for(int i=0; i< nu;i++)
   {
      if(Inst->OptSol[nt+i] > 0.1)
      {printf("%.0f[%d] ", Inst->OptSol[nt+i], i);} 
   }
   printf("\n");
      printf("\n case \n");
   for(int i=0; i< nc;i++)
   {
      printf("%.4f[%d] ", Inst->OptSol[nt+nu+i], i); 
   }
   printf("\n");
#endif

   printf("\n  obj = %.9f :\n", Inst->OptObj);
   printf("\n");
   return;
}


/*   OA cut 2*/
double oa_func2(double profit, int k, Instance* Inst)
{
   double lambda = 1.0;
   return 1 - exp(- profit/lambda);
}

double oa_grad2(double profit, int k, Instance* Inst)
{
   
   double lambda = 1.0;
   double grad2 = exp(-profit/lambda) / lambda;
   return grad2;
}




int lazycut_oa2(Instance *Inst)
{
   // cout << "Inst->flag_lazy 3 " << Inst->flag_lazy<< endl;//有0有1
   //Inst->pcolor->pink("   lazycut oa2:");
   int nc = Inst->num_cases;
   int nc2 = Inst->num_cases;
   int nt = Inst->num_towers;
   int nu = Inst->num_users; 
   int NumVar = nt + nu + nc+ nc2; // tower + user + case
   // cout << "numVar: " <<NumVar  << " nc " << nc << endl;

   //这里不在 scfunction 直接读松弛解是因为将来不一定都是直接按松弛解算的
   vector<double> eta(nc2);
   for(int i=0; i<nc2; i++)
   { 
      eta[i] = Inst->RelaxSol[nt+nu+nc+i];
      // cout << "eta" << i << ": " << Inst->RelaxSol[nt+nu+nc+i] << endl;
   }
   // cout << eta[0] << endl;
   // for (int i = 0; i < size(eta); i++)
   // {
   //    cout << "eta" << i << eta[i] << endl;
   // }
   
   // double obj = oa_func2(eta[0], 0, Inst);
   // cout << "obj: " << obj <<endl;
   // double grad = oa_grad2(eta[0], 0, Inst);
   // cout << "grad: " << grad << endl;

   // Generate oa cut
   for(int k=0; k<nc; k++)
   {  
      char Sense  = 'G';
      // int BeginPos = 0;
      int nzero = 2;
      //pcolor.purple("[buildmclmodel] nzero = %d", nzero);
      int* ConsInd = new int[nzero];
      double* ConsVal = new double[nzero];
      double Lrhs = -oa_func2(eta[k], k, Inst );
      // cout << Lrhs << " <= ";
      double gradk = oa_grad2(eta[k], k, Inst ); 
      ConsInd[0] = nt+nu+nc+k;
      ConsVal[0] = gradk;
      Lrhs += gradk * eta[k];
      ConsInd[1] = nt + nu + k;
      ConsVal[1] = -1;

      double cons_value = 0.0;
      for(int i=0; i<nzero; i++)
      {
         cons_value += ConsVal[i] * Inst->RelaxSol[ ConsInd[i]];
      }
      // for (int i = 0; i < nzero; i++)
      // {
      //    cout << ConsVal[i] << " " << ConsInd[i] <<" + ";
      // }
      // cout<< " > " << Lrhs <<endl;
      
      // if( Lrhs - cons_value > 1e-13  )
      // {
      //    //Inst->pcolor->pink("%.6f  <= %.6f\n", Lrhs, cons_value);
      //    CPXcutcallbackadd(Inst->cpxEnv, Inst->CbData, Inst->WhereFrom,nzero, Lrhs, Sense, ConsInd, ConsVal, 0);
      //    Inst->gm_time->number_add(time_lazy_oa2,  1);
      // }



      if(Inst->flag_lazy && Lrhs - cons_value > 1e-13)
      {
         //Inst->pcolor->pink("%.6f  <= %.6f\n", Lrhs, cons_value);
         CPXcutcallbackadd(Inst->cpxEnv, Inst->CbData, Inst->WhereFrom,nzero, Lrhs, Sense, ConsInd, ConsVal, 0);
         Inst->gm_time->number_add(time_lazy_oa2,  1);
      }
      else if((!Inst->flag_lazy) && Lrhs - cons_value > 1e-6)//0.1)
      {
         // cout << "oa user: " << Inst->flag_lazy<< endl;//0.1几乎没有
         //Inst->pcolor->pink("%.6f  <= %.6f\n", Lrhs, cons_value);
         CPXcutcallbackadd(Inst->cpxEnv, Inst->CbData, Inst->WhereFrom,nzero, Lrhs, Sense, ConsInd, ConsVal, 0);
         Inst->gm_time->number_add(time_usrcut_oa2,  1);
      }

      delete[] ConsInd;
      delete[] ConsVal;
   }

   if(Inst->flag_lazy)
   {   
      // cout << "lazy_oa2 return: " << Inst->gm_time->number_get(time_lazy_oa2) << endl;
      return Inst->gm_time->number_get(time_lazy_oa2);
   }
   else
   {   
      // cout << "user_oa2 return: " << Inst->gm_time->number_get(time_usrcut_oa2) << endl;
      return Inst->gm_time->number_get(time_usrcut_oa2);     
   }

}

// yyyyyyyy
int add_cut_benders_max(Instance *Inst)
{
   // cout << "Inst->flag_lazy 4 " << Inst->flag_lazy<< endl; // 有0有1
   //Inst->pcolor->green("occur add cut benders max");
   int nc = Inst->num_cases;
   int nc2 = Inst->num_cases;
   int nt = Inst->num_towers;
   int nu = Inst->num_users; 
   int NumVar = nt + nu + nc+ nc2; // tower + user + case + case
   int addednum = 0;

   // for(int i=0; i<NumVar; i++)
   // { 
   //    cout << Inst->RelaxSol[i] << " ";
   // }
   //cout << endl;
   double* bend_coef= new double[nt];
   for(int i=0; i< nt ; i++)
   {
      bend_coef[i] = 0.0;
   }

   // 每种情况分别添加benders cut
   for (int k = 0; k < nc; k++)
   {
      double* bend_coef= new double[nt];
      for(int i=0; i< nt ; i++)
      {
         bend_coef[i] = 0.0;
      }
      double rhs = -Inst->cases_baseprofit[k];
      vector<TowerScore> Q;
      for (int usrid = 0; usrid < nu; usrid++) // 遍历用户，计算邻塔的松弛解
      { 
         // cout <<endl << "user: " << usrid << endl;
         Q.clear();
         TowerScore mid;
         int n_neighbor = Inst->trans_u[usrid].NbV.size();
         int n_need     = Inst->users_coverage[usrid];
         int len_needneighbor = n_neighbor - n_need + 1;
         //该用户不可能满足
         if(len_needneighbor < 1)
         {
            continue; 
         }
         for(int t = 0; t < n_neighbor; t ++) // 遍历每一个邻塔
         {
            int tid = Inst->trans_u[usrid].NbV[t];

            mid.score = Inst->RelaxSol[tid];
            mid.id_t = tid;
            Q.push_back(mid);
            // cout << "******** towerid: " << tid << " solution: " << Inst->RelaxSol[tid] << endl;
         }
         sort(Q.begin(), Q.end(), [](const TowerScore& a, const TowerScore& b) {
            return a.score < b.score;
         });
         double checkvalue = 0;
         for(int i =0; i< n_neighbor - n_need + 1; i++)
         {
            double rlx = Q[i].score;
            checkvalue += rlx;
         }

         if(checkvalue < 1.0)
         {
            for(int i = 0; i< n_neighbor - n_need + 1; i++)
            {
               int tid = Q[i].id_t;
               //double rlx = Q[i].score;
               //bend_coef[tid] += 1.0;
               bend_coef[tid] +=  Inst->users_weight[k][usrid];
            }
         }
         else
         {
            //rhs -= 1.0;
            rhs -= Inst->users_weight[k][usrid];
         }

      }

   // 加割
      char Sense  = 'G';
      int nzero = Inst->num_towers + 1;
      int* ConsInd = new int[nzero];
      double* ConsVal = new double[nzero];
      double Lrhs = rhs;
      
      for(int j=0; j < nzero -1; j++)
      {    
         ConsInd[j] = j;
         ConsVal[j] = bend_coef[j];
      }
      ConsInd[nzero - 1] = nt + nu + nc + k;
      ConsVal[nzero - 1] = -1;

      // for (int i = 0; i < nzero; i++)
      // {
      //    cout << ConsVal[i] << " " << ConsInd[i] <<" + ";
      // }
      // cout<< " > " << Lrhs <<endl;
      double consval = 0.0;
      for(int i =0; i< nzero;i++)
      {
         consval += ConsVal[i] * Inst->RelaxSol[ ConsInd[i]];
      }
      
      if(Inst->flag_lazy && (Lrhs - consval > Inst->lazy_eps))
      {
         //printf("# hashsfebenders %.6f <= %.6f\n", Lrhs, consval);
         CPXcutcallbackadd(Inst->cpxEnv, Inst->CbData, Inst->WhereFrom,nzero, Lrhs, Sense, ConsInd, ConsVal, 0);
         Inst->gm_time->number_add(time_lazy_benders,  1);
      }
      else if((!Inst->flag_lazy) && (Lrhs - consval > Inst->user_eps) && (Inst->gm_time->number_get(time_usrcut_benders)) < Inst->user_max)//0.1)
      {
         // cout << "ben user: " << Inst->flag_lazy<< endl;//0.1几乎没有
         CPXcutcallbackadd(Inst->cpxEnv, Inst->CbData, Inst->WhereFrom,nzero, Lrhs, Sense, ConsInd, ConsVal, 1);
         Inst->gm_time->number_add(time_usrcut_benders,  1);
      }
      //Inst->pcolor->green("add lazybenders one.");

      delete[] ConsInd;
      delete[] ConsVal;
   }
   /*
   //MCLP 问题初始化为 0 
   double rhs = 0;
   vector<TowerScore> Q;
   
   for(int usrid =0; usrid < nu; usrid ++)
   {
      Q.clear();
      TowerScore mid;
      int n_neighbor = Inst->trans_u[usrid].NbV.size();
      int n_need     = Inst->numt_peruser[usrid];
      int  len_needneighbor = n_neighbor - n_need + 1;
      //该用户不可能满足
      if(len_needneighbor < 1)
      {
         continue; 
      }
      for(int t = 0; t < n_neighbor; t ++)
      {
          int tid = Inst->trans_u[usrid].NbV[t];

          mid.score = Inst->RelaxSol[tid];
          mid.id_t = tid;
          Q.push_back(mid);
      }
      sort(Q.begin(), Q.end(), [](const TowerScore& a, const TowerScore& b) {
            return a.score < b.score;
            });

      double checkvalue = 0;
      for(int i =0; i< n_neighbor - n_need + 1; i++)
      {
         double rlx = Q[i].score;
         checkvalue += rlx;
      }

      //等的时候也加
      //这里那个等于1的时候加了必紧我们在那时不考虑，因为均匀分布的模型，塔只盖一个用户概率很小
      //if(checkvalue < 1.0 + 1e-9)
      if(checkvalue < 1.0)
      {
         for(int i =0; i< n_neighbor - n_need + 1; i++)
         {
            int tid = Q[i].id_t;
            //double rlx = Q[i].score;
            //bend_coef[tid] += 1.0;
            bend_coef[tid] +=  Inst->users_weight[usrid];
         }
      }
      else
      {
         //rhs -= 1.0;
         rhs -= Inst->users_weight[usrid];
      }
   }

   double leftvalue = 0.0;
   int numvar = 0;
   for(int i=0; i<nt; i++)
   {
      leftvalue += Inst->RelaxSol[i] * bend_coef[i];
   }
   //theta ；割里的里面加
   leftvalue -=  Inst->RelaxSol[nt+nu];

   //Inst->pcolor->yellow("[add cut benders max] lftvalue = %.6f rhs = %.6f", leftvalue, rhs);
   double thre = 0.0;
   if(!islazy)
   {
      thre = (50.0*nu/nt) *Inst->towerupper *0.01;
      //50 *nu* npick/nt * coef  ; 50 for rand 1- 100 ; coef 0.05
      //Inst->pcolor->yellow("[add cut benders max]  thre = %.6f", thre);
   }

   if(leftvalue < rhs - thre)
   {
      //if(islazy)
      //   Inst->pcolor->yellow("[add cut benders max] lftvalue = %.6f rhs = %.6f", leftvalue, rhs);
      //else
      //   Inst->pcolor->purple("[add cut benders max] lftvalue = %.6f rhs = %.6f", leftvalue, rhs);
      char Sense  = 'G';
      int BeginPos = 0;
      int nzero = nt;
      //pcolor.purple("[buildmclmodel] nzero = %d", nzero);
      int* ConsInd = new int[nzero + 1];
      double* ConsVal = new double[nzero + 1];
      double Lrhs = rhs;
      int flag = 0;
      int varnum = 0;
      for(int i=0; i < nt; i++)
      {
         if(bend_coef[i] > 1e-19)
         {
            ConsInd[varnum] = i;
            ConsVal[varnum] = bend_coef[i];
            varnum ++;
         }
      }
      //theta
      ConsInd[varnum] = nt+nu;
      ConsVal[varnum] = -1;
      varnum ++;

      nzero = varnum;

      //// 创建候选割，将>=约束转换为<=形式
      //Cut cut_candi;
      //cut_candi.inst = Inst;  // 设置Instance指针
      //cut_candi.nz.resize(varnum);
      //for(int i = 0; i < varnum; i++) {
      //   cut_candi.nz[i].idx = ConsInd[i];
      //   cut_candi.nz[i].value = -ConsVal[i];  // 系数取负
      //}
      //cut_candi.rhs = -Lrhs;  // 右端项取负
      //// 尝试添加割，如果失败则continue
      //if ( !Inst->cutpool.add_cut(cut_candi, Inst->param_benders12_parallelthre)) {
      //   delete[] ConsInd;
      //   delete[] ConsVal;
      //   return 0;
      //}

      Inst->CPXStatus = CPXcutcallbackadd(Inst->cpxEnv, Inst->CbData, Inst->WhereFrom, 
            nzero, Lrhs, Sense, ConsInd, ConsVal, 1); 
      //Inst->pcolor->yellow("[benders] occur and leftvalue = %.5f rightvalue = %.5f",leftvalue, rhs);
      delete[] ConsInd;
      delete[] ConsVal; 
      addednum ++;
   }

   delete[] bend_coef;
   return addednum;

   */

   if(Inst->flag_lazy)
   {
      // cout << "lazy_ben2 return: " << Inst->gm_time->number_get(time_lazy_benders) << endl;
      return Inst->gm_time->number_get(time_lazy_benders);
   }
   else
   {
      // cout << "user_ben2 return: " << Inst->gm_time->number_get(time_usrcut_benders) << endl;
      return Inst->gm_time->number_get(time_usrcut_benders);      
   }
}




int CPXPUBLIC MyCallback_lazy_oa2(CPXCENVptr Env, void* CbData, int WhereFrom, void* CbHandle, int* Useraction_p)
{
   Instance* Inst = (Instance*) CbHandle;
   Inst->flag_lazy = true;
   //Inst->pcolor->pink("MyCallback_lazy_oa > > > > >");
   int nc = Inst->num_cases;
   int nc2 = Inst->num_cases;
   int nt = Inst->num_towers;
   int nu = Inst->num_users; 
   int NumVar = nc + nt + nu + nc2;
   (*Useraction_p) = CPX_CALLBACK_DEFAULT;
   long long CPXNode;
   Inst->CPXStatus = CPXgetcallbacknodeinfo(Env, CbData, WhereFrom, 0, CPX_CALLBACK_INFO_NODE_SEQNUM_LONG, &CPXNode);
   
   if(Inst->CPXStatus)
   {
      cout << "Get node solution error" << endl;
      getchar();

   }
   
   Inst->nodeid = CPXNode;
   /* Get relaxed solution */
   Inst->CPXStatus=CPXgetcallbacknodex(Env, CbData, WhereFrom, Inst->RelaxSol, 0, NumVar - 1);
   if(Inst->CPXStatus)
   {
      cout << "Get node solution error" << endl;
      getchar();
      for(int i=0; i<NumVar; i++) {
         Inst->RelaxSol[i] = 0.0;
      }
   }

   //printf("# occur callbacklazy OA: node %lld \n", Inst->nodeid);
   double obj = 0.0;
   for(int i=nt+nu; i<nt+nu+nc; i++)
   { 
      int idx_k = i-nt-nu;
      // printf("w[%d] = %.6f\n", i - nt-nu, Inst->RelaxSol[i]); 
      obj += Inst->RelaxSol[i] * Inst->cases_weight[idx_k];
   }
   //printf("obj = %.6f\n", obj);
   


   int lazy_addednum = 0;
   Inst->cpxEnv = Env;
   Inst->CbData = CbData;
   Inst->WhereFrom = WhereFrom;
   int num_usrdemand = lazycut_oa2(Inst );
   // if (Inst->flag_lazy)
   // {
   //    printf("num_lazy_oa1 = %d\n", num_usrdemand);
   // }
   // else
   // {
   //    printf("num_usr_oa1 = %d\n", num_usrdemand);    
   // }
   

   //Inst->pcolor->red("finish add usr lazy cut one time");
   
   return 0;
}

int CPXPUBLIC MyCallback_user_oa2(CPXCENVptr Env, void* CbData, int WhereFrom, void* CbHandle, int* Useraction_p)
{
   Instance* Inst = (Instance*) CbHandle;
   Inst->flag_lazy = false;
   //Inst->pcolor->pink("MyCallback_lazy_oa > > > > >");
   int nc = Inst->num_cases;
   int nc2 = Inst->num_cases;
   int nt = Inst->num_towers;
   int nu = Inst->num_users; 
   int NumVar = nc + nt + nu + nc2;
   (*Useraction_p) = CPX_CALLBACK_DEFAULT;
   long long CPXNode;
   Inst->CPXStatus = CPXgetcallbacknodeinfo(Env, CbData, WhereFrom, 0, CPX_CALLBACK_INFO_NODE_SEQNUM_LONG, &CPXNode);
   
   if(Inst->CPXStatus)
   {
      cout << "Get node solution error" << endl;
      getchar();

   }
   
   Inst->nodeid = CPXNode;
   /* Get relaxed solution */
   Inst->CPXStatus=CPXgetcallbacknodex(Env, CbData, WhereFrom, Inst->RelaxSol, 0, NumVar - 1);
   if(Inst->CPXStatus)
   {
      cout << "Get node solution error" << endl;
      getchar();
      for(int i=0; i<NumVar; i++) {
         Inst->RelaxSol[i] = 0.0;
      }
   }

   //printf("# occur callbacklazy OA: node %lld \n", Inst->nodeid);
   double obj = 0.0;
   for(int i=nt+nu; i<nt+nu+nc; i++)
   { 
      int idx_k = i-nt-nu;
      // printf("w[%d] = %.6f\n", i - nt-nu, Inst->RelaxSol[i]); 
      obj += Inst->RelaxSol[i] * Inst->cases_weight[idx_k];
   }
   //printf("obj = %.6f\n", obj);
   


   int lazy_addednum = 0;
   Inst->cpxEnv = Env;
   Inst->CbData = CbData;
   Inst->WhereFrom = WhereFrom;
   int num_usrdemand = lazycut_oa2(Inst );
   // if (Inst->flag_lazy)
   // {
   //    printf("num_lazy_oa2 = %d\n", num_usrdemand);
   // }
   // else
   // {
   //    printf("num_usr_oa2 = %d\n", num_usrdemand);     
   // }

   //Inst->pcolor->red("finish add usr lazy cut one time");
   
   return 0;
}

void Solveoa2Model(Instance *Inst)
{
   Inst->pcolor->pink("   SolveoaModel");
   int nc = Inst->num_cases;
   int nc2 = Inst->num_cases; 
   int nt = Inst->num_towers;
   int nu = Inst->num_users; 
   int NumVar = nc + nt + nu + nc2; 
   GmColor pcolor; 


   CPXsetintparam (Inst->CPXEnvMCL, CPX_PARAM_SCRIND, CPX_ON); //输出cplex求解过程到控制台

   if(Inst->CPXSeed != -1)
   {
      Inst->CPXStatus = CPXsetintparam (Inst->CPXEnvMCL, CPX_PARAM_RANDOMSEED, Inst->CPXSeed);
      assert(!Inst->CPXStatus);
   }

   //使用原模型callback
   CPXsetintparam(Inst->CPXEnvMCL, CPX_PARAM_MIPCBREDLP, CPX_OFF);


   /* Set relative tolerance */
   Inst->CPXStatus = CPXsetdblparam (Inst->CPXEnvMCL, CPX_PARAM_EPAGAP, 0.0); //相对误差
   assert(!Inst->CPXStatus);

   /* Set a tolerance */
   Inst->CPXStatus = CPXsetdblparam (Inst->CPXEnvMCL, CPX_PARAM_EPGAP, 0.0); //绝对误差
   assert(!Inst->CPXStatus);

   /* Set number of CPU*/
   Inst->CPXStatus = CPXsetintparam (Inst->CPXEnvMCL, CPX_PARAM_THREADS, Inst->NumCPU);
   assert(!Inst->CPXStatus);

   //开关预处理
   //CPXsetintparam(Inst->CPXEnvMCL, CPX_PARAM_PREIND, 0);
   // usrcut callback
   //Inst->CPXStatus = CPXsetusercutcallbackfunc(Inst->CPXEnvMCL, MyCallback_cut, Inst);
   //assert(!Inst->CPXStatus);


   // usrcut callback
   Inst->flag_lazy = false;
   Inst->CPXStatus = CPXsetusercutcallbackfunc(Inst->CPXEnvMCL, MyCallback_user_oa2, Inst);
   // assert(!Inst->CPXStatus);


   // lazy callback
   Inst->CPXStatus = CPXsetlazyconstraintcallbackfunc(Inst->CPXEnvMCL, MyCallback_lazy_oa2, Inst);
   assert(!Inst->CPXStatus);

   /* Set time limit */
   Inst->CPXStatus = CPXsetdblparam (Inst->CPXEnvMCL, CPX_PARAM_TILIM, Inst->TimeLimit);
   assert(!Inst->CPXStatus);

   /* CPX optimization process */
   Inst->CPXStatus=CPXmipopt(Inst->CPXEnvMCL,Inst->CPXLpMCL);
   if(Inst->CPXStatus)
   {
      cout << "CPX opt error" <<endl;
   }

   /* Get the best feasible solution within timelimit */
   // 0                                获得解的begin
   // NumVertex_square + Inst->NumEdge 获得解的end
   Inst->CPXStatus=CPXgetmipx(Inst->CPXEnvMCL,Inst->CPXLpMCL,Inst->OptSol,0, NumVar -1);
   if(Inst->CPXStatus)
   {
      cout << "Get solution error" <<endl;
   }

   /* Get the best feasible objective value within timelimit */
   Inst->CPXStatus=CPXgetmipobjval(Inst->CPXEnvMCL,Inst->CPXLpMCL,&(Inst->OptObj));
   if(Inst->CPXStatus)
   {
      cout << "Get objective error" <<endl;
   }

   //粗略统计先，其他的时间啥的回头再慢慢补

#if false //输出最优可行解
   printf("best oa sol:\n tower \n");
   for(int i=0; i< nt;i++)
   {
      if(Inst->OptSol[i] > 0.1)
      {printf("%.0f[%d] ", Inst->OptSol[i], i);}
   }
   printf("\n user \n");
   for(int i=0; i< nu;i++)
   {
      if(Inst->OptSol[nt+i] > 0.1)
      {printf("%.0f[%d] ", Inst->OptSol[nt+i], i);} 
   }
   printf("\n");
      printf("\n case \n");
   for(int i=0; i< nc;i++)
   {
      printf("%.4f[%d] ", Inst->OptSol[nt+nu+i], i); 
   }
   printf("\n");
         printf("\n eta \n");
   for(int i=0; i< nc;i++)
   {
      printf("%.4f[%d] ", Inst->OptSol[nt+nu+nc+i], i); 
   }
   printf("\n");
#endif

   printf("\n  obj = %.9f :\n", Inst->OptObj);
   printf("\n");
   return;
}




int CPXPUBLIC MyCallback_lazy_oa2ben(CPXCENVptr Env, void* CbData, int WhereFrom, void* CbHandle, int* Useraction_p)
{
   Instance* Inst = (Instance*) CbHandle;
   Inst->flag_lazy = true;
   // cout<< "Inst->flag_lazy 1: " << Inst->flag_lazy << endl; //全1
   //Inst->pcolor->pink("MyCallback_lazy_oa_ben > > > > >");
   int nc = Inst->num_cases;
   int nc2 = Inst->num_cases;
   int nt = Inst->num_towers;
   int nu = Inst->num_users; 
   int NumVar = nc + nt + nu + nc2;
   (*Useraction_p) = CPX_CALLBACK_DEFAULT;
   long long CPXNode;
   Inst->CPXStatus = CPXgetcallbacknodeinfo(Env, CbData, WhereFrom, 0, CPX_CALLBACK_INFO_NODE_SEQNUM_LONG, &CPXNode);
   
   if(Inst->CPXStatus)
   {
      cout << "Get node solution error" << endl;
      getchar();

   }
   
   Inst->nodeid = CPXNode;
   /* Get relaxed solution */
   Inst->CPXStatus=CPXgetcallbacknodex(Env, CbData, WhereFrom, Inst->RelaxSol, 0, NumVar - 1);
   if(Inst->CPXStatus)
   {
      cout << "Get node solution error" << endl;
      getchar();
      for(int i=0; i<NumVar; i++) {
         Inst->RelaxSol[i] = 0.0;
      }
   }

   //printf("# occur callbacklazy OA: node %lld \n", Inst->nodeid);
   double obj = 0.0;
   for(int i=nt+nu; i<nt+nu+nc; i++)
   { 
      int idx_k = i-nt-nu;
      // printf("w[%d] = %.6f\n", i - nt-nu, Inst->RelaxSol[i]); 
      obj += Inst->RelaxSol[i] * Inst->cases_weight[idx_k];
   }
   // printf("obj = %.6f\n", obj);
   


   int lazy_addednum = 0;
   Inst->cpxEnv = Env;
   Inst->CbData = CbData;
   Inst->WhereFrom = WhereFrom;
   int num_usrdemand = lazycut_oa2(Inst );
   int num_benders_max =  add_cut_benders_max(Inst);

   // if (Inst->flag_lazy)
   // {
   //    printf("num_lazy_oa1 = %d\n", num_usrdemand);
   //    printf("num_lazy_benders1 = %d\n", num_benders_max);
   // }
   // else
   // {
   //    printf("num_usr_oa1 = %d\n", num_usrdemand);
   //    printf("num_usr_benders1 = %d\n", num_benders_max);      
   // }
   
   
  
   //Inst->pcolor->red("finish add usr lazy cut one time");
   
   return 0;
}

int CPXPUBLIC MyCallback_user_oa2ben(CPXCENVptr Env, void* CbData, int WhereFrom, void* CbHandle, int* Useraction_p)
{
   Instance* Inst = (Instance*) CbHandle;
   Inst->flag_lazy = false;
   // cout << "Inst->flag_lazy 2 " << Inst->flag_lazy<< endl;//全0
   //Inst->pcolor->pink("MyCallback_lazy_oa_ben > > > > >");
   int nc = Inst->num_cases;
   int nc2 = Inst->num_cases;
   int nt = Inst->num_towers;
   int nu = Inst->num_users; 
   int NumVar = nc + nt + nu + nc2;
   (*Useraction_p) = CPX_CALLBACK_DEFAULT;
   long long CPXNode;
   Inst->CPXStatus = CPXgetcallbacknodeinfo(Env, CbData, WhereFrom, 0, CPX_CALLBACK_INFO_NODE_SEQNUM_LONG, &CPXNode);
   
   if(Inst->CPXStatus)
   {
      cout << "Get node solution error" << endl;
      getchar();

   }
   
   Inst->nodeid = CPXNode;
   /* Get relaxed solution */
   Inst->CPXStatus=CPXgetcallbacknodex(Env, CbData, WhereFrom, Inst->RelaxSol, 0, NumVar - 1);
   if(Inst->CPXStatus)
   {
      cout << "Get node solution error" << endl;
      getchar();
      for(int i=0; i<NumVar; i++) {
         Inst->RelaxSol[i] = 0.0;
      }
   }

   //printf("# occur callbacklazy OA: node %lld \n", Inst->nodeid);
   double obj = 0.0;
   for(int i=nt+nu; i<nt+nu+nc; i++)
   { 
      int idx_k = i-nt-nu;
      // printf("w[%d] = %.6f\n", i - nt-nu, Inst->RelaxSol[i]); 
      obj += Inst->RelaxSol[i] * Inst->cases_weight[idx_k];
   }
   // printf("obj = %.6f\n", obj);
   


   int lazy_addednum = 0;
   Inst->cpxEnv = Env;
   Inst->CbData = CbData;
   Inst->WhereFrom = WhereFrom;
   int num_usrdemand = lazycut_oa2(Inst );
   int num_benders_max =  add_cut_benders_max(Inst);

   // if (Inst->flag_lazy)
   // {
   //    printf("num_lazy_oa2 = %d\n", num_usrdemand);
   //    printf("num_lazy_benders2 = %d\n", num_benders_max);
   // }
   // else
   // {
   //    printf("num_usr_oa2 = %d\n", num_usrdemand);
   //    printf("num_usr_benders2 = %d\n", num_benders_max);      
   // }
   
   //Inst->pcolor->red("finish add usr lazy cut one time");
   
   return 0;
}

void Solveoa2BendersModel(Instance *Inst)
{
   Inst->pcolor->pink("   SolveoaBendersModel");
   int nc = Inst->num_cases;
   int nc2 = Inst->num_cases; 
   int nt = Inst->num_towers;
   int nu = Inst->num_users; 
   int NumVar = nc + nt + nu + nc2; 
   GmColor pcolor; 

   CPXsetintparam (Inst->CPXEnvMCL, CPX_PARAM_SCRIND, CPX_ON); //输出cplex求解过程到控制台

   if(Inst->CPXSeed != -1)
   {
      Inst->CPXStatus = CPXsetintparam (Inst->CPXEnvMCL, CPX_PARAM_RANDOMSEED, Inst->CPXSeed);
      assert(!Inst->CPXStatus);
   }

   //使用原模型callback
   CPXsetintparam(Inst->CPXEnvMCL, CPX_PARAM_MIPCBREDLP, CPX_OFF);

   /* Set relative tolerance */
   Inst->CPXStatus = CPXsetdblparam (Inst->CPXEnvMCL, CPX_PARAM_EPAGAP, 0.0); //相对误差
   assert(!Inst->CPXStatus);

   /* Set a tolerance */
   Inst->CPXStatus = CPXsetdblparam (Inst->CPXEnvMCL, CPX_PARAM_EPGAP, 0.0); //绝对误差
   assert(!Inst->CPXStatus);

   /* Set number of CPU*/
   Inst->CPXStatus = CPXsetintparam (Inst->CPXEnvMCL, CPX_PARAM_THREADS, Inst->NumCPU);
   assert(!Inst->CPXStatus);


   // usrcut callback
   Inst->flag_lazy = false;
   Inst->CPXStatus = CPXsetusercutcallbackfunc(Inst->CPXEnvMCL, MyCallback_user_oa2ben, Inst);
   // assert(!Inst->CPXStatus);

   // lazy callback
   Inst->flag_lazy = true;
   Inst->CPXStatus = CPXsetlazyconstraintcallbackfunc(Inst->CPXEnvMCL, MyCallback_lazy_oa2ben, Inst);
   assert(!Inst->CPXStatus);

   /* Set time limit */
   Inst->CPXStatus = CPXsetdblparam (Inst->CPXEnvMCL, CPX_PARAM_TILIM, Inst->TimeLimit);
   assert(!Inst->CPXStatus);

   /* CPX optimization process */
   Inst->CPXStatus=CPXmipopt(Inst->CPXEnvMCL,Inst->CPXLpMCL);
   if(Inst->CPXStatus)
   {
      cout << "CPX opt error" <<endl;
   }

   /* Get the best feasible solution within timelimit */
   // 0                                获得解的begin
   // NumVertex_square + Inst->NumEdge 获得解的end
   Inst->CPXStatus=CPXgetmipx(Inst->CPXEnvMCL,Inst->CPXLpMCL,Inst->OptSol,0, NumVar -1);
   if(Inst->CPXStatus)
   {
      cout << "Get solution error" <<endl;
   }

   /* Get the best feasible objective value within timelimit */
   Inst->CPXStatus=CPXgetmipobjval(Inst->CPXEnvMCL,Inst->CPXLpMCL,&(Inst->OptObj));
   if(Inst->CPXStatus)
   {
      cout << "Get objective error" <<endl;
   }

   //粗略统计先，其他的时间啥的回头再慢慢补

#if false //输出最优可行解
   printf("best oa sol:\n tower \n");
   for(int i=0; i< nt;i++)
   {
      if(Inst->OptSol[i] > 0.1)
      {printf("%.0f[%d] ", Inst->OptSol[i], i);}
   }
   printf("\n user \n");
   for(int i=0; i< nu;i++)
   {
      if(Inst->OptSol[nt+i] > 0.1)
      {printf("%.0f[%d] ", Inst->OptSol[nt+i], i);} 
   }
   printf("\n");
      printf("\n case \n");
   for(int i=0; i< nc;i++)
   {
      printf("%.4f[%d] ", Inst->OptSol[nt+nu+i], i); 
   }
   printf("\n");
         printf("\n eta \n");
   for(int i=0; i< nc;i++)
   {
      printf("%.4f[%d] ", Inst->OptSol[nt+nu+nc+i], i); 
   }
   printf("\n");
#endif

   printf("\n  obj = %.9f :\n", Inst->OptObj);
   printf("\n");
   return;
}


/*         clean       */

void CleansmModel(Instance* Inst)
{
   Inst->CPXStatus=CPXfreeprob(Inst->CPXEnvMCL,&(Inst->CPXLpMCL));
   if(Inst->CPXStatus)
   {
      cout << "Free prob error" <<endl;
   }

   Inst->CPXStatus=CPXcloseCPLEX(&(Inst->CPXEnvMCL));
   if(Inst->CPXStatus)
   {
      cout << "Close CPX error" <<endl;
   }

   if(Inst->RelaxSol!=nullptr)
      delete[] Inst->RelaxSol;
   if(Inst->OptSol != nullptr)
      delete[] Inst->OptSol;
   return;
}

/*         other       */

int detect_fth(vector<int>& father, int idx)
{
   while(father[idx] != idx)
   {
      idx = father[idx];
   }
   return idx;
}

void mclpre(Instance *Inst)
{
   //TODO 数据构造限制一下塔的距离，塔的范围变小，数量暴增；应该是 mip 仍然会难求，但是dp很简单
   int nt = Inst->num_towers;
   int nu = Inst->num_users; 
   GmColor pcolor; 

   //vector 的默认初始是clear了的
   Inst->trans_t.resize(nt);

   //Inst->trans_u.resize(nu);

   //注意前面已经保证user的neighbor 有序
   vector<int> father(nu);
   for(int i=0; i<nu; i++)
   {
      father[i] = i;
   }
   for(int i=0; i<nt; i++)
   {
      for(int nbu = 0; nbu < Inst->trans_t[i].NbV.size(); nbu++)
      {
         int user = Inst->trans_t[i].NbV[nbu];
         if(father[user] != user)
         {
            continue;
         }
         for(int secu = nbu+1; secu < Inst->trans_t[i].NbV.size(); secu ++)
         {
            int secuser = Inst->trans_t[i].NbV[secu]; 
            if(father[secuser] != secuser)
            {
               continue;
            }
            if(Inst->trans_u[user].NbV.size() != Inst->trans_u[secuser].NbV.size())
            {
               continue;
            }

            bool flag = true;  

            for(int j=0; j< Inst->trans_u[user].NbV.size(); j++)
            {
               if( Inst->trans_u[user].NbV[j] != Inst->trans_u[secuser].NbV[j])
               {
                  flag = false;
                  break;
               }
            }
            if(flag == false)
            {
               continue;
            }

            father[detect_fth( father, user) ] = father[ detect_fth(father, secuser)];
         }
      }
      //printf("i = %d gap = %d %d\n",i, lm_gap, rm_gap);
   }


   int truenu = 0;
   for(int i=0; i< father.size(); i++)
   {
      if(father[i] == i)
      {
         truenu ++;
      }
   }

   //vector 的默认初始是clear了的
   Inst->fir_t.resize(nt);
   Inst->fir_u.resize(truenu);
   

   vector<int> newidx(nu);
   for(int i=0; i<nu; i++)
   {
      newidx[i] = -1;
   }

   int user_flag = 0; 
   for(int i=0; i< nt; i++)
   {
      for(int nbu = 0; nbu < Inst->trans_t[i].NbV.size(); nbu ++)
      {
         int user = Inst->trans_t[i].NbV[nbu];
         if(father[user] == user)
         {
             if(newidx[user] >= 0)
             {
                  Inst->fir_t[i].NbV.push_back(newidx[user]);
                  Inst->fir_u[ newidx[user] ].NbV.push_back(i);
                  //Inst->trans_t[i].NbV.push_back(j);
             }
             else
             {
                newidx[user] = user_flag;
                Inst->fir_t[i].NbV.push_back(user_flag);  
                Inst->fir_u[user_flag].NbV.push_back(i);
                Inst->fir_u[user_flag].value = 0.0;
                user_flag ++;
             }
         }
      }
   }

   //val use 1 add 
   for(int i=0; i<nu; i++)
   {
      int fau = detect_fth( father, i); 
      if(newidx[fau] < 0)
      {
         continue;
      }
      Inst->fir_u[ newidx[fau] ].value += 1.0;  
      //printf("[father]----- i = %d f= %d newf = %d  val = %.2f\n", i, fau, newidx[fau] , Inst->fir_u[ newidx[fau] ].value);
   }

   printf("nt =  %d nu = %d after nu = %d\n", nt, nu, truenu);
   //printf("Inst old ntu = %d %d new ntu = %d %d\n", 
   //Inst->trans_t.size(), Inst->trans_u.size(), Inst->fir_t.size(), Inst->fir_u.size());
   cout <<"Inst old  and new ntu: ";
   cout << Inst->trans_t.size() <<" " << Inst->trans_u.size() <<" " <<  Inst->fir_t.size() << " " << Inst->fir_u.size() << endl;
   Inst->num_users = truenu;

   double ck_sumval = 0.0;
   for(int i=0; i<truenu;i++)
   {
      ck_sumval += Inst->fir_u[i].value;
   }
   printf("ck sumval = %.2f\n", ck_sumval);
   //getchar();

   //printf("finish mclpre; waiting ...\n");
   //getchar();
   return;
}

bool compare2(const pair<int, int>& lhs, const pair<int, int>& rhs) {
   return lhs.first < rhs.first;
}

bool cover_than(boost::dynamic_bitset<> &conditiona, boost::dynamic_bitset<> &conditionb)
{
   if(conditiona.size() < conditionb.size())
      return false;

   int posa = conditiona.find_first();
   int posb = conditionb.find_first();

   while(posb != boost::dynamic_bitset<>::npos)
   {
      //printf("---- %d %d\n", posa, posb);
      if(posa == boost::dynamic_bitset<>::npos) 
      {
         return false;
      }
      if(posa < posb)
      {
         posa = conditiona.find_next(posa);
      }
      else if(posa == posb)
      {
         posa = conditiona.find_next(posa);
         posb = conditionb.find_next(posb);
      }
      else
      {
         return false;
      }

   }

   //getchar();
   return true;
}

int getcondind(boost::dynamic_bitset<> &condition)
{
   int pos = condition.find_first();
   int condind = 0;
   while (pos != boost::dynamic_bitset<>::npos) {
      if(pos == 0)
      { condind += 1; }
      else if(pos == 1)
      { condind += 2; }
      else if(pos == 2)
      { condind += 4; }
      else if(pos == 3)
      { condind += 8; }
      else if(pos == 4)
      { condind += 16; }
      else if(pos == 5)
      { condind += 32; }
      else
      {printf("warning !!!! pos = %d\n", pos);getchar();}

      pos = condition.find_next(pos);
   }
   return condind;
}

void modifyMaxcondVal(Instance *Inst, vector<double>& maxcondval, vector<int>& maxcondvalind, gmInner& top, int condall) 
{
   int condind = getcondind(top.condition);
   int use_cd_ind = top.numused * condall + condind;
   if(maxcondval[use_cd_ind] < top.val)
   {
      maxcondval[use_cd_ind] = top.val;
      maxcondvalind[use_cd_ind] = top.id;
   }
}

void modifyMaxVal(Instance *Inst, vector<double>& maxval, vector<int>& maxvalind, gmInner& xx) 
{
   if(maxval[xx.numused] < xx.val)
   {
      maxval[xx.numused] = xx.val;
      int flag = xx.numused+1;
      while(flag <= Inst->K && maxval[flag] < maxval[xx.numused])
      {
         maxval[flag] = maxval[xx.numused];
         maxvalind[flag] = xx.id;
         flag ++;
      }
   }
}

void mcldp(Instance *Inst)
{
   bool debug = true;
   printf("[mcldp] tower upper bound = %d\n", Inst->K);
   //TODO presolve if tower not cover any user, delete 
   //
   int nt = Inst->num_towers;
   int nu = Inst->num_users; 
   GmColor pcolor; 

   vector<Vertex>* tower_ptr = nullptr;
   vector<Vertex>* user_ptr  = nullptr;

   if (!Inst->usepre) 
   {
      tower_ptr = &(Inst->trans_t);
      user_ptr  = &(Inst->trans_u);
   } 
   else 
   {
      tower_ptr = &(Inst->fir_t);
      user_ptr  = &(Inst->fir_u);
   }

   vector<pair<int, int>> gmpairs;

   int max_gap = -1000-nu;
   for(int i=0; i<nt; i++)
   {
      //printf("-----t----- %d\n", i);
      int lm_gap = 1000+nu;
      int rm_gap = -1000-nu;

      if((*tower_ptr)[i].NbV.size() == 0)
      {
         continue;
         printf("warning!!!!!!!! tower used = 0\n");
         getchar();
      }

      for(int nbu = 0; nbu < (*tower_ptr)[i].NbV.size(); nbu++)
      {
         //printf("hash88 t %d u %d\n",i , (*tower_ptr)[i].NbV[nbu]);
         if(lm_gap > (*tower_ptr)[i].NbV[nbu] )
         {
            lm_gap = (*tower_ptr)[i].NbV[nbu];
         }
         if(rm_gap < (*tower_ptr)[i].NbV[nbu]) 
         {
            rm_gap =  (*tower_ptr)[i].NbV[nbu];
         }
      }


      if(max_gap < (1 + rm_gap - lm_gap) )
      {
         max_gap = (1 + rm_gap - lm_gap);
         printf("i = %d maxgap = %d gap = %d(%.2f %.2f) %d(%.2f %.2f) \n",i, max_gap,  
               lm_gap, Inst->users[lm_gap].x, Inst->users[lm_gap].y, 
               rm_gap, Inst->users[rm_gap].x, Inst->users[rm_gap].y);

      }
      //printf("t %d last user = %d\n", i, rm_gap);
      gmpairs.push_back(make_pair(rm_gap, i));
      //if(i%100==0)
      //{
      //   getchar();
      //}
   }

   sort(gmpairs.begin(), gmpairs.end(), compare2);

   pcolor.green("users = %d [maxgap] %d usepre %d\n", Inst->num_users, max_gap, Inst->usepre); 
   //gmInner x(3);
   //printf("gminner size = %d\n", (int) x.condition.size());
   //for(int i=0; i<x.condition.size(); i++)
   //{
   //   cout << "[gminner] = " << x.condition[i] << endl;
   //}
   
   priority_queue<gmInner, vector<gmInner>, Compare_pri> pq[2];
   for(int i=0; i<2; i++)
   {
      while(!pq[i].empty())
      {
         pq[i].pop();
      }
   }
   int condall = 1;
   for(int h = 0; h<max_gap;h++)
   {
      condall *= 2;
   }

   Inst->set_contain.resize(condall);
   gmInner pp(max_gap);
   gmInner qq(max_gap);
   for(int i=0; i< condall; i++)
   {
      int ii = i;
      for(int idxi =0; idxi<condall; idxi++)
      {
         if(ii%2 == 1)
         {
            pp.condition[idxi] = 1;
         }
         else
         {
            pp.condition[idxi] = 0;
         }
         ii /= 2;
      }

      for(int j=0; j< condall; j++)
      {
         int jj = j;
         for(int idxj =0; idxj<condall; idxj++)
         {
            if(jj%2 == 1)
            {
               qq.condition[idxj] = 1;
            }
            else
            {
               qq.condition[idxj] = 0;
            }
            jj /= 2;
         }

         //这么写是为了包括相等
         if( cover_than( qq.condition, pp.condition)) 
         {
            Inst->set_contain[i].contained.push_back(j);
         }
         else
         {
            Inst->set_contain[i].contain.push_back(j);
         }
      }
   }

   vector<double> maxval(Inst->K+1);
   vector<int> maxvalind(Inst->K+1);
   // condall * k + cd
   vector<double> maxcondval((Inst->K+1) * condall +1 );
   vector<int> maxcondvalind( (Inst->K+1) * condall +1 );


   for(int bgi=0; bgi<gmpairs.size(); bgi++)
   {
      //这里注意下标是1开始
      //condall 是从0开始
      for(int vv=0; vv<= Inst->K; vv++)
      {
         maxval[vv] = -1.0;
         for(int vs = 0; vs < condall; vs ++)
         {
            maxcondval[vv*condall + vs] = -1.0;
         }
      }
      int innerid = 0;
      int tower = gmpairs[bgi].second;         
      //printf("[mcldp] tower %d %d last user = %d\n", i, tower,  pairs[i].first );
      //put alone
      gmInner xx(max_gap);

      if(gmpairs[bgi].first < max_gap)
      {
         xx.pos = 0;
      }
      else
      {
         // xx.pos + (max_gap-1) = pairs[i].first
         xx.pos = gmpairs[bgi].first - (max_gap-1); 
      }
      xx.numused = 1;
      xx.val = 0;
      for(int j=0; j < (*tower_ptr)[tower].NbV.size(); j++)
      {
         int nbv = (*tower_ptr)[tower].NbV[j];
         int cd = nbv - xx.pos;
         //printf("i = %d cd == %d\n",i, cd);
         xx.condition[cd] = 1;
      }
      xx.id = innerid;
      innerid ++;
      modifyMaxVal(Inst, maxval, maxvalind, xx);
      pq[1].push(xx);

      while(!pq[0].empty())
      {
         const gmInner top = move(pq[0].top());

         //printf("==========================>>>>\n");
         //printf("pos = %d numused = %d val = %.2f \n", top.pos, top.numused, top.val);
         //for(int j = 0; j<max_gap; j++)
         //{
         //   printf("%d",(int)top.condition[j]);
         //}
         //printf("\n========================= <<<<\n");

         if(gmpairs[bgi].first < max_gap)
         {
            xx.pos = 0;

            //不加本塔
            xx.numused = top.numused;
            xx.val = 0;
            //if(top.val >= 0.0000001 || top.pos > 0)
            //{
            //   printf("gm warning!\n");
            //   getchar(); 
            //}
            xx.condition = top.condition;

            xx.id = innerid;
            innerid ++;
            modifyMaxVal(Inst, maxval, maxvalind, xx);
            pq[1].push(xx);

            //加本塔 
            if(top.numused+1 <= Inst->K)
            {
               xx.numused = top.numused + 1;
               for(int j=0; j < (*tower_ptr)[tower].NbV.size(); j++)
               {
                  int nbv = (*tower_ptr)[tower].NbV[j];
                  int cd = nbv - xx.pos;
                  xx.condition[cd] = 1;
               }
               xx.id = innerid;
               innerid ++;
               modifyMaxVal(Inst, maxval, maxvalind, xx);
               pq[1].push(xx);
            }

            pq[0].pop();
            continue;
         }

         xx.pos = gmpairs[bgi].first - (max_gap-1);
         if(top.pos + (max_gap-1) < xx.pos ) 
         {
            //不加本塔
            xx.numused = top.numused;
            xx.val = top.val;

            int pos = top.condition.find_first();
            while (pos != boost::dynamic_bitset<>::npos) {
               xx.val += (*user_ptr)[top.pos + pos].value; 
               pos = top.condition.find_next(pos);
            }
            //printf("hhaha =%.2f %.2f\n", xx.val - top.val, (double)(int)top.condition.count());

            xx.id = innerid;
            innerid ++;
            xx.condition.reset();
            modifyMaxVal(Inst, maxval, maxvalind, xx);
            pq[1].push(xx);

            //加本塔 
            if(top.numused +1 <= Inst->K)
            {
               xx.numused = top.numused + 1;
               for(int j=0; j < (*tower_ptr)[tower].NbV.size(); j++)
               {
                  int nbv = (*tower_ptr)[tower].NbV[j];
                  int cd = nbv - xx.pos;
                  xx.condition[cd] = 1;
               }
               xx.id = innerid;
               innerid ++;
               modifyMaxVal(Inst, maxval, maxvalind,  xx);
               pq[1].push(xx);
            }
         }
         else
         {
            //注意原本的得放进去 上一个情况原本不要 
            //1229 这个情况不需要
            //pq[(flag+1)%2].push(top);
            //xx.pos = gmpairs[i].first - (max_gap-1);
            int mvnum = xx.pos - top.pos;
            double val_sum = 0.0;
            boost::dynamic_bitset<> midc = (top.condition << (max_gap - mvnum));
            int pos = midc.find_first();

            //printf("876--\n");
            //for(int j = 0; j<max_gap; j++)
            //{
            //   printf("%d",(int)midc[j]);
            //}
            //printf("\n987<<<--\n");

            //printf("--\n");
            while (pos != boost::dynamic_bitset<>::npos) {
               val_sum += (*user_ptr)[top.pos + pos- (max_gap - mvnum)].value; 

               //printf(",axgap-vmvnum = %d\n", max_gap - mvnum);
               //printf("%d + %d = %d %.2f  valsum = %.2fhash33: =====\n",top.pos ,pos,top.pos+pos, (*user_ptr)[top.pos + pos].value,val_sum);
               pos = midc.find_next(pos);
            }

            //不加本塔  想一下不加本塔和原本直接放进去是不是同一个情况 ans 直接abandon之前的情况
            xx.val = top.val + val_sum;
            xx.condition = (top.condition >>  mvnum );
            xx.numused = top.numused;
            xx.id = innerid;
            innerid ++;
            modifyMaxVal(Inst, maxval, maxvalind, xx);
            pq[1].push(xx);

            //加本塔 有些值不加本塔给了就重复赋值了
            if(top.numused+1 <= Inst->K)
            {
               xx.numused = top.numused + 1;
               for(int j=0; j < (*tower_ptr)[tower].NbV.size(); j++)
               {
                  int nbv = (*tower_ptr)[tower].NbV[j];
                  int cd = nbv - xx.pos;
                  xx.condition[cd] = 1;
               }
               xx.id = innerid;
               innerid ++;
               modifyMaxVal(Inst, maxval, maxvalind,  xx);
               pq[1].push(xx);
            }
         }

         pq[0].pop();
      }

      //post adjust
      if(!pq[1].empty())
      {

         gmInner yy = move(pq[1].top()); 
         pq[1].pop();

         while(!pq[1].empty())
         {
            //const gmInner& top = pq[1].top();
            gmInner top = move(pq[1].top());
            pq[1].pop();
            if(top.pos != yy.pos)
            {
               printf("gmwarning34 ! !!!\n");
               getchar();
            }


            modifyMaxcondVal(Inst, maxcondval, maxcondvalind, top, condall); 



            double valsum = 0.0;
            //printf("--\n");

            //gm warn if use pre, should be false
            if(true)
            {
               valsum += top.condition.count();
            }
            else
            {
               int pos = top.condition.find_first();
               while (pos != boost::dynamic_bitset<>::npos) {
                  valsum += (*user_ptr)[top.pos + pos].value; 
                  //printf("%d + %d = %d %.2f  valsum = %.2fhash33: =====\n",top.pos ,pos,top.pos+pos, (*user_ptr)[top.pos + pos].value,val_sum);
                  pos = top.condition.find_next(pos);
               }
            }

            bool numerical_2025_0430 = false;
            //TODO val 可能有精度问题 回头得搞成int
            // used t 记一个前面遇到过的最大val进行剪枝
            //1. usedt a <= b;  condition a cvby b; aval + cdnum >= bval + cdnum  >>> use a
            //2. usedt a <= b;  condition b cvby a; aval >= bval  >>> use a  
            //TODO maxval he maxcondval 单独出去专门赋值 用vector是不是更快，给优先队列的时候同步一个vec，或者那时候就赋值
            //
            //TODO 情况1不一定被包含，只要相交的数量（直接for求很快都是1佳佳）+ val > count + val 即可
            bool ctflag = false;
            int condind = getcondind(top.condition);
            //1. usedt a <= b;  condition a cvby b; aval + cdnum >= bval + cdnum  >>> use a
            //TODO NOTE 注意！ contain 不代表包含 而是除了包含他的其他。做取交运算
            if(true)
            for(int i=0; i<Inst->set_contain[condind].contain.size(); i++)
            {
               int fa_condind = Inst->set_contain[condind].contain[i];
               int fa_use_cd_ind = top.numused * condall + fa_condind;
               int fa_count = 0;
               int flag =0;
               int ff = fa_condind;
               while(ff)
               {
                  if(ff%2 == 1 && top.condition[flag] == 1)
                  {
                     fa_count ++;
                  }
                  ff/=2;
                  flag ++;
               }

               if( maxcondval[ fa_use_cd_ind ] + fa_count >= top.condition.count() + top.val  && maxcondvalind[ fa_use_cd_ind ] != top.id)
               {
                  ctflag = true;
                  break;
               }

            }
            //2. usedt a <= b;  condition b cvby a; aval >= bval  >>> use a  
            if(true && !ctflag)
            for(int i=0; i<Inst->set_contain[condind].contained.size(); i++)
            {
               int fa_condind = Inst->set_contain[condind].contained[i];
               int fa_use_cd_ind = top.numused * condall + fa_condind;
               if( maxcondval[ fa_use_cd_ind ] >= top.val && maxcondvalind[ fa_use_cd_ind ] != top.id)
               {
                  ctflag = true;
                  break;
               }
            }
            if(ctflag)
            {
               continue;
            }

            //TODO 先find最大再删除，或者怎么弄一下顺虚
            //TODO !!!!这里逻辑budui 
            if(maxval[top.numused] > (top.val + valsum) && maxvalind[top.numused] != top.id)
            {
               continue;
            }

            if(cover_than(yy.condition, top.condition) && yy.numused <= top.numused && yy.val >= top.val )
            {
               //printf("\n");
               //for(int ss = 0; ss< max_gap; ss++)
               //{
               //   printf("%d", (int)yy.condition[ss]);
               //}
               //printf("\n");

               //for(int ss = 0; ss< max_gap; ss++)
               //{
               //   printf("%d", (int)top.condition[ss]);
               //}
               //printf("\n ====\n");
               continue;
               printf("occur\n");
               getchar();
            }

            if(top.condition == yy.condition && yy.numused == top.numused)
            {
               if(yy.val < top.val)
               {
                  yy.val = top.val;
               }
               continue;
            }
            else
            {
               if(yy.numused <= Inst->K)  
               {
                  //printf("%.2f] ",yy.val );
                  pq[0].push(yy);
               }
               yy = top;
            }
         }

         //some condition, add future TODO
         if(yy.numused <= Inst->K)  
         {
            //printf("%.2f] ",yy.val );
            pq[0].push(yy);
         }
      }

      
      pcolor.red("[mcldp] tower bgi = %d  priqsize = %d %d pos = %d", bgi, pq[0].size(), pq[1].size(), xx.pos);
      if(false)
      {
         for(int j=0; j < (*tower_ptr)[tower].NbV.size(); j++)
         {
            int nbv = (*tower_ptr)[tower].NbV[j];
            printf("%d[%.2f] ", nbv, (*user_ptr)[nbv].value );
         }
         printf("\n");

         auto temp_pq = pq[0]; // 复制一份 priority_queue
         while (!temp_pq.empty()) {
            gmInner top = move(temp_pq.top());
            printf("======>> pos %4d use %4d val %10.2f ", top.pos, top.numused, top.val);
            for(int ss = 0; ss< max_gap; ss++)
            {
               printf("%d", (int)top.condition[ss]);
            }
            printf("\n");
            temp_pq.pop();
         }
         getchar();
      }
   }

   double ansval = 0;

   while(!pq[0].empty())
   {
      gmInner top = move(pq[0].top());
      
      //printf("%.2f) ",top.val );

      if(top.numused <= Inst->K)
      {
         double aa = top.val;
         int pos = top.condition.find_first();
         while (pos != boost::dynamic_bitset<>::npos) {
            aa += (*user_ptr)[top.pos + pos].value; 
            pos = top.condition.find_next(pos);
         }

         if(ansval < aa)
         {
            ansval = aa;
         }
         //printf("[inloop] ansval = %.2f top val %.2f pos = %d usednum = %d \n", ansval,top.val, top.pos,  top.numused);
      }

      pq[0].pop();
   }

   printf("ansval = %.2f End\n", ansval);

   return;
}










