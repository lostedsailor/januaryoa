#ifndef MCL__HHH_H
#define MCL__HHH_H

#include"mcl_data.h"
#include <bitset>
#include<boost/dynamic_bitset.hpp>
#include <algorithm>

void BuildsmModel(Instance *Inst);
void BuildoaModel(Instance *Inst);
void Buildoa2Model(Instance *Inst);
void Buildoa2BendersModel(Instance *Inst);

void CleansmModel(Instance *Inst);

void SolvesmModel(Instance *Inst);
void SolveoaModel(Instance *Inst);
void Solveoa2Model(Instance *Inst);
void Solveoa2BendersModel(Instance *Inst);

void mcldp(Instance *Inst);
void mclpre(Instance *Inst);









#endif
