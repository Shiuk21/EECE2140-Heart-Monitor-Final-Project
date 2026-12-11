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

/**
 * @brief collects user input for age
 * 
 * @return valid age entered by user
 * @note rejects negative values and asks user to try again
 * @author Micheal Morales
 */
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

/**
 * @brief collects user input for activity
 * 
 * @return integer value representing a certain activity (1 = at rest, 2 = walking, 3 = working out)
 * @note defaults activity to at rest if user enters a value that is not an option
 * @author Ella Goldman
 */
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

/**
 * @brief stores user's choice in heart rate reading method. 1 = input your own heart rate, 2 = simulate one heart rate, 3 = simulate 10 readings
 * 
 * @return number option selected by user
 * @note rejects non-integer and values outside of range. asks user to try again
 * @author Micheal Morales
 */
int readingMenu()
{
    int choice = 0;
    while (choice < 1 || choice > 3)
    {
        cout << "How would you like to read your heart rate?" << endl;
        cout << "------------------------------------------\n1 - Input your own heart rate\n2 - Read one heart rate\n3 - Read your heart rate for 10 seconds\n------------------------------------------\n"; 
        cin >> choice;
        cout << endl;

        if (!cin) //if input is not an integer, clear it
        {
            string badInput;
            cin.clear();
            cin >> badInput;
            choice = 0;
        }

        if (choice < 1 || choice > 3) //if outside of accepted range, ask again
            cout << "Please enter a valid menu option." << endl;
    }
    return choice;
}

/**
 * @brief converts activity number value to a string describing the activity
 * 
 * @param a current activity of user
 * @return string describing the activity. at rest, walking, working out for age = 1, 2, 3 respectively
 * @author Ella Goldman
 */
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

/**
 * @brief creates string that shows set user age and activity
 * 
 * @param age of user
 * @param activity of user
 * @return sentence displaying user age and activity chosen
 * @author Rachel Hsu
 */
string summaryIs(int age, int activity)
{
    return "Your age is set to " + to_string(age) + " and you are currently " + activityIs(activity) + ".";
}

/**
 * @brief gives user 4 menu options. 1 = set age, 2 = set activity, 3 = read heart rate, 4 = view session summary
 * 
 * @note must select 1 and 2 and set age and activity before selecting 3. error message displayed if not. 
 * @note checks if menu selection input is non-integer or out of range. makes user try again.
 * @return exit status code. 0 = successful
 * @author Micheal Morales, Rachel Hsu, Ella Goldman
 */
int main()
{
    srand(time(0)); //for random bpm generator, generating seed

    //Variables
    int option;
    int age;
    int activity = 1;
    bool ageCheck = false; // variable that checks if user has input their age 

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
                cout << "You've set your age to " << p.getAge() << endl; //prints message displaying set age
                ageCheck = true;
                break;
            case 2:
                activity = activitySet();

                a.setActivity(activity);
                //prints message displaying set activity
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

                    while (!check.setRate(r.takeReading())) //while rate is an impossible value, print error
                    {
                        cout <<"Invalid reading (out of valid heart rate range). Please try again." << endl;
                    }

                    cout << "Your heart rate is " << check.getRate() << " beats per minute." << endl;

                    if (check.isNormal(p.getAge(), activity)) //check if heart rate is normal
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
                        check.setRate(readings[i]); //for each reading generated, set it to rate value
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