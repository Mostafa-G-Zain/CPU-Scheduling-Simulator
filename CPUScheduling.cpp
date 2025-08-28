#include <bits/stdc++.h>
using namespace std;

void IO()
{
    freopen("Input.txt", "r", stdin);
    freopen("Output.txt", "w", stdout);
}

void WaitingTime(int n, int tmp_bt[], int wt[], int at[])
{
    int service_time[n];
    service_time[0] = at[0];
    wt[0] = 0;

    for (int i = 1; i < n; i++)
    {
        service_time[i] = service_time[i - 1] + tmp_bt[i - 1];  // previous service time indicates when CPU is available.
        wt[i] = service_time[i] - at[i];

        if (wt[i] < 0)  // in case of CPU became idl before a new process would come.
            wt[i] = 0;
    }
}

void TurnAroundTime(int n, int bt[], int wt[], int tat[])
{
    for (int i = 0; i < n; i++)
        tat[i] = bt[i] + wt[i];
}

void print(int n, int bt[], int wt[], int tat[])
{
    cout << "ProcessID" << "\t\t";
    cout << "Waiting Time" << "\t\t" << " Turn-Around Time \n";
    int total_wt = 0, total_tat = 0;
    for (int i = 0; i < n; i++)
    {
        total_wt = total_wt + wt[i];
        total_tat = total_tat + tat[i];
        cout << i + 1 << "\t\t\t\t\t";
        cout << wt[i] << "\t\t\t\t\t\t\t " << tat[i] << '\n';
    }
    cout << "Average waiting time = "
        << (float)total_wt / (float)n;
    cout << "\nAverage turn around time = "
        << (float)total_tat / (float)n;
}

void FCFS(int n, int bt[], int at[])
{
    int wt[n], tat[n], tmp_bt[n], tmp_at[n];
    vector<pair<int, int>> vp;
    for (int i = 0; i < n; i++)
        vp.push_back({ at[i], bt[i] });
    sort(vp.begin(), vp.end());
    for (int i = 0; i < n; i++)  tmp_bt[i] = vp[i].second;
    for (int i = 0;i < n; i++)   tmp_at[i] = vp[i].first;
    WaitingTime(n, tmp_bt, wt, tmp_at);
    TurnAroundTime(n, tmp_bt, wt, tat);
    print(n, tmp_bt, wt, tat);
}

void SJF(int n, int bt[])
{
    int tmp_bt[n];
    for (int i = 0; i < n; i++) tmp_bt[i] = bt[i];
    sort(tmp_bt, tmp_bt + n);

    int wt[n], tat[n];
    wt[0] = 0;
    for (int i = 1; i < n; i++)
        wt[i] = wt[i - 1] + tmp_bt[i - 1];
    TurnAroundTime(n, tmp_bt, wt, tat);
    print(n, tmp_bt, wt, tat);
}

void RR(int n, int bt[], int q)
{
    int wt[n], tat[n], tmp_bt[n];
    for (int i = 0; i < n; i++) tmp_bt[i] = bt[i];

    int t = 0; // Current time
    while (true)
    {
        bool ok = 1;

        for (int i = 0; i < n; i++)
        {
            if (tmp_bt[i] > 0)
            {
                ok = 0;     // There is a pending process
                if (tmp_bt[i] > q)
                {
                    t += q;
                    tmp_bt[i] -= q;
                }
                else
                {
                    t += tmp_bt[i];
                    wt[i] = t - bt[i];
                    tmp_bt[i] = 0;
                }
            }
        }
        if (ok)
            break;
    }
    TurnAroundTime(n, bt, wt, tat);
    print(n, bt, wt, tat);
}

void priority(int n, int bt[], int PriorityList[])
{
    vector<pair<int, int>>vp;
    for (int i = 0; i < n; i++)
        vp.push_back({ PriorityList[i], bt[i] });

    sort(vp.begin(), vp.end());
    int wt[n], tat[n];
    wt[0] = 0;
    for (int i = 1; i < n; i++)
        wt[i] = wt[i - 1] + vp[i - 1].second;

    int tmp_bt[n];
    for (int i = 0; i < n; i++) tmp_bt[i] = vp[i].second;
    TurnAroundTime(n, tmp_bt, wt, tat);
    print(n, bt, wt, tat);
}

int main()
{
    IO();
    string s;
    cin >> s;
    int n;  cin >> n;
    int BurstTime[n], ArrivalTime[n];

    cin >> s;
    for (auto& i : BurstTime) cin >> i;

    cin >> s;
    for (auto& i : ArrivalTime) cin >> i;

    cout << "FCFS Scheduling \n";
    FCFS(n, BurstTime, ArrivalTime);

    cout << "\n\nSJF Scheduling \n";
    SJF(n, BurstTime);       // ShortestJobFirst

    cout << "\n\nRound Robin Scheduling \n";
    cin >> s;
    int q;  cin >> q;
    RR(n, BurstTime, q);     // RoundRobin

    cout << "\n\nPriority Scheduling\n";
    cin >> s;
    int PriorityList[n];
    for (auto& i : PriorityList) cin >> i;
    priority(n, BurstTime, PriorityList);   // Priority
    return 0;
}
/*

*/