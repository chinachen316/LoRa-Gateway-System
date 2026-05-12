#ifndef __APP_LOCATION_H__
#define __APP_LOCATION_H__

#include "IntGPSAT6558R.h"
#include "Int_DS35535.h"
#include "int_QS100.h"
#include "cjson.h"
#include "stdlib.h"


void App_location_Get_GPS();

void App_location_Get_Step();

void App_location_Data_to_Json();

void App_location_Send_Data();






#endif // !


