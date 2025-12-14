#include <iostream>
#include <cstring>
#include <cctype>

using namespace std;

void save();
void printCharCnt();
void printCrypt(int gap);

const int MAX_STR = 128;
const int MAX_ALP = 26;
char input[MAX_STR];
int gap;
int count[MAX_STR - 1];

int main()
{

    cin.getline(input, MAX_STR);
    cin >> gap;

    save();
    printCharCnt();
    printCrypt(gap);

    cout << endl;
    cout << input;
}

void save()
{

    for (int i = 0; input[i] != '\0'; i++)
    {
        if (isalpha(input[i]))
        {
            if (islower(input[i]))
            {
                input[i] = toupper(input[i]);
            }
            return;
        }
    }
}

void printCharCnt()
{
    for (int i = 0; i < MAX_ALP; i++)
    {
        count[i] = 0;
    }

    for (int i = 0; input[i] != '\0'; i++)
    {
        if (input[i] >= 'A' && input[i] <= 'Z')
        {
            count[(int)(input[i] - 'A')]++;
        }
        else if (input[i] >= 'a' && input[i] <= 'z')
        {
            count[input[i] - 'a']++;
        }
    }

    for (int i = 0; i < MAX_ALP; i++)
    {
        if (count[i] != 0)
        {
            cout << "[" << (char)('a' + i) << ":" << count[i] << "] ";
        }
    }
}

void printCrypt(int gap)
{
    for (int i = 0; input[i] != '\0'; i++)
    {
        char tmp = input[i];

        if (isalpha(tmp))
        {
            if (isupper(tmp))
            {
                tmp = (tmp - 'A' + gap) % 26;
                if (tmp < 0)
                    tmp += 26;
                tmp = tmp + 'A';
            }
            else if (islower(tmp))
            {
                tmp = (tmp - 'a' + gap) % 26;
                if (tmp < 0)
                    tmp += 26;
                tmp = tmp + 'a';
            }
        }

        cout << tmp;
    }
    cout << endl;
}
