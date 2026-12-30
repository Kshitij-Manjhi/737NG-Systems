#include "GPWS.h"
#include "AudioManager.h"

#include <windows.h>
#include <iostream>

#include <climits>

// latter at some point in distant future

/*
enum class AlertLevel
{
    Warning,
    Caution,
    Information
};

struct Callout
{
    const char* name;
    int priority;
    AlertLevel alertLevel;
};*/


// true = triggered
// false = not triggere
// keeping it true initially because i don't want to trigger it on ground XD
bool minimumsCallout = true;
bool approachingMinimumCallout = true;
bool twentyFiveHundred = true;
bool oneThousand = true;
bool fiveHundred = true;
bool fourHundred = true;
bool threeHundred = true;
bool twoHundred = true;
bool oneHundred = true;
bool fifty = true;
bool forty = true;
bool thirty = true;
bool twenty = true;
bool ten = true;

int dHCalloutAltitude = 80; // 80ft above the minimums
int resetValue = 300;       // reset callout above 300 ft
int gearHeightOffset = 10;  // plane sits at about 9.6ft

int currentPriority = INT_MAX;

// setting all valutes to true
void GPWS_Init()
{
    // Reset GPWS state here
    minimumsCallout = true;
    approachingMinimumCallout = true;
    twentyFiveHundred = true;
    oneThousand = true;
    fiveHundred = true;
    fourHundred = true;
    threeHundred = true;
    twoHundred = true;
    oneHundred = true;
    fifty = true;
    forty = true;
    thirty = true;
    twenty = true;
    ten = true;

    currentPriority = INT_MAX;
}

// Cleaning up the code
// calling and reseting


// priority based preemption callout
void  UpdateCallout(double radioHeight, double triggerHeight, double resetHeight, bool &calloutTriggerd, const char* calloutName, int priority){
    
    // Triggers the callout when below the altitude and not triggered and priority is equal or lesser number
    if (radioHeight < triggerHeight && !calloutTriggerd && currentPriority >= priority)
    {
        currentPriority = priority;
        //std::cout << "\ncurrentPriority: " << currentPriority << "\n";
        AudioManager_PlaySound(calloutName, true);
        calloutTriggerd = true;
    }

    // if callout has finished playing set the priority to max number
    if (IsSoundPlaying() == false)
    {
        currentPriority = INT_MAX;
        //std::cout << "currentPriority: " << currentPriority << "\n";
    }

    // reset the callout trigger above altitude
    if (radioHeight > triggerHeight + resetHeight)
    {
        calloutTriggerd = false;
    }
}

