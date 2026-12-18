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
string timenow();
bool getlastattendence(string &lastdate, string &lastaction);
void attendencepage();
void calculatebill();
void viewmenu(int day);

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
            cout << "username: " << usernames[loginindex]<<endl;
            break;
        }
        case 3:
        {
            attendencepage();
            break;
        }
        case 4:
        {
            calculatebill();
            break;
        }
        case 2:
        {
            viewmenu(0);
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
    cout << "you checked in successfully on " << now<<endl;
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
    cout << "you checked out on " << now<<endl;
}

// 7:- attendance page code used in stdash
void attendencepage()
{
    int choise;
    string lastdate;
    string lastaction;
    do
    {
        cout << "todays date: " << timenow() << "\n";
        getlastattendence(lastdate, lastaction);
        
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
                checkout();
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
                checkin();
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

void acceptorrejectonebystudent(){
    bool anypending = false;
    for(int i = 0 ; i<count ; i++){
        if(status[i]=="P") {
            anypending = true;
            cout<<"user name : "<<usernames[i]<<endl;
            cout<<"1. accept\n";
            cout<<"2. reject\n";
            cout<<"Enter your choice: ";
            int choise = readnum(1, 2);
            switch(choise){
                case 1:
                    status[i]="A";
                    cout<<usernames[i]<<" approved!\n";
                    break;
                case 2:
                    status[i]="R";
                    cout<<usernames[i]<<" rejected!\n";
                    break;
                default:
                    cout<<"invalid choise\n";
            }
        }
    }
    if(!anypending) cout<<"no pending students\n";
    saveusers();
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
        acceptorrejectonebystudent();
        break;
    }
    default:
        cout << "invalid choise\n";
    }
}

// ================= BILL =================
const string monthnames[12] = {"January","February","March","April","May","June",
    "July","August","September","October","November","December"};

// reads one line of attendence.txt  ->  username|Thu Nov 26 05:54:00 2026| checked in
bool readrecord(string line, string &username, int &day, int &month, int &year){
    size_t p1 = line.find('|');
    size_t p2 = line.find('|', p1 + 1);
    if(p1 == string::npos || p2 == string::npos) return false;

    username = line.substr(0, p1);

    string weekday, mon, clocktime;
    istringstream date(line.substr(p1 + 1, p2 - p1 - 1));
    if(!(date >> weekday >> mon >> day >> clocktime >> year)) return false;

    for(char &c : mon) c = tolower(c);   // jan, JAN and Jan all become Jan
    mon[0] = toupper(mon[0]);

    for(month = 0; month < 12; month++){
        if(monthnames[month].substr(0, 3) == mon) return true;
    }
    return false;
}

int daysinmonth(int month, int year){
    int days[12] = {31,28,31,30,31,30,31,31,30,31,30,31};
    if(month == 1 && ((year % 4 == 0 && year % 100 != 0) || year % 400 == 0)) return 29;
    return days[month];
}

// 0 = Monday ... 6 = Sunday, same order as the menu
int weekdayof(int day, int month, int year){
    tm t = {};
    t.tm_mday = day;
    t.tm_mon = month;
    t.tm_year = year - 1900;
    t.tm_hour = 12;
    mktime(&t);                  // fills in the day of the week
    return (t.tm_wday + 6) % 7;
}

int datekey(int day, int month, int year){
    return year * 10000 + (month + 1) * 100 + day;
}

int todaykey(){
    time_t now = time(0);
    tm t = *localtime(&now);
    return datekey(t.tm_mday, t.tm_mon, t.tm_year + 1900);
}

// marks the days of this month from first to last (never after today)
void markstay(bool *present, int month, int year, int first, int last){
    for(int day = 1; day <= daysinmonth(month, year); day++){
        int key = datekey(day, month, year);
        if(key >= first && key <= last && key <= todaykey()) present[day] = true;
    }
}

