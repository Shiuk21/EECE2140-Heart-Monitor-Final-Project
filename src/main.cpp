#include <iostream>
#include <string>
#include <ctime>
#include <vector>
#include "person.h"
#include "activity.h"
#include "reading.h"
#include "heartrate.h"
#include "livereading.h"
using namespace std;

const int MAX_READINGS = 50; //max number of heart rate readings allowed per session

//Michael's Function
int ageSet()
{
    int a;
    do
    {
        cout << "How old are you?  ";
        cin >> a;
        
        if (a < 0)
            cout << "Uh...I don't know if you can be not born. Enter your real age." << endl;
        
    }
    while (a < 0);
    return a;
}

//Ella's Function
int activitySet()
{
    int a;
    cout << "What activity are you doing?\n------------------------------\n1 - at rest\n2 - walking\n3 - working out\n------------------------------\n";
    cin >> a;
    //Makes a default case if user chooses something else other than those numbers.
    if (!cin || (a < 1 || a > 3))
    {
        cout << "Please choose a valid option. Defaulting to at rest." << endl;
        a = 1;
    }
    return a;
}

int readingMenu()
{
    int choice = 0;
    while (choice < 1 || choice > 3)
    {
        cout << "How would you like to read your heart rate?" << endl;
        cout << "------------------------------------------\n1 - Input your own heart rate\n2 - Read one heart rate\n3 - Read your heart rate for 10 seconds\n------------------------------------------\n"; 
        cin >> choice;
        cout << endl;

        if (!cin)
        {
            string badInput;
            cin.clear();
            cin >> badInput;
            choice = 0;
        }

        if (choice < 1 || choice > 3)
            cout << "Please enter a valid menu option." << endl;
    }
    return choice;
}


//Ella's Function
string activityIs(int a)
{
    if (a==1)
        return "at rest";
    if (a==2)
        return "walking";
    if (a==3)
        return "working out";
    return "unknown";
}

//Rachel's Function
string summaryIs(int age, int activity)
{
    return "Your age is set to " + to_string(age) + " and you are currently " + activityIs(activity) + ".";
}

//Everyone worked on main
int main()
{
    srand(time(0)); //for random bpm generator, generating seed

    //Variables
    int option;
    int age;
    int activity = 1;
    bool ageCheck = false; // New variable that checks if user has input their age -Michael

    //Objects
    Person p;
    Activity a;
    Reading r;
    HeartRate check;

    cout << "Welcome to the Heart Rate Monitor Program! Press enter to start.";
    cin.get();

    do 
    {
        cout << endl;
        cout << "What would you like to do?" << endl << "------------------------------\n1 - to set your age\n2 - to choose an activity\n3 - to read your heart rate\n4 - to display session summary\n0 - to exit the program\n------------------------------\n";
        cin >> option;
        cout << endl;

        if (!cin) // Reads for bad cin input. If a letter is typed then cin will read the value into badInput so that it's clear again and the loop can safely iterate again.
        {
            string badInput;
            cin.clear();
            cin >> badInput;
            option = -1;
        }

        switch (option)
        {
            case 1:
                age = ageSet();

                p.setAge(age);
                cout << "You've set your age to " << p.getAge() << endl;
                ageCheck = true;
                break;
            case 2:
                activity = activitySet();

                a.setActivity(activity);
                cout << "The activity that you are doing is set to " << activityIs(a.getActivity()) << endl;
                break;
            case 3:
            {
                if (!ageCheck) // Checks if user has input their age before checking their heart rate.
                {
                    cout << "Please input your age before checking your heart rate." << endl;
                    break;
                }

                //prints user age and activity before showing reading
                cout << summaryIs(p.getAge(), a.getActivity()) << endl;

                int choice = readingMenu();
                int remaining = MAX_READINGS - check.getCount(); // how many more readings fit in the session

                if (choice == 1 || choice == 2)
                {
                    r.setReading(choice == 2);

                    while (!check.setRate(r.takeReading()))
                    {
                        cout <<"Invalid reading (out of valid heart rate range). Please try again." << endl;
                    }

                    cout << "Your heart rate is " << check.getRate() << " beats per minute." << endl;

                    if (check.isNormal(p.getAge(), activity))
                        cout << "Your heart rate seems normal." << endl;
                    else
                        cout << "Your heart rate doesn't seem normal. It might be worth going to a doctor to get checked." << endl;

                }
                else
                {
                    // only take as many readings as there is room for
                    int liveCount;
                    if (remaining < 10) 
                        liveCount = remaining; 
                    else 
                        liveCount = 10;

                    if (liveCount < 10)
                        cout << "Only " << remaining << " reading(s) left in this session, so this will be shorter than 10 seconds." << endl;

                    LiveReading reading(p.getAge(), a.getActivity());
                    vector<int> readings = reading.TenReadings(liveCount);

                    for (size_t i = 0; i < readings.size(); i++)
                        check.setRate(readings[i]);
                }

                // end program when the reading limit is reached
                if (check.getCount() >= MAX_READINGS) 
                {
                    cout << endl << "You've reached the maximum of " << MAX_READINGS << " readings for this session." << endl;
                    check.displayHistory();
                    option = 0; 
                }
                break;
            }
            case 4:
                check.displayHistory();
                break;
            case 0:
                break;
            default:
                cout << "Invalid. Please choose a valid menu option." << endl;
                break;
        }
    }
    while (option != 0);

    cout << "Exiting the program. Goodbye!" << endl;
    return 0;
}