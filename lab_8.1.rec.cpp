#include <iostream>
#include <cstring>
using namespace std;

int Count(char* str, int i)
{
    int len = strlen(str);
    if (i + 3 >= len) // менше ніж 4 символи залишилось — вихід
        return 0;

    if (str[i] == str[i+1] && str[i] == str[i+2] && str[i] == str[i+3])
        return 1 + Count(str, i + 4); // пропускаємо групу
    else
        return Count(str, i + 1);     // ідемо далі
}

char* Change(char* dest, const char* str, char* t, int i)
{
    int len = strlen(str);

    if (i + 3 < len &&
        str[i] == str[i+1] &&
        str[i] == str[i+2] &&
        str[i] == str[i+3])
    {
        strcat(t, "**");     // додаємо заміну
        return Change(dest, str, t + 2, i + 4); // пропускаємо 4 символи
    }

    if (i < len)
    {
        *t++ = str[i];  
        *t = '\0';
        return Change(dest, str, t, i + 1);
    }

    *t = '\0';
    return dest;
}

int main()
{
    char str[200];

    cout << "Enter string: " << endl;
    cin.getline(str, 199);

    cout << "String contains " << Count(str, 0)
         << " groups of four identical symbols" << endl;

    char* dest = new char[300];
    dest[0] = '\0';

    char* result = Change(dest, str, dest, 0);

    cout << "Modified string: " << result << endl;

    delete[] dest;
    return 0;
}
