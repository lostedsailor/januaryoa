#ifndef mcl_data__HHH_H
#define mcl_data__HHH_H

#include"../gm_lib/lgm.h"
#include"../gm_lib/gm_color.h"
#include"../gm_lib/gm_time.h"
#include <cplex.h>
#include<boost/dynamic_bitset.hpp>

class SetContain
{
   public:
      vector<int> contain;
      vector<int> contained;
};

class Pos
{
   public:
      double x;
      double y;
};


class gmInner
{
   // pos <=  ..  <pos + maxgap
   public:
      int id;
      int pos;
      int numused;
      double val; 
      boost::dynamic_bitset<> condition;

      gmInner(size_t n) : pos(-1), val(-1), condition(n) {}
};

struct Compare_pri {
   bool operator()(const gmInner& a, const gmInner& b) const {
      //if (a.pos != b.pos)
      //   return a.pos > b.pos; // 小的优先
      
      if (a.numused != b.numused)
         return a.numused > b.numused;
      if (a.val != b.val)
         return a.val < b.val;
      return a.condition < b.condition; // 比较 condition
   }
};

class Vertex
{
   public:
      vector<int> NbV; //all neighbor vertices of this point
      vector<int> NbE;
     double value = 0;
      int Degree = 0; /* Degree of this vertex */
};

class Edge
{
   public:
      int V1,V2;
};

class Instance
{
   public:
      char* File; /* Input network file */
      double TimeLimit = 3600;//20000; /* Timelimit */
      double lazy_eps = 1e20;
      double user_eps = 1e20;
      int user_max = 0;
      
      GmColor* pcolor;
      GmTime* gm_time;

      
      vector<SetContain> set_contain;

      //origin data
      
      int num_cases; //  k
      int num_towers; // i
      int num_users; // j 
      int num_pick;  // B
      double radius;

      double mapx;
      double mapy;
      double R;
      int K; // tower upper bound

      std::vector<Pos> towers;
      std::vector<Pos> users;
      std::vector<double> cases_weight;
      std::vector<double> cases_baseprofit;
      std::vector<std::vector<double>> users_weight;
      std::vector<int> towers_coef;
      std::vector<int> users_coverage;

      //trans data
      vector<Vertex> trans_t;
      vector<Vertex> trans_u;

      //further data
      bool usepre = true;
      vector<Vertex> fir_t;
      vector<Vertex> fir_u;

      //true lazy false usrcut
      bool flag_lazy;

      //cplex
      CPXENVptr CPXEnvMCL; /* CPX environment point for the cep model */
      CPXLPptr  CPXLpMCL; /* CPX Lp point for the cep model */
      double CPXSolvingTime; /* CPX solving time */
      int CPXSeed = -1;
      int CPXStatus; /* CPX setting status */
      int CPXLpStat; /* CPX Lp status */
      int NumCPU = 1; /* CPU number */
      int open_outputto_screen = 1;

      ///* Solution and statistics */
      double* OptSol = nullptr; /* The optimal solution within timelimit */
      double OptObj; /* The optimal objective value */

      long long nodeid = -1;

      //callback 函数数据
      double* RelaxSol; /* Relaxed solution during in node */
      double RelaxObj; /* Relaxed objective value in node */
      CPXCENVptr cpxEnv;
      void* CbData;
      int WhereFrom;

      //user cut
      //double* CutVal; /* Coefficient value vector of user cutting plane */
      //int* CutInd; /* Index vector of user cutting plane */
      //double CutRhs; /* Right hand side value of user cutting plane */
      //int uercut_addnumPer;

      //debug check
      double obj_ub;
      double obj_lb;
};


class TowerScore
{
   public:
      double score;
      int id_t;
};

#endif
