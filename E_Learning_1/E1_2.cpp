#include <iostream>
#include <string>
using namespace std;

int main()
{
    int T;
    double V;

    cin >> T >> V;

    int count = 0;
    double maxSpeed = -1;
    string maxPlate = "";
    string result = "";

    for (int i = 0; i < T; i++)
    {
        string plate, base64;
        double speed;

        cin >> plate >> speed >> base64;

        if (speed >= V + 5.5)
        {
            count++;

            if (speed > maxSpeed)
            {
                maxSpeed = speed;
                maxPlate = plate;
            }

            if (base64.length() >= 3)
            {
                result += base64[2];
            }
        }
    }

    cout << count << endl;

    if (count == 0)
    {
        cout << "Khong co xe vi pham" << endl;
    }
    else
    {
        cout << maxSpeed << endl;
        cout << maxPlate << endl;
    }

    cout << result << endl;

    return 0;
}