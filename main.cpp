#include <iostream>
#include <conio.h>
#include <windows.h>
#include <time.h>
#include <vector>
#include <algorithm>
#include<numeric>

using namespace std;

bool endOfTurn = false, endOfGame = false;
void endOperations();
void writeLine();
void initConsole();
void textColor(int);
void gotoxy(int, int);
int pointsCount(int);
int getRandomNumber();
template<typename>
int findIndex(vector<char>&, char);
template<typename>
int findIndex(vector<int>, int);
int myCorefunc();

int main()
{
    initConsole();
    do
    {
        myCorefunc();
    }
    while(!endOfGame);
    return 0;
}

void endOperations()
{
    int z;
    pointsCount(0); // nulled point counter
    gotoxy(14, 12);
    textColor(15);
    cout << "You Lose! Do you want continue? [Y/N]";

    while(endOfTurn)
    {
        static int i = 13;
        z = getch();
        if (z != 'n' && z != 'N' && z != 'y' && z != 'Y')
        {
            textColor(15);
            gotoxy(0, ++i);
            cout << "Give correct character!";
        }
        else if(z == 'y' || z == 'Y')
        {
            i = 13;
            endOfTurn = false;
            system("cls");
            writeLine();
        }
        else if(z == 'N' || z == 'n')
        {
            endOfGame = true;
            endOfTurn = false;
        }
    }
}

void writeLine()
{
    textColor(15);
    gotoxy(0, 22);
    cout << "________________________________________________________________________________";
}

void initConsole()
{
    HANDLE hOut;
    CONSOLE_CURSOR_INFO ConCurInf;
    hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTitle("Master of keyboard C++ by Priboi");
    ConCurInf.dwSize = 10;                   // cursor size
    ConCurInf.bVisible = FALSE;
    SetConsoleCursorInfo(hOut, &ConCurInf);
    system("cls");
    writeLine();
}

void textColor(int color)
{
    HANDLE hConsole;
    hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, color);     // color 0 - black  color 15 - white  color 10 - green
}

void gotoxy(int x, int y)
{
    COORD c;
    c.X = x;
    c.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), c );
}

int pointsCount(int zerowanie)
{
    int static points = 0;
    if(zerowanie == 0) return points = 0;
    return ++points;
}

int getRandomNumber()
{
    srand(time(NULL));
    return rand();
}


template <typename T1, typename T2> // T1 - vector<int> lub vector<char>&
int findIndex(T1 &arr, T2 item)
{
    for(auto i = 0; i < arr.size(); ++i)
    {
        if(arr[i] == item)
            return i;
    }
    return -1; // if -1 that means the first chars in same column have get down recently and element in vector is deleted that means others chars in same column will not be present in this vector
}


