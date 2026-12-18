#include <iostream>
#include <string>
#include <fstream>
#include <ctime>
#include <sstream>
using namespace std;

int count = 0;
string usernames[100]; // no garbage value
string passwords[100];
string status[100];
int loginindex = -1; // it can hold any negative value to indicate that no user is logged in

// 1:- function to read a number from user input within a specified range
int readnum(int low, int high)
{
    string text;
    while (cin >> text)
    {
        if (text.length() == 1 && text[0] >= '0' + low && text[0] <= '0' + high)
        {
            return text[0] - '0'; // character '3' becomes number 3
        }
        cout << "enter a number from " << low << " to " << high << ": ";
    }
    exit(0);
}

/* 3:- for spaces tracking: this funtion runs for 5 times and for each stack the &text is refrence to
 the same string and i is the index of the character being checked for i new variable is created in each stack */

bool hasbadchar(const string &text, int i = 0)
{
    if (text.empty())
        return true; // check for ctrl z bcz it will return empty string
    if (i == (int)text.length())
        return false; // base case
    if (text[i] == ' ' || text[i] == '|')
        return true;
    return hasbadchar(text, i + 1); // recurssion case
}

// 4:- saveusers code used in signup
void saveusers()
{                               // function dead zone matters
    ofstream file("users.txt"); /* here append mode will also work but when the admin approves or rejects
   a student then the status will be changed and we need to save the new status in the file
   so we need to overwrite the file with new data so we will use defaul overwrite mode which will overwrite the file
    with new data*/
    for (int i = 0; i < count; i++)
    {
        file << usernames[i] << " " << passwords[i] << " " << status[i] << endl; // write each user's data to the file
    }
    file.close(); // close the file after writing
}

// 2:- function for signup
void signup()
{

    if (count >= 100)
    {
        cout << "List is full";

        return;
    }
    else
    {
        /*cout<<"Enter your username: ";
        cin>>usernames[count];*/
        while (true)
        {
            cout << "Enter name: ";
            getline(cin >> ws, usernames[count]); // ws to ignore leading whitespace and allow spaces in the name

            if (hasbadchar(usernames[count]))
            {
                cout << "spaces and | are not allowed.\n";
                continue;
            }; // valid input, leave the loop

            bool taken = false;
            for (int i = 0; i < count; i++)
            {
                if (usernames[i] == usernames[count])
                    taken = true;
            }

            if (taken)
            {
                cout << "username already taken.\n";
                continue;
            }
            else
            {
                break;
            }
        }

        while (true)
        {
            cout << "Enter password: ";
            getline(cin >> ws, passwords[count]);
            /*check for | as well bcz we are using it as separator while retreving data from file*/
            if (hasbadchar(passwords[count]))
            {
                cout << "spaces and | are not allowed in the password.\n";
                continue;
            }
            break; // valid input, leave the loop
        }

        status[count] = "P"; // pending status for new users unless admin approves it

        count++; // increment the count of users after adding a new user
        cout << "signup successful! waiting for admin approval.\n";

        saveusers(); // save the new user to the file
    }
}
// 6:- stdash code used in login
void stdash()
{
    int choice;
    do
    {
        cout << "\n===== stdashboard PAGE =====\n";
        cout << "1. view profile\n";
        cout << "2. view weekly menu\n";
        cout << "3. attendence page\n";
        cout << "4. calculate bill\n";
        cout << "5. Exit\n";

        cout << "Enter your choice: ";
        choice = readnum(1, 5);
        switch (choice)
        {
        case 1:
        {
            cout << "username: " << usernames[loginindex];
            break;
        }
        case 3:
        {
            attendencepage();
            break;
        }
        case 4:
        {
            // calculatebill();
            break;
        }
        case 2:
        {
            // viewmenu(0);
            break;
        }
        }
    } while (choice != 5);
}

// 11:- checkin code used in attendance page
void checkin()
{
    // string todaydate = timenow();
    ofstream file("attendence.txt", ios::app);
    if (!file)
    {
        cout << "file opening failed!\n";
        return;
    }
    string now = timenow();
    file << usernames[loginindex] << "|" << now << "| checked in \n";
    file.close();
    cout << "you checked in successfully on " << now;
}

// 12:- checkout code used in attendance page
void checkout()
{
    ofstream file("attendence.txt", ios::app);
    if (!file)
    {
        cout << "file opening failed!\n";
        return;
    }
    string now = timenow();
    file << usernames[loginindex] << "|" << now << "| checked out \n";
    file.close();
    cout << "you checked out on " << now;
}

// 7:- attendance page code used in stdash
void attendencepage()
{
    int choise;
    string lastdate;
    string lastaction;
    do
    {
        cout << "todays date: " << timenow();
        bool found = getlastattendence(lastdate, lastaction);
        cout << found << endl;
        cout << "date: " << lastdate << " " << "actoin: " << lastaction << "\n";

        if (lastaction == " checked in ")
        {
            cout << "1. checkout\n";
            cout << "2. exit\n";
            cout << "Enter your choise: ";
            choise = readnum(1, 2);
            switch (choise)
            {
            case 1:
                // checkout();
                break;
            case 2:
                cout << "exit\n";
                break;
            default:
                cout << "invalid choise\n";
            }
        }
        else
        {
            cout << "1. checkin\n";
            cout << "2. exit\n";
            cout << "Enter your choise: ";
            choise = readnum(1, 2);
            switch (choise)
            {
            case 1:
                // checkin();
                break;
            case 2:
                cout << "exit\n";
                break;
            default:
                cout << "invalid choise\n";
            }
        }
    } while (choise != 2);
}
// 8:- time now func used in attendancepage
string timenow()
{
    time_t now;
    time(&now);
    string today = asctime(localtime(&now));
    today.pop_back();
    return today;
}