void markattendance(bool *present, int month, int year){
    ifstream file("attendence.txt");
    string line, username;
    int d, m, y;
    int start = 0;               // date of the open check in, 0 = not checked in

    while(getline(file, line)){
        if(!readrecord(line, username, d, m, y) || username != usernames[loginindex]) continue;

        string action = line.substr(line.rfind('|') + 1);
        for(char &c : action) c = tolower(c);

        if(action.find("out") != string::npos){
            if(start != 0) markstay(present, month, year, start, datekey(d, m, y));
            start = 0;
        }else if(action.find("in") != string::npos){
            if(start != 0) markstay(present, month, year, start, start);  // no check out: only that day
            start = datekey(d, m, y);
        }
    }
    if(start != 0) markstay(present, month, year, start, todaykey());  // still checked in
}

// price of one meal as it was on a particular date
double getprice(int date, int day, int meal){
    ifstream file("pricehistory.txt");
    int start, d, m;
    double price, result = 0, oldest = 0;
    int resultstart = -1, oldeststart = -1;

    while(file >> start >> d >> m >> price){
        if(d != day || m != meal) continue;
        if(start <= date && start >= resultstart){   // newest price on or before that date
            result = price;
            resultstart = start;
        }
        if(oldeststart == -1 || start <= oldeststart){
            oldest = price;
            oldeststart = start;
        }
    }
    if(resultstart == -1) return oldest;   // day is older than the menu: use first price
    return result;
}

// recursion: adds breakfast + lunch + dinner
double daytotal(int date, int weekday, int meal){
    if(meal == 3) return 0;      // base case
    return getprice(date, weekday, meal) + daytotal(date, weekday, meal + 1);
}

string daynames[7] = {"Monday","Tuesday","Wednesday","Thursday","Friday","Saturday","Sunday"};
void printbill(int month, int year){
    bool present[32] = {false};
    markattendance(present, month, year);

    int days = 0;
    double total = 0;
    cout << monthnames[month] << " " << year << "\n";

    for(int day = 1; day <= daysinmonth(month, year); day++){
        if(!present[day]) continue;
        int weekday = weekdayof(day, month, year);
        double amount = daytotal(datekey(day, month, year), weekday, 0);
        cout << "  " << day << " " << daynames[weekday] << " : Rs." << amount << "\n";
        days++;
        total += amount;
    }
    cout << "days attended: " << days << "\n";
    cout << "total bill   : Rs." << total << "\n";
}

// bill of the running month, from the 1st up to today
void currentbill(){
    time_t now = time(0);
    tm today = *localtime(&now);

    cout << "\n--- CURRENT BILL (in progress) ---\n";
    cout << "period: 1 to " << today.tm_mday << " " << monthnames[today.tm_mon] << "\n";
    printbill(today.tm_mon, today.tm_year + 1900);
}

// every finished month, starting from the student's first check in
void pastbills(){
    time_t now = time(0);
    tm today = *localtime(&now);
    // each month gets one number, so we can loop across years (Dec -> Jan)
    int currentmonth = (today.tm_year + 1900) * 12 + today.tm_mon;
    int firstmonth = currentmonth;

    ifstream file("attendence.txt");
    string line, username;
    int d, m, y;
    while(getline(file, line)){
        if(readrecord(line, username, d, m, y) && username == usernames[loginindex]
           && y * 12 + m < firstmonth){
            firstmonth = y * 12 + m;
        }
    }
    file.close();

    cout << "\n--- PAST BILLS ---\n";
    if(firstmonth == currentmonth){
        cout << "no past bills yet\n";
        return;
    }
    // newest month first
    for(int i = currentmonth - 1; i >= firstmonth; i--){
        cout << "\n";
        printbill(i % 12, i / 12);
    }
}

