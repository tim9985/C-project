#include <iostream>
using namespace std;

void printDigit(int n)
{
    if (n / 10)
    {
        printDigit(n / 10);
    }

    cout << n % 10 << " ";
}

void printReverseDigit(int n)
{
    cout << n % 10 << " ";
    if (n / 10)
    {
        printReverseDigit(n / 10);
    }
}

int main()
{
    int cnt, val;

    cin >> cnt;
    for (int i = 0; i < cnt; i++)
    {
        cin >> val;

        cout << "Backward: ";
        printReverseDigit(val);

        cout << endl
             << "Forward: ";
        printDigit(val);
        cout << endl;
    }
    return 0;
}