int myCorefunc()
{
    char rakieta = 127, character;
    int a = 0, timecount = 1, b, tmp, ii, iii;
    vector<char> vectorOfChars = {'a'}; // protection against drawing same character at the same time on monitor and also collection of all character on screen
    vector<int> lifes(80);
    iota(begin(lifes), end(lifes), 0);
    vector<int> x{0}, y = {0}, h = {21}, u = {0};
    vector<bool> hitted = {false};
    bool clearElements = false, clearElements2 = false;

    while(1)
    {
        for (int i = 0; i < vectorOfChars.size(); i++) // vectorOfChars.size()
        {
            if(kbhit())
            {
                a = getch();
            }
            if(timecount % 4 == 0)
            {
                timecount++;
                y.push_back(0);
                h.push_back(21);
                u.push_back(0);
                hitted.push_back(false);
                tmp = rand() * getRandomNumber() % lifes.size();  // get on beginning possible column where char can get down(where never get down before)
                x.push_back(lifes[tmp]);
                b = rand() % 2;
                b ? character = rand() % 25 + 65 : character = rand() % 25 + 97;  // draw upper or lower case character
                while(find(vectorOfChars.begin(), vectorOfChars.end(), character) != vectorOfChars.end()) // check is drawed char is already in vector if is draw another. It prevent from get same character on screen at the same time
                {
                    b ? character = rand() % 25 + 65 : character = rand() % 25 + 97;  // draw upper or lower case character
                }
                vectorOfChars.push_back(character); // if not already in vector add this character to vector
            }
            if(hitted[i] == false && y[i] < 23)
            {
                gotoxy(x[i], y[i]);
                textColor(15);
                cout << vectorOfChars[i];
            }

            if(a == vectorOfChars[i])
            {
                hitted[i] = true;
                u[i] = y[i];
                a = 0;

                gotoxy(0, 24);
                textColor(15);
                cout << "Your points: " << pointsCount(1);
            }
            if(y[i] <= 21 && hitted[i] == true)
            {
                if(h[i] >= u[i])      // drawing rocket from down of screen
                {
                    gotoxy(x[i], h[i]);
                    textColor(10);
                    cout << rakieta;
                    gotoxy(x[i], u[i]); // drawing keep going get down character and keep going up rocket until they meet
                    cout << vectorOfChars[i];
                    h[i]--;
                    u[i]++;
                }
            }
            else if(hitted[i] == false) y[i]++;
            if(y[i] == 23)
            {
                gotoxy(x[i], y[i] - 1);   // delete underscore when character hit the ground
                textColor(0);
                cout << vectorOfChars[i];

                clearElements2 = true; // this flag let the loop write all the others elements and then we can clear elements. Second flag clearElements is similar to this clearElements2
                iii = i; // remember this id

                if(findIndex(lifes, x[i]) != -1) lifes.erase(lifes.begin() + findIndex(lifes, x[i])); // needed condition because when many chars get down in one column the first will delete element from vector and we have to do something with rest chars
                if(lifes.size() == 0)
                {
                    endOfTurn = true;
                    endOperations();
                    return 0;
                }
            }
        }
        if(clearElements2 == true)
        {
            x.erase(x.begin() + findIndex(x, x[iii]));
            y.erase(y.begin() + findIndex(y, y[iii]));
            h.erase(h.begin() + findIndex(h, h[iii]));
            u.erase(u.begin() + findIndex(u, u[iii]));
            hitted.erase(hitted.begin() + findIndex(hitted, hitted[iii]));
            vectorOfChars.erase(vectorOfChars.begin() + findIndex(vectorOfChars, vectorOfChars[iii]));
            clearElements2 = false;
        }
        Sleep(100);  // after this sleep we hide all elements on screen
        timecount++; // resposible for spawning new characters
        for(int i = 0; i < vectorOfChars.size(); i++)
        {
            if(hitted[i] == false)
            {
                gotoxy(x[i], y[i] - 1);
                textColor(0);
                cout <<  vectorOfChars[i];
                gotoxy(x[i], y[i] - 2);
                textColor(0);
                cout <<  vectorOfChars[i];
            }
            else if(hitted[i] == true)
            {
                if(h[i] < u[i])
                {
                    clearElements = true;
                    ii = i;
                }
                gotoxy(x[i], h[i] + 1);
                textColor(0);
                cout << rakieta;
                gotoxy(x[i], u[i] - 1);
                cout << vectorOfChars[i];
            }
            if(clearElements == true && vectorOfChars.size() - 1 == i)
            {
                x.erase(x.begin() + findIndex(x, x[ii]));
                y.erase(y.begin() + findIndex(y, y[ii]));
                h.erase(h.begin() + findIndex(h, h[ii]));
                u.erase(u.begin() + findIndex(u, u[ii]));
                hitted.erase(hitted.begin() + findIndex(hitted, hitted[ii]));
                vectorOfChars.erase(vectorOfChars.begin() + findIndex(vectorOfChars, vectorOfChars[ii]));
                clearElements = false;
            }
        }
    }
}