// 9:- getlast attendence code used in attendance page
bool getlastattendence(string &lastdate, string &lastaction)
{

    ifstream file("attendence.txt");
    string line;
    bool found = false;
    while (getline(file, line))
    {
        size_t p1 = line.find('|');
        size_t p2 = line.find('|', p1 + 1);
        if (p1 == string::npos || p2 == string::npos)
            continue;
        string username = line.substr(0, p1);
        string date = line.substr(p1 + 1, p2 - p1 - 1);
        string action = line.substr(p2 + 1);
        if (username == usernames[loginindex])
        {
            lastdate = date;
            lastaction = action;
            found = true;
        }
    }
    file.close();
    return found;
}

// 5:- login code
void logIn()
{
    string username, password;

    cout << "\n--- LOG IN ---\n";
    cout << "Username: ";
    cin >> username;
    cout << "Password: ";
    cin >> password;

    bool found = false;
    int i; // this i will be used after the loop to get the index of the user who logged in successfully
    for (i = 0; i < count; i++)
    {
        if ((usernames[i] == username) && (passwords[i] == password))
        {
            found = true;
            break;
        }
    }

    if (found)
    {
        if (status[i] == "P")
        {
            cout << "Login pending" << ".\n";
        }
        else if (status[i] == "R")
        {
            cout << "your login request is rejected.\n";
        }
        else if (status[i] == "A")
        {
            cout << "login successfully!\n";
            loginindex = i;
            stdash();
        }
    }
    else
    {
        cout << "wrong username or password.\n";
    }
}

// 15:-
void viewpendingstudents()
{
    cout << "\n--- PENDING STUDENTS ---\n";
    bool anypending = false;
    for (int i = 0; i < count; i++)
    {
        if (status[i] == "P")
        {
            cout << "user name : " << usernames[i] << endl;
            anypending = true;
        }
    }
    if (!anypending)
    {
        cout << "no pending students\n";
        return;
    }
    cout << "1. accept all pending students\n";
    cout << "2. reject all pending students\n";
    cout << "3. accept or reject one by one\n";
    cout << "Enter your choice: ";
    int choise = readnum(1, 3);
    switch (choise)
    {
    case 1:
    {
        for (int i = 0; i < count; i++)
        {
            if (status[i] == "P")
                status[i] = "A";
        }
        cout << "all pending students approved!\n";
        saveusers();
        break;
    }
    case 2:
    {
        bool anypending = false;
        for (int i = 0; i < count; i++)
        {

            if (status[i] == "P")
            {
                anypending = true;
                status[i] = "R";
            }
        }
        if (!anypending)
        {
            cout << "no pending students\n";
            return;
        }
        cout << "all pending students rejected!\n";
        saveusers();
        break;
    }
    case 3:
    {
        //  acceptorrejectonebystudent();
        break;
    }
    default:
        cout << "invalid choise\n";
    }
}

// ================= WEEKLY MENU =================
string menuitem[7][3];  // [day][meal] food name
double menuprice[7][3]; // [day][meal] price

string mealnames[3] = {"Breakfast", "Lunch", "Dinner"};

// menu.txt has one line for every meal  ->  item|price
void loadmenu()
{
    ifstream file("menu.txt");
    for (int d = 0; d < 7; d++)
    {
        for (int m = 0; m < 3; m++)
        {
            if (!getline(file, menuitem[d][m], '|') || !(file >> menuprice[d][m]))
            {
                menuitem[d][m] = "not set";
                menuprice[d][m] = 0;
            }
            file.ignore(1000, '\n');
        }
    }
}

// 16:-
void usersList()
{
    cout << "\n--- USERS LIST ---\n";

    if (count == 0)
    {
        cout << "No users registered yet.\n";
        return;
    }

    for (int i = 0; i < count; i++)
    {
        cout << i + 1 << ". " << usernames[i] << endl;
    }
}
// 14:- admin login code
void admindashboard()
{
    int choice;
    do
    {
        cout << "\n===== ADMIN DASHBOARD =====\n";
        cout << "1. View Pending Students\n";
        cout << "2. Users List\n";
        cout << "3. Manage Menu\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        choice = readnum(1, 4);

        switch (choice)
        {
        case 1:
            viewpendingstudents();
            break;
        case 2:
            usersList();
            break;
        case 3:
            // adminmenupage();
            break;
        default:
            cout << "invalid choice\n";
        }
    } while (choice != 4);
}

string adminname = "admin";
string adminid = "1";
// 13:- admin login code
void adminlogin()
{
    string name, id;

    cout << "\n--- LOG IN ---\n";
    cout << "admin name: ";
    cin >> name;
    cout << "id: ";
    cin >> id;

    bool found = false;

    if ((adminname == name) && (id == adminid))
    {
        found = true;
    }

    if (found)
    {
        cout << "login successfully";
        admindashboard();
    }
    else
        cout << "login failed";
}

int main()
{
    timenow();
    int choice;
    do
    {
        cout << "\n===== LOGIN PAGE =====\n";
        cout << "1. Sign Up\n";
        cout << "2. Log In\n";
        cout << "3. admin login\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        choice = readnum(1, 5);

        switch (choice)
        {
        case 1:
            cout << "Sign Up selected\n";
            signup();
            break;
        case 2:
            cout << "Log In selected\n";
            logIn();
            break;

        case 3:
            cout << "admin login \n";
            // adminlogin();
            break;
        case 4:
            exit(0);
        default:
            cout << "Invalid choice, try again.\n";
        }

    } while (choice != 4);
    return 0;
}
