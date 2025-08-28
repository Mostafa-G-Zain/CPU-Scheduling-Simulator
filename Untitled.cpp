#include <bits/stdc++.h>
using namespace std;

void IO()
{
    freopen("Input.txt", "r", stdin);
    freopen("Output.txt", "w", stdout);
}

int main()
{
    vector<string> v = {"Mostafa", "Gamal" , "Zain"};
    for (auto i : v) cout << i << "\n";
    ofstream OutFile;
    OutFile.open("OutStream.txt");
    for (auto i : v)
        OutFile << i << "\n";
    OutFile.close();
}