//Rachel's Class
#include "reading.h"
#include <iostream>
#include <cstdlib>
#include <string>
using namespace std;

Reading::Reading()
{
    live_reading = 0; //constructor sets default value to 0
}

void Reading::setReading(bool a)
{
    live_reading = a;
}

bool Reading::getReading() const
{
    return live_reading;
}

int Reading::takeReading() const
{
    int r;
    if (live_reading)
        r = 60 + rand() % 41; //simulate sensor if choose live reading
    else
    {
        cout << "What is your heartrate? "; //ask for input if wants to enter heartrate
        cin >> r;

        if (!cin) //makes sure user enters an integer 
        {
            string badInput;
            cin.clear();
            cin >> badInput;
            return -1;

        }
    }
    return r;
}