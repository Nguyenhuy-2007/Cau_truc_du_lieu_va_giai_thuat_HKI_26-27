/*
 * Chuong trinh do AI sinh ra cho Cau 4.
 * Chuong trinh bien dich va chay duoc, nhung ket qua khong dung trong
 * mot so truong hop. Hay doc ma nguon va tim cac loi logic bang phan vi du.
   !!! LUU Y phan vi du la cac testcases nhap vao file input.txt, KHONG sua file nay!!!
 */
#include <bits/stdc++.h>
using namespace std;

static const double OVER_PERCENT = 0.05;
static const int K = 3;
static const double EPS = 1e-9;

struct State
{
    bool active = false;
    int start = 0, last = 0, count = 0;
    double maxSpeed = 0;
    string info;
};

struct Event
{
    string plate;
    int start, end, count;
    double maxSpeed, maxOver;
    string info;
};

static string selectBase64(const string &s)
{
    if (s.size() <= 1)
        return "";
    return s.substr(1, min<int>(3, s.size() - 1));
}

static string fmt(double x)
{
    ostringstream out;
    out << fixed << setprecision(4) << x;
    string s = out.str();
    while (!s.empty() && s.back() == '0')
        s.pop_back();
    if (!s.empty() && s.back() == '.')
        s.pop_back();
    if (s == "-0")
        s = "0";
    return s;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    double V;
    if (!(cin >> T >> V))
        return 0;

    unordered_map<string, State> states;
    vector<Event> events;
    string previousPlate;

    auto finish = [&](const string &plate, State &st)
    {
        if (st.active && st.count > K)
            events.push_back({plate, st.start, st.last, st.count,
                              st.maxSpeed, st.maxSpeed - V, st.info});
        st = State{};
    };

    const double delta = OVER_PERCENT * V;

    for (int t = 1; t <= T; ++t)
    {
        string plate, image;
        double speed;
        cin >> plate >> speed >> image;

        if (!previousPlate.empty() && previousPlate != plate)
        {
            State &old = states[previousPlate];
            finish(previousPlate, old);
        }
        previousPlate = plate;

        State &st = states[plate];
        bool violation = speed - V > delta + EPS;

        if (!violation)
        {
            // Giu lai trang thai de co the tiep tuc khi xe xuat hien lai.
            continue;
        }

        string selected = selectBase64(image);
        if (!st.active)
        {
            st.active = true;
            st.start = st.last = t;
            st.count = 1;
            st.maxSpeed = speed;
            st.info = selected;
        }
        else
        {
            st.last = t;
            ++st.count;

            // Cap nhat thong tin dai dien theo frame moi nhat.
            st.maxSpeed = speed;
            st.info = selected;

            // Khi dat du K frame thi co the ket thuc mot su kien.
            if (st.count == K)
                finish(plate, st);
        }
    }

    // Sap xep cac su kien da thu duoc theo thoi diem bat dau.
    sort(events.begin(), events.end(),
         [](const Event &a, const Event &b)
         {
             return a.start < b.start;
         });

    for (const auto &e : events)
        cout << e.plate << ' ' << e.start << ' ' << e.end << ' ' << e.count
             << ' ' << fmt(e.maxSpeed) << ' ' << fmt(e.maxOver)
             << ' ' << e.info << '\n';
}

/*

PHAN VI DU CHO CODE TREN

BUG E1
9
100
51A00100 110.123456 ABCDEF
51B00100 130 ABCDEF
51A00100 105 ABCDEF
51B00100 120 ABCDEF
51A00100 110.123456 ABCDEF
51B00100 125 ABCDEF
51B00100 135 ABCDEF
51A00100 90 ABCDEF
51B00100 90 ABCDEF

BUG E2
9
100
51A00101 110.123456 ABCDEF
51B00101 130 ABCDEF
51A00101 105 ABCDEF
51B00101 120 ABCDEF
51A00101 110.123456 ABCDEF
51B00101 125 ABCDEF
51B00101 135 ABCDEF
51A00101 90 ABCDEF
51B00101 90 ABCDEF

BUG E3
9
100
51A00102 110.123456 ABCDEF
51B00102 130 ABCDEF
51A00102 105 ABCDEF
51B00102 120 ABCDEF
51A00102 110.123456 ABCDEF
51B00102 125 ABCDEF
51B00102 135 ABCDEF
51A00102 90 ABCDEF
51B00102 90 ABCDEF

BUG E4
9
100
51A00103 110.123456 ABCDEF
51B00103 130 ABCDEF
51A00103 105 ABCDEF
51B00103 120 ABCDEF
51A00103 110.123456 ABCDEF
51B00103 125 ABCDEF
51B00103 135 ABCDEF
51A00103 90 ABCDEF
51B00103 90 ABCDEF

BUG E5
20
100
51A00501 110 AAAAAA
51A00501 110 AAAAAA
51A00501 110 AAAAAA
51A00501 110 AAAAAA
51A00501 90 AAAAAA
51A00501 110 AAAAAA
51A00501 110 AAAAAA
51A00501 110 AAAAAA
51A00501 110 AAAAAA
51A00502 130 AAAAAA
51A00502 120 AAAAAA
51A00502 110 AAAAAA
51A00502 90 AAAAAA
51A00503 120 AAAAAA
51A00503 120 BBBBBB
51A00503 120 CCCCCC
51A00503 90 AAAAAA
51A00504 110 AAAAAA
51A00504 110 AAAAAA
51A00504 110 AAAAAA

BUG E6
9
100
51A00006 110 AAAAAA
51A00006 110 AAAAAA
51A00006 110 AAAAAA
51A00006 110 AAAAAA
51A00006 90 AAAAAA
51A00006 110 AAAAAA
51A00006 110 AAAAAA
51A00006 110 AAAAAA
51A00006 110 AAAAAA

BUG E7
4
100
51A00007 130 AAAAAA
51A00007 120 AAAAAA
51A00007 110 AAAAAA
51A00007 90 AAAAAA

BUG E8
4
100
51A00008 120 AAAAAA
51A00008 120 BBBBBB
51A00008 120 CCCCCC
51A00008 90 AAAAAA

BUG E9
9
100
51A00105 110.123456 ABCDEF
51B00105 130 ABCDEF
51A00105 105 ABCDEF
51B00105 120 ABCDEF
51A00105 110.123456 ABCDEF
51B00105 125 ABCDEF
51B00105 135 ABCDEF
51A00105 90 ABCDEF
51B00105 90 ABCDEF

BUG E10
3
100
51A00010 110 AAAAAA
51A00010 110 AAAAAA
51A00010 110 AAAAAA
*/
