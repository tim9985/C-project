#include <iostream>
using namespace std;

int main()
{
    int num;
    cin >> num;

    while (num)
    {
        int input;
        int isComplete = 1;

        cin >> input;

        for (int i = 2; i <= input; i++)
        {

            // 완전수인지 판단
            int sum = 0;
            int c_cnt = 0;

            for (int j = 1; j < i; j++)
            {

                if (i % j == 0)
                {
                    sum += j;
                    c_cnt++;
                }
            }

            // 완전수일때
            if (sum == i)
            {
                if (isComplete == 0)
                {
                    cout << endl;
                    isComplete = 1;
                }
                cout << "[C] " << sum << " = ";
                for (int j = 1; j < i; j++)
                {

                    if (i % j == 0)
                    {
                        cout << j;
                        if (c_cnt - 1)
                        {
                            cout << " + ";
                            c_cnt--;
                        }
                    }
                }
            }

            // 10 이상 소수일때
            if (i >= 10)
            {
                int divisor_cnt = 0;
                for (int j = 1; j <= i; j++)
                {
                    if (divisor_cnt > 2)
                        break;

                    if (i % j == 0)
                    {
                        divisor_cnt++;
                    }
                }

                if (divisor_cnt == 2)
                {
                    if (isComplete)
                    {
                        cout << endl
                             << "[P] ";
                        isComplete = 0;
                    }
                    else
                    {
                        cout << ", ";
                    }

                    cout << i;
                }
            }
        }

        cout << endl;
        num--;
    }
}