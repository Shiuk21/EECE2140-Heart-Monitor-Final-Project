#ifndef ACTIVITY_H
#define ACTIVITY_H

//Ella's Class
class Activity
{
    private:
        int activity;
        // 1 = at rest
        // 2 = walking
        // 3 = working out
    public:
        Activity();
        void setActivity(int a);
        int getActivity () const;
};

#endif