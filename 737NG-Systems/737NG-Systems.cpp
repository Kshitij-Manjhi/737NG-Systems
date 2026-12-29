//------------------------------------------------------------------------------
//
//  737NG-Systems
//  
//	Description:
//				Currently requests Radio Height, indicated Altitide and  
//				Decision Height of aircraft
//------------------------------------------------------------------------------

#include <windows.h>
#include <stdio.h>
#include <strsafe.h>
#include <iostream>
#include <string>
#include <conio.h>

#include "GPWS.h"
#include "AudioManager.h"

#include "SimConnect.h"

#include <mmsystem.h>
#pragma comment(lib, "winmm.lib")

#define SEC 1000
int cnt = 0;

int quit = 0;
HANDLE  hSimConnect = NULL;

// data needed from the sim
struct Struct1
{
    char title[256];
    double RADIO_HEIGHT;
    double INDICATED_ALTITUDE;
    double DECISION_HEIGHT;
};

// event needed from the sim
static enum EVENT_ID {
    EVENT_SIM_START,
    EVENT_SIM_STOP,
    EVENT_SIM_PAUSE,
};

// data id
static enum DATA_DEFINE_ID {
    DEFINITION_1,
};

// request id
static enum DATA_REQUEST_ID {
    REQUEST_1,
};


// Call back function
// currently contains:
// SIMCONNECT_RECV_ID_OPEN
// SIMCONNECT_RECV_ID_OPEN with connected message 
//      EVENT_SIM_STOP shows press key message and pauses the request, 
//      EVENT_SIM_START resumes the request, EVENT_SIM_PAUSE pauses/resuems the request
// SIMCONNECT_RECV_ID_SIMOBJECT_DATA to process the data and call GPWS_Update()
// SIMCONNECT_RECV_ID_QUIT to close the connection
void CALLBACK MyDispatchProcRD(SIMCONNECT_RECV* pData, DWORD cbData, void* pContext)
{
    HRESULT hr;

    switch (pData->dwID)
    {
    case SIMCONNECT_RECV_ID_OPEN:
        //SIMCONNECT_RECV_OPEN* openData = (SIMCONNECT_RECV_OPEN*)pData;
        printf("\nConnected to Flight Simulator!\n");
        break;

    case SIMCONNECT_RECV_ID_EVENT:
    {
        SIMCONNECT_RECV_EVENT* evt = (SIMCONNECT_RECV_EVENT*)pData;
        
        switch (evt->uEventID)
        {
        case EVENT_SIM_STOP:
            //printf("\rEVENT_SIM_STOP");
            hr = SimConnect_RequestDataOnSimObject(hSimConnect, REQUEST_1, DEFINITION_1, SIMCONNECT_OBJECT_ID_USER, SIMCONNECT_PERIOD_NEVER);
            GPWS_Init();
            printf("\rPress Key to Stop!                                                                                                    ");
            break;

        case EVENT_SIM_START:
            //printf("\rEVENT_SIM_START");
            // Now the sim is running, request information on the user aircraft
            hr = SimConnect_RequestDataOnSimObject(hSimConnect, REQUEST_1, DEFINITION_1, SIMCONNECT_OBJECT_ID_USER, SIMCONNECT_PERIOD_SIM_FRAME);

            break;
                
        case EVENT_SIM_PAUSE:
            if (evt->dwData == 1)
            {
                hr = SimConnect_RequestDataOnSimObject(hSimConnect, REQUEST_1, DEFINITION_1, SIMCONNECT_OBJECT_ID_USER, SIMCONNECT_PERIOD_NEVER);
            }
            else
            {
                hr = SimConnect_RequestDataOnSimObject(hSimConnect, REQUEST_1, DEFINITION_1, SIMCONNECT_OBJECT_ID_USER, SIMCONNECT_PERIOD_SIM_FRAME);
            }
            
            break;
        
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
                printf("\rObjectID=%d  Title=\"%s\" RH=%.2f ft IA=%.2f ft DH=%.2f ft   ", ObjectID, pS->title, pS->RADIO_HEIGHT, pS->INDICATED_ALTITUDE, pS->DECISION_HEIGHT);
                
                GPWS_Update(pS->RADIO_HEIGHT, pS->INDICATED_ALTITUDE,pS->DECISION_HEIGHT);
            }

            break;
        }
        break;
    }


    case SIMCONNECT_RECV_ID_QUIT:
    {
        printf("\nSimulator closed...");
        quit = 1;
        break;
    }

    default:
        //printf("\nReceived:%d\n", pData->dwID);
        break;
    }
}

