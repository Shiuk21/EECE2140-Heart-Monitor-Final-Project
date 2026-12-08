#ifndef HEARTRATE_H
#define HEARTRATE_H
#include <vector>
 
class heartrate
{
    private:
        int rate;
        std::vector<int> history; //added vector that stores all heart rates recorded in one session -rachel
    public:
        heartrate();
        bool setRate(int r);
        int getRate() const;
        int getCount() const;
        bool isNormal(int age, int activity) const;
        double getAverage() const;
        int getMin() const;
        int getMax() const;
        void displayHistory() const;
};
 
#endif