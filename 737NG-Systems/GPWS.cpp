#include "GPWS.h"
#include "AudioManager.h"
#include "AircraftData.h"

#include <windows.h>
#include <iostream>

#define SEC 1000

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

int decisionHeightReset = 100;
int resetValue = 150;
int gearHeightOffset = 10;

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
}

void GPWS_Update(double radioHeight, double indicatedAltitude, double decisionHeight)
{
    // Callout Trigger when below their threshold
    if ((indicatedAltitude < decisionHeight || radioHeight < decisionHeight) && !minimumsCallout)
    {
        PlayConfiguredCallout(L"Minimums");
        //printf("\nMinimums\n");
        minimumsCallout = true;
        Sleep(1.3 * SEC);
        Sleep(400);
    }

    if ((indicatedAltitude < decisionHeight + decisionHeightReset || radioHeight < decisionHeight + decisionHeightReset) && !approachingMinimumCallout)
    {
        PlayConfiguredCallout(L"ApproachingMinimums");
        //printf("\nApproaching Minimums\n");
        approachingMinimumCallout = true;
        Sleep(1.8 * SEC);
        Sleep(400);
    }

    if (radioHeight < 2500 && !twentyFiveHundred)
    {
        PlayConfiguredCallout(L"TwentyFiveHundred");
        //printf("\nTwentyFiveHundred\n");
        twentyFiveHundred = true;
    }

    if (radioHeight < 1000 && !oneThousand)
    {
        PlayConfiguredCallout(L"OneThousand");
        //printf("\nOneThousand\n");
        oneThousand = true;
    }

    if (radioHeight < 500 && !fiveHundred)
    {
        PlayConfiguredCallout(L"FiveHundred");
        //printf("\nFiveHundred\n");
        fiveHundred = true;
    }

    if (radioHeight < 400 && !fourHundred)
    {
        PlayConfiguredCallout(L"FourHundred");
        //printf("\nFourHundred\n");
        fourHundred = true;
    }

    if (radioHeight < 300 && !threeHundred)
    {
        PlayConfiguredCallout(L"ThreeHundred");
        //printf("\nThreeHundred\n");
        threeHundred = true;
    }

    if (radioHeight < 200 && !twoHundred)
    {
        PlayConfiguredCallout(L"TwoHundred");
        //printf("\nTwoHundred\n");
        twoHundred = true;
    }

    if (radioHeight < 100 && !oneHundred)
    {
        PlayConfiguredCallout(L"OneHundred");
        //printf("\nOneHundred\n");
        oneHundred = true;
    }

    if (radioHeight < 50 + gearHeightOffset && !fifty)
    {
        PlayConfiguredCallout(L"Fifty");
        //printf("\nFifty\n");
        fifty = true;
    }

    if (radioHeight < 40 + gearHeightOffset && !forty)
    {
        PlayConfiguredCallout(L"Forty");
        //printf("\nForty\n");
        forty = true;
    }

    if (radioHeight < 30 + gearHeightOffset && !thirty)
    {
        PlayConfiguredCallout(L"Thirty");
        //printf("\nThirty\n");
        thirty = true;
    }

    if (radioHeight < 20 + gearHeightOffset && !twenty)
    {
        PlayConfiguredCallout(L"Twenty");
        //printf("\nTwenty\n");
        twenty = true;
    }

    if (radioHeight < 10 + gearHeightOffset && !ten)
    {
        PlayConfiguredCallout(L"Ten");
        //printf("\nTen\n");
        ten = true;
    }

    // Reset callout flags when climbing above their thresholds

    if (indicatedAltitude > decisionHeight + resetValue && radioHeight > decisionHeight + resetValue)
    {
        minimumsCallout = false;
    }

    if (indicatedAltitude > decisionHeight + decisionHeightReset + resetValue && radioHeight > decisionHeight + decisionHeightReset + resetValue)
    {
        approachingMinimumCallout = false;
    }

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
}

void GPWS_Shutdown()
{
    // Clean up GPWS state if needed
}
