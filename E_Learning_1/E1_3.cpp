#include <iostream>
#include <string>
using namespace std;

int main()
{
    int T;
    double V;
    cin >> T >> V;

    char info[11];
    bool viPham[11];
    int n = 0;

    for (int i = 0; i < T; i++)
    {
        string plate, base64;
        double speed;
        cin >> plate >> speed >> base64;

        if (n < 11)
        {
            info[n] = base64[2];
            viPham[n] = (speed >= V + 5.5);
            n++;
        }
        else
        {
            for (int j = 0; j < 10; j++)
            {
                info[j] = info[j + 1];
                viPham[j] = viPham[j + 1];
            }
            info[10] = base64[2];
            viPham[10] = (speed >= V + 5.5);
        }

        if (n == 11 && viPham[5])
        {
            string result = "";
            for (int j = 0; j < 11; j++)
            {
                result += info[j];
            }
            cout << result << endl;
        }
    }

    return 0;
}