// configuring the callouts
void GPWS_Update(double radioHeight, double indicatedAltitude, double decisionHeight)
{
    // Callout Trigger when below their threshold
    /*
    if ((indicatedAltitude < decisionHeight || radioHeight < decisionHeight) && !minimumsCallout)
    {
        PlayCallout("Minimums");
        //printf("\nMinimums\n");
        minimumsCallout = true;
        //Sleep(1.3 * SEC);
        //Sleep(400);
    }
    if ((indicatedAltitude < decisionHeight + decisionHeightReset || radioHeight < decisionHeight + decisionHeightReset) && !approachingMinimumCallout)
    {
        PlayCallout("ApproachingMinimums");
        //printf("\nApproaching Minimums\n");
        approachingMinimumCallout = true;
        //Sleep(1.8 * SEC);
        //Sleep(400);
    }*/

    UpdateCallout(radioHeight, decisionHeight + dHCalloutAltitude, resetValue, approachingMinimumCallout, "ApproachingMinimums", 20);
    UpdateCallout(radioHeight, decisionHeight                    , resetValue, minimumsCallout          , "Minimums"           , 9);

    UpdateCallout(radioHeight, 2500, resetValue, twentyFiveHundred, "TwentyFiveHundred", 13);
    UpdateCallout(radioHeight, 1000, resetValue, oneThousand      , "OneThousand"      , 13);
    UpdateCallout(radioHeight,  500, resetValue, fiveHundred      , "FiveHundred"      , 13);
    UpdateCallout(radioHeight,  400, resetValue, fourHundred      , "FourHundred"      , 13);
    UpdateCallout(radioHeight,  300, resetValue, threeHundred     , "ThreeHundred"     , 13);
    UpdateCallout(radioHeight,  200, resetValue, twoHundred       , "TwoHundred"       , 13);
    UpdateCallout(radioHeight,  100, resetValue, oneHundred       , "OneHundred"       , 13);

    // Gear Height Offset cause the plane sits around 9.6ft soo...
    // when 10 callout triggers plane already slammed on ground XD
    UpdateCallout(radioHeight,   50 + gearHeightOffset, resetValue, fifty , "Fifty" , 13);
    UpdateCallout(radioHeight,   40 + gearHeightOffset, resetValue, forty , "Forty" , 13);
    UpdateCallout(radioHeight,   30 + gearHeightOffset, resetValue, thirty, "Thirty", 13);
    UpdateCallout(radioHeight,   20 + gearHeightOffset, resetValue, twenty, "Twenty", 13);
    UpdateCallout(radioHeight,   10 + gearHeightOffset, resetValue, ten   , "Ten"   , 13);
    /*
    if (radioHeight < 2500 && !twentyFiveHundred)
    {
        PlayCallout(L"TwentyFiveHundred");
        //printf("\nTwentyFiveHundred\n");
        twentyFiveHundred = true;
    }

    if (radioHeight < 1000 && !oneThousand)
    {
        PlayCallout(L"OneThousand");
        //printf("\nOneThousand\n");
        oneThousand = true;
    }
    
    if (radioHeight < 500 && !fiveHundred)
    {
        PlayCallout(L"FiveHundred");
        //printf("\nFiveHundred\n");
        fiveHundred = true;
    }

    if (radioHeight < 400 && !fourHundred)
    {
        PlayCallout(L"FourHundred");
        //printf("\nFourHundred\n");
        fourHundred = true;
    }

    if (radioHeight < 300 && !threeHundred)
    {
        PlayCallout(L"ThreeHundred");
        //printf("\nThreeHundred\n");
        threeHundred = true;
    }

    if (radioHeight < 200 && !twoHundred)
    {
        PlayCallout(L"TwoHundred");
        //printf("\nTwoHundred\n");
        twoHundred = true;
    }

    if (radioHeight < 100 && !oneHundred)
    {
        PlayCallout(L"OneHundred");
        //printf("\nOneHundred\n");
        oneHundred = true;
    }

    if (radioHeight < 50 + gearHeightOffset && !fifty)
    {
        PlayCallout(L"Fifty");
        //printf("\nFifty\n");
        fifty = true;
    }

    if (radioHeight < 40 + gearHeightOffset && !forty)
    {
        PlayCallout(L"Forty");
        //printf("\nForty\n");
        forty = true;
    }

    if (radioHeight < 30 + gearHeightOffset && !thirty)
    {
        PlayCallout(L"Thirty");
        //printf("\nThirty\n");
        thirty = true;
    }

    if (radioHeight < 20 + gearHeightOffset && !twenty)
    {
        PlayCallout(L"Twenty");
        //printf("\nTwenty\n");
        twenty = true;
    }

    if (radioHeight < 10 + gearHeightOffset && !ten)
    {
        PlayCallout(L"Ten");
        //printf("\nTen\n");
        ten = true;
    }
    */
    // Reset callout flags when climbing above their thresholds
    /*
    if (indicatedAltitude > decisionHeight + resetValue && radioHeight > decisionHeight + resetValue)
    {
        minimumsCallout = false;
    }

    if (indicatedAltitude > decisionHeight + decisionHeightReset + resetValue && radioHeight > decisionHeight + decisionHeightReset + resetValue)
    {
        approachingMinimumCallout = false;
    }*/
    /*
    if (radioHeight > 2500 + resetValue)
    {
        twentyFiveHundred = false;
    }

    if (radioHeight > 1000 + resetValue)
    {
        oneThousand = false;
    }

    if (radioHeight > 500 + resetValue)
    {
        fiveHundred = false;
    }

    if (radioHeight > 400 + resetValue)
    {
        fourHundred = false;
    }

    if (radioHeight > 300 + resetValue)
    {
        threeHundred = false;
    }

    if (radioHeight > 200 + resetValue)
    {
        twoHundred = false;
    }

    if (radioHeight > 100 + resetValue)
    {
        oneHundred = false;
    }

    if (radioHeight > 50 + resetValue)
    {
        fifty = false;
    }

    if (radioHeight > 40 + resetValue)
    {
        forty = false;
    }

    if (radioHeight > 30 + resetValue)
    {
        thirty = false;
    }

    if (radioHeight > 20 + resetValue)
    {
        twenty = false;
    }

    if (radioHeight > 10 + resetValue)
    {
        ten = false;
    }
    */
}

// what should i use this thing for???
void GPWS_Shutdown()
{
    // Clean up GPWS state if needed
}
