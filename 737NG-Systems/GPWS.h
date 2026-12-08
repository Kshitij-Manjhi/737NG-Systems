#pragma once

void GPWS_Init();
void GPWS_Update(double radioHeight, double decisionHeight);
void GPWS_Update(double radioHeight, double indicatedAltitude,double decisionHeight);
void GPWS_Shutdown();