void calculatebill(){
    int choice;
    do{
        cout << "\n===== BILL PAGE =====\n";
        cout << "1. current bill\n";
        cout << "2. past bills\n";
        cout << "3. back\n";
        cout << "Enter your choice: ";
        choice = readnum(1, 3);
        switch(choice){
            case 1:
                currentbill();
                break;
            case 2:
                pastbills();
                break;
            case 3:
                break;
            default:
                cout << "invalid choice\n";
        }
    }while(choice != 3);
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

// ================= PRICE HISTORY =================
// one number for each date, e.g. 26 Nov 2026 -> 20261126

// pricehistory.txt  ->  startdate day meal price
void recordprices(int startdate)
{
    ofstream file("pricehistory.txt", ios::app);
    if (!file)
    {
        cout << "file opening failed!\n";
        return;
    }
    for (int d = 0; d < 7; d++)
    {
        for (int m = 0; m < 3; m++)
        {
            if (menuitem[d][m] != "not set")
                file << startdate << " " << d << " " << m << " " << menuprice[d][m] << endl;
        }
    }
}

// first run only: the menu you already have counts for all earlier days
void starthistory()
{
    ifstream file("pricehistory.txt");
    if (!file)
        recordprices(0);
}
void savemenu()
{
    ofstream file("menu.txt");
    if (!file)
    {
        cout << "file opening failed!\n";
        return;
    }
    for (int d = 0; d < 7; d++)
    {
        for (int m = 0; m < 3; m++)
        {
            file << menuitem[d][m] << "|" << menuprice[d][m] << endl;
        }
    }
    recordprices(todaykey());
}
// recursion: prints the 3 meals of one day using pointers
void showmeals(string *item, double *price, int m)
{
    if (m == 3)
        return; // base case
    cout << "  " << mealnames[m] << ": " << *(item + m) << "  -  Rs." << *(price + m) << "\n";
    showmeals(item, price, m + 1);
}
// recursion: prints all 7 days (view only)
void viewmenu(int day)
{
    if (day == 7)
        return; // base case
    cout << "\n"
         << daynames[day] << "\n";
    showmeals(menuitem[day], menuprice[day], 0);
    viewmenu(day + 1);
}
bool haspipe(const string &text, int i = 0)
{
    if (i == (int)text.length())
        return false;
    if (text[i] == '|')
        return true;
    return haspipe(text, i + 1);
}
// pointers: changes the real values in the arrays
void editmeal(string *item, double *price)
{
    while (true)
    {
        cout << "food name: ";
        getline(cin >> ws, *item); // allows spaces
        if (!haspipe(*item))
            break; // valid, leave the loop
        cout << "'|' is not allowed.\n";
    }

    cout << "price: ";
    while (!(cin >> *price) || *price < 0)
    {
        if (cin.eof())
            exit(0);
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "enter a valid price: ";
    }
}
void changeonemeal()
{
    for (int d = 0; d < 7; d++)
        cout << d + 1 << ". " << daynames[d] << "\n";
    cout << "choose day: ";
    int d = readnum(1, 7) - 1;

    for (int m = 0; m < 3; m++)
        cout << m + 1 << ". " << mealnames[m] << "\n";
    cout << "choose meal: ";
    int m = readnum(1, 3) - 1;

    editmeal(&menuitem[d][m], &menuprice[d][m]);
    savemenu();
    cout << "menu updated!\n";
}

void newweekmenu()
{
    for (int d = 0; d < 7; d++)
    {
        for (int m = 0; m < 3; m++)
        {
            cout << "\n"
                 << daynames[d] << " - " << mealnames[m] << "\n";
            editmeal(&menuitem[d][m], &menuprice[d][m]);
        }
    }
    savemenu();
    cout << "weekly menu saved!\n";
}

// admin: view and change
void adminmenupage()
{
    int choice;
    do
    {
        cout << "\n===== MANAGE MENU =====\n";
        cout << "1. view weekly menu\n";
        cout << "2. change one meal\n";
        cout << "3. enter menu for the whole week\n";
        cout << "4. back\n";
        cout << "Enter your choice: ";
        choice = readnum(1, 4);
        if (choice == 1)
            viewmenu(0);
        else if (choice == 2)
            changeonemeal();
        else if (choice == 3)
            newweekmenu();
    } while (choice != 4);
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
            adminmenupage();
            break;
        case 4:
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
void loadusers()
{
    ifstream file("users.txt");
    if (!file)
        return;
    count = 0;
    while (count < 100 && file >> usernames[count] >> passwords[count] >> status[count])
    { // you must load that values which you will use otherwise it will not work
        count++;
    }
    file.close();
}

int main()
{
    // ofstream file("users.txt", ios::trunc);
    // file.close();
    loadmenu();

    starthistory();
    timenow();
    loadusers();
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
            adminlogin();
            break;
        case 4:
            exit(0);
        default:
            cout << "Invalid choice, try again.\n";
        }

    } while (choice != 4);
    return 0;
}
