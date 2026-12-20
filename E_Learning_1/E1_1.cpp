#include <iostream>
#include <string>
using namespace std;

int main()
{
    int T;
    double V;
    cin >> T >> V;

    string result = "";

    for (int i = 0; i < T; i++)
    {
        string plate, base64;
        double speed;

        cin >> plate >> speed >> base64;

        if (speed >= V + 5.5)
        {
            if (base64.length() >= 3)
            {
                result += base64[2];
            }
        }
    }

    cout << result << endl;

    return 0;
}