#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include <iomanip>
#include <sstream>
#include <cmath>
using namespace std;

struct Event
{
    string plate;
    int start, end, count;
    double maxSpeed, maxOver;
    string info;
};

bool cmp(Event a, Event b)
{
    return a.start < b.start;
}

string formatNum(double x)
{
    if (abs(x) < 1e-9)
        x = 0;
    stringstream ss;
    ss << fixed << setprecision(6) << x;
    string s = ss.str();
    while (s.back() == '0')
        s.pop_back();
    if (s.back() == '.')
        s.pop_back();
    return s;
}

int main()
{
    int T;
    double V;
    cin >> T >> V;

    map<string, Event> active;
    vector<Event> events;

    for (int t = 1; t <= T; t++)
    {
        string plate, base64;
        double speed;
        cin >> plate >> speed >> base64;

        if (speed - V + 1e-9 >= 0.05 * V)
        {
            if (active.count(plate) == 0)
            {
                Event e;
                e.plate = plate;
                e.start = t;
                e.end = t;
                e.count = 1;
                e.maxSpeed = speed;
                e.maxOver = speed - V;
                e.info = base64.substr(0, 3);
                active[plate] = e;
            }
            else
            {
                active[plate].end = t;
                active[plate].count++;
                if (speed > active[plate].maxSpeed)
                {
                    active[plate].maxSpeed = speed;
                    active[plate].maxOver = speed - V;
                    active[plate].info = base64.substr(0, 3);
                }
            }
        }
        else
        {
            if (active.count(plate) > 0)
            {
                if (active[plate].count >= 3)
                {
                    events.push_back(active[plate]);
                }
                active.erase(plate);
            }
        }
    }

    for (auto p : active)
    {
        if (p.second.count >= 3)
        {
            events.push_back(p.second);
        }
    }

    sort(events.begin(), events.end(), cmp);

    for (int i = 0; i < events.size(); i++)
    {
        cout << events[i].plate << " "
             << events[i].start << " "
             << events[i].end << " "
             << events[i].count << " "
             << formatNum(events[i].maxSpeed) << " "
             << formatNum(events[i].maxOver) << " "
             << events[i].info << "\n";
    }

    return 0;
}