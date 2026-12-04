//------------------------------------------------------------------------------
//
//  737NG-Systems
//  
//	Description:
//				Currently requests Radio Height and Decision Height of 
//				aircraft
//------------------------------------------------------------------------------

#include <windows.h>
#include <tchar.h>
#include <stdio.h>
#include <strsafe.h>

#include "SimConnect.h"

int     quit = 0;
HANDLE  hSimConnect = NULL;

struct Struct1
{
    char title[256];
    double RADIO_HEIGHT;
    double DECISION_HEIGHT;
};

static enum EVENT_ID {
    EVENT_SIM_START,
    EVENT_SIM_STOP,
};

static enum DATA_DEFINE_ID {
    DEFINITION_1,
};

static enum DATA_REQUEST_ID {
    REQUEST_1,
};

void CALLBACK MyDispatchProcRD(SIMCONNECT_RECV* pData, DWORD cbData, void* pContext)
{
    HRESULT hr;

    switch (pData->dwID)
    {
    case SIMCONNECT_RECV_ID_EVENT:
    {
        SIMCONNECT_RECV_EVENT* evt = (SIMCONNECT_RECV_EVENT*)pData;

        switch (evt->uEventID)
        {
        case EVENT_SIM_STOP:
            //printf("\nEVENT_SIM_STOP");
            break;
        case EVENT_SIM_START:

            //printf("\nEVENT_SIM_START");
            // Now the sim is running, request information on the user aircraft
            hr = SimConnect_RequestDataOnSimObject(hSimConnect, REQUEST_1, DEFINITION_1, SIMCONNECT_OBJECT_ID_USER, SIMCONNECT_PERIOD_SECOND);

            break;

        default:
            break;
        }
        break;
    }

    case SIMCONNECT_RECV_ID_SIMOBJECT_DATA_BYTYPE:
    {
        //printf("\nSIMCONNECT_RECV_ID_SIMOBJECT_DATA_BYTYPE\n");
        SIMCONNECT_RECV_SIMOBJECT_DATA_BYTYPE* pObjData = (SIMCONNECT_RECV_SIMOBJECT_DATA_BYTYPE*)pData;

        switch (pObjData->dwRequestID)
        {
        case REQUEST_1:
        {
            DWORD ObjectID = pObjData->dwObjectID;
            Struct1* pS = (Struct1*)&pObjData->dwData;
            if (SUCCEEDED(StringCbLengthA(&pS->title[0], sizeof(pS->title), NULL))) // security check
            {
                printf("\rObjectID=%d  Title=\"%s\" Radio Height=%.2f Decisioni Height=%.2f", ObjectID, pS->title, pS->RADIO_HEIGHT, pS->DECISION_HEIGHT);
            }
            break;
        }

        default:
            break;
        }
        break;
    }

    case SIMCONNECT_RECV_ID_SIMOBJECT_DATA:
    {
        //printf("\nSIMCONNECT_RECV_ID_SIMOBJECT_DATA\n");
        SIMCONNECT_RECV_SIMOBJECT_DATA* pObjData = (SIMCONNECT_RECV_SIMOBJECT_DATA*)pData;

        switch (pObjData->dwRequestID)
        {
        case REQUEST_1:

            DWORD ObjectID = pObjData->dwObjectID;

            Struct1* pS = (Struct1*)&pObjData->dwData;

            if (SUCCEEDED(StringCbLengthA(&pS->title[0], sizeof(pS->title), NULL))) // security check
            {
                printf("\rObjectID=%d  Title=\"%s\" Radio Height=%.2f Decision Height=%.2f", ObjectID, pS->title, pS->RADIO_HEIGHT, pS->DECISION_HEIGHT);
            }

            break;
        }
        break;
    }


    case SIMCONNECT_RECV_ID_QUIT:
    {
        //printf("\nSIMCONNECT_RECV_ID_QUIT");
        quit = 1;
        break;
    }

    default:
        printf("\nReceived:%d", pData->dwID);
        break;
    }
}

void testDataRequest()
{
    HRESULT hr;

    printf("\nConnecting to Flight Simulator...");

    if (SUCCEEDED(SimConnect_Open(&hSimConnect, "737NG-Systems", NULL, 0, 0, 0)))
    {
        printf("\nConnected to Flight Simulator!");

        // Set up the data definition, but do not yet do anything with it
        hr = SimConnect_AddToDataDefinition(hSimConnect, DEFINITION_1, "Title", NULL, SIMCONNECT_DATATYPE_STRING256);
        hr = SimConnect_AddToDataDefinition(hSimConnect, DEFINITION_1, "Radio Height", "Feet");
        hr = SimConnect_AddToDataDefinition(hSimConnect, DEFINITION_1, "Decision Height", "Feet");

        // Request an event when the simulation starts
        hr = SimConnect_SubscribeToSystemEvent(hSimConnect, EVENT_SIM_START, "SimStart");
        hr = SimConnect_SubscribeToSystemEvent(hSimConnect, EVENT_SIM_STOP, "SimStop");

        while (0 == quit)
        {
            SimConnect_CallDispatch(hSimConnect, MyDispatchProcRD, NULL);
            Sleep(1);
        }
    }

    printf("\nTerminating SimConnect...");

    hr = SimConnect_Close(hSimConnect);

    printf("\nSimConnect Terminated...");
}

int __cdecl _tmain(int argc, _TCHAR* argv[])
{

    testDataRequest();

    return 0;
}
