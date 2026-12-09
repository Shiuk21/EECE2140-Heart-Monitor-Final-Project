#include "heartrate.h"
#include <iostream>
#include <string>
 
HeartRate::HeartRate() //added constructor so that rate isnt garbage value by default -rachel
{
    rate = 0;
}
 
//r is generated in reading class and setrate just checks if user input is within range before 
//setting the value to rate -rachel
bool HeartRate::setRate(int r)
{
    if (r < 30 || r > 240)
        return false;
    else
    {
        rate = r;
        history.push_back(r); //puts valid recorded rates in vector -rachel
        return true;
    }
}
 
int HeartRate::getRate() const
{
    return rate;
}
 
int HeartRate::getCount() const 
{ 
    return history.size(); 
}

bool HeartRate::isNormal(int age, int activity) const
{
    //Compares to age and current activity
    int low, high;
 
    if (age < 3)
    {
        if (activity == 1)
        { 
            low = 98;  
            high = 104; 
        }
        else                    
        { 
            low = 98;  
            high = 140; 
        }
    }
    else if (age < 12)
    {
        if (activity == 1)      
        { 
            low = 80;  
            high = 118; 
        }
        else if (activity == 2) 
        { 
            low = 80;  
            high = 125; 
        }
        else                    
        { 
            low = 90;  
            high = 160; 
        }
    }
    else if (age < 55)
    {
        if (activity == 1)      
        { 
            low = 60;  
            high = 100; 
        }
        else if (activity == 2) 
        { 
            low = 70;  
            high = 140; 
        }
        else                    
        { 
            low = 85;  
            high = 190; 
        }
    }
    else
    {
        if (activity == 1)      
        { 
            low = 60;  
            high = 100; 
        }
        else if (activity == 2) 
        { 
            low = 70;  
            high = 112; 
        }
        else                    
        { 
            low = 75;  
            high = 128; 
        }
    }
 
    return rate >= low && rate <= high;
}
 
double HeartRate::getAverage() const //finds average of readings recorded in session
{
    if (history.size() == 0)
    {
        return 0; //so that it doesnt divide by 0
    }
 
    int total = 0;
    for (size_t i = 0; i < history.size(); i++)
    {
        total += history[i];
    }
    return static_cast<double>(total) / history.size();
}
 
int HeartRate::getMin() const
{
    int min = history[0];
    for (size_t i = 1; i < history.size(); i++)
    {
        if (history[i] < min)
            min = history[i];
    }
    return min;
}
 
int HeartRate::getMax() const
{
    int max = history[0];
    for (size_t i = 1; i < history.size(); i++)
    {
        if (history[i] > max)
            max = history[i];
    }
    return max;
}
 
void HeartRate::displayHistory() const
{
    if (history.empty())
    {
        std::cout << "No readings recorded yet." << std::endl;
        return; //stops rest of function from running,, which returns an error
    }
 
    int readings_count = history.size();
    std::cout << "You logged " << readings_count << " readings in this session: ";
    for (int i = 0; i < readings_count; i++)
    {
        std::cout << history[i];
        if (i < readings_count - 1)
            std::cout << ", ";
    }
    std::cout << std::endl;
 
    std::cout << "Maximum heart rate: " << std::to_string(getMax()) << std::endl;
    std::cout << "Minimum heart rate: " << std::to_string(getMin()) << std::endl;
}