// tries to connect to Sim and requests the data
void testDataRequest()
{
    HRESULT hr;
    quit = 0;

    printf("\nConnecting to Flight Simulator...\n");
        
    while (0 == quit)
    {
        if (_kbhit())
        {
            char key = _getch();
            printf("\nUser Interrupted...\n");
            cnt = 0;
            quit = 1;
            break;
        }

        if (SUCCEEDED(SimConnect_Open(&hSimConnect, "737NG-Systems", NULL, 0, 0, 0)))
        {
            cnt = 0;
            // Set up the data definition, but do not yet do anything with it
            hr = SimConnect_AddToDataDefinition(hSimConnect, DEFINITION_1, "Title", NULL, SIMCONNECT_DATATYPE_STRING256);
            hr = SimConnect_AddToDataDefinition(hSimConnect, DEFINITION_1, "Radio Height", "Feet");
            hr = SimConnect_AddToDataDefinition(hSimConnect, DEFINITION_1, "Indicated Altitude", "Feet");
            hr = SimConnect_AddToDataDefinition(hSimConnect, DEFINITION_1, "Decision Height", "Feet");

            // Request an event when the simulation starts
            hr = SimConnect_SubscribeToSystemEvent(hSimConnect, EVENT_SIM_START, "SimStart");
            hr = SimConnect_SubscribeToSystemEvent(hSimConnect, EVENT_SIM_STOP, "SimStop");
            hr = SimConnect_SubscribeToSystemEvent(hSimConnect, EVENT_SIM_PAUSE, "Pause");

            //hr = SimConnect_RequestDataOnSimObject(hSimConnect, REQUEST_1, DEFINITION_1, SIMCONNECT_OBJECT_ID_USER, SIMCONNECT_PERIOD_SIM_FRAME);

            while (quit == 0)
            {
                if (_kbhit())
                {
                    char key = _getch();
                    printf("\nUser Interrupted...\n");
                    break;
                }

                SimConnect_CallDispatch(hSimConnect, MyDispatchProcRD, NULL);
                Sleep(1);
            }

            cnt = 0;
            quit = 1;
        }
        else
        {
            cnt++;
            printf("\rWaiting to Connect to FSX.....(x%d) ", cnt);
            Sleep(SEC);
        }
    }

    if (hSimConnect != NULL) 
    {
        printf("\nClosing Connection...\n");
        hr = SimConnect_Close(hSimConnect);
        hSimConnect = NULL;
        
        if (FAILED(hr))
        {
            printf("Warning: Failed to close SimConnect cleanly.\n");
        }
        else 
        {
            printf("Connection Terminated...\n");
        }
    }
}


void testOneSound(const char* filename, const char* display, int delay)
{
    AudioManager_PlaySound(filename);
    std::cout << "\r\033[2K" << display;
    Sleep(delay);
    
}

// this is for testing all the sound
// have to add key press termination
// add audio test pass or fail ;)
void testSound()
{
    printf("\n**Audio Test**\n");

    testOneSound("ApproachingMinimums", "Approaching Minimums", 1800);
    testOneSound("Minimums",            "Minimums",             1300);
    testOneSound("TwentyFiveHundred",   "Twenty Five Hundred",  1400);
    testOneSound("OneThousand",         "One Thousand",         SEC);
    testOneSound("FiveHundred",         "Five Hundred",         SEC);
    testOneSound("FourHundred",         "Four Hundred",         SEC);
    testOneSound("ThreeHundred",        "Three Hundred",        SEC);
    testOneSound("TwoHundred",          "Two Hundred",          SEC);
    testOneSound("OneHundred",          "One Hundred",          SEC);
    testOneSound("Fifty",               "Fifty",                SEC);
    testOneSound("Forty",               "Forty",                SEC);
    testOneSound("Thirty",              "Thirty",               SEC);
    testOneSound("Twenty",              "Twenty",               SEC);
    testOneSound("Ten",                 "Ten",                  SEC);

}

// main code to display the options and all
int main ()
{
    std::string options;
    printf("=================================\n");
    printf("          737NG-Systems          \n");
    printf("=================================\n");
    printf("\n");
    printf("1. Start 737-Systems\n");
    printf("2. 737-Systems **Test**\n");
    printf("0. Exit\n");
    printf("---------------------------------\n");

    int audioManager = AudioManager_Init();

    if (audioManager != 0) {
        std::cout << "AudioManager Initialisation Failed with code: " << audioManager;
        return audioManager;
    }

    std::cout << "AudioManager Initialised";

    while (TRUE)
    {
        printf("\nEnter option: ");
        std::getline(std::cin,options);
        
        if (options == "1")
        {
            testDataRequest();
        }

        else if (options == "2")
        {
            testSound();
        }

        else if (options == "3")
        {
            printf("**miniaudio Test**\n");
            AudioManager_PlaySound("ApproachingMinimums");
            std::cout << std::boolalpha << IsSoundPlaying();
            Sleep(400);
            AudioManager_StopSound("ApproachingMinimums");
            std::cout << IsSoundPlaying();
            Sleep(1000);
            std::cout << "\n";
            AudioManager_PlaySound("Minimums");
            std::cout << IsSoundPlaying();
            Sleep(600);
            AudioManager_StopSound("Minimums");
            std::cout << IsSoundPlaying();
            Sleep(1000);
            std::cout << "\n" << "\n";
            AudioManager_PlaySound("ApproachingMinimums");
            std::cout << std::boolalpha << IsSoundPlaying();
            Sleep(500);
            AudioManager_PlaySound("ApproachingMinimums", true);
            std::cout << std::boolalpha << IsSoundPlaying();
        }

        else if (options == "4")
        {
            printf("**GetFilePath Test**\n");
            std::cout << GetFilePath("Sounds") << "\n";
        }

        else if (options == "0")
        {
            printf("Exiting...\n");
            break;
        }

        else
        {
            printf("Invalid Input\n");
        }
    };

    if (audioManager == 0) {
        std::cout << "AudioManager_Shutdown...";
    }

    return 0;
}
