#include <iostream>
#include<string>
#include<fstream>
#include<ctime>
#include<sstream>
using namespace std;

int count = 0; 
string usernames[100];  // no garbage value
string passwords[100];
string status[100];

//1:- function to read a number from user input within a specified range
int readnum(int low, int high){
    string text;
    while(cin >> text){
        if(text.length() == 1 && text[0] >= '0' + low && text[0] <= '0' + high){
            return text[0] - '0';     // character '3' becomes number 3
        }
        cout << "enter a number from " << low << " to " << high << ": ";
    }
    exit(0);
}

/* 3:- for spaces tracking: this funtion runs for 5 times and for each stack the &text is refrence to
 the same string and i is the index of the character being checked for i new variable is created in each stack */
 
bool hasbadchar(const string &text, int i = 0){
    if(text.empty()) return true;  // check for ctrl z bcz it will return empty string
    if(i == (int)text.length()) return false;  // base case
    if(text[i] == ' ' || text[i] == '|') return true;
    return hasbadchar(text, i + 1); // recurssion case
}

//4:- saveusers code used in signup
void saveusers(){     //function dead zone matters
    ofstream file("users.txt");  /* here append mode will also work but when the admin approves or rejects 
    a student then the status will be changed and we need to save the new status in the file 
    so we need to overwrite the file with new data so we will use defaul overwrite mode which will overwrite the file
     with new data*/
    for(int i=0 ; i< count ; i++){
        file<< usernames[i]<<" "<<passwords[i]<<" "<<status[i]<<endl; // write each user's data to the file
    }
    file.close();  // close the file after writing
}

//2:- function for signup
void signup(){
    
    if(count>=100){
        cout<<"List is full";
       
        return;
    }else{
        /*cout<<"Enter your username: ";
        cin>>usernames[count];*/
        while(true){
        cout << "Enter name: ";
        getline(cin>>ws, usernames[count]); // ws to ignore leading whitespace and allow spaces in the name

        if(hasbadchar(usernames[count])){
            cout << "spaces and | are not allowed.\n";
            continue;
        };   // valid input, leave the loop

        
          bool taken = false;
    for(int i = 0; i < count; i++){
        if(usernames[i] == usernames[count]) taken = true;
    }

    if(taken){
        cout << "username already taken.\n";
        continue;
    }
    else{
        break;
    } 
    }
       
           while(true){
        cout << "Enter password: ";
        getline(cin>>ws, passwords[count]);
        /*check for | as well bcz we are using it as separator while retreving data from file*/
        if(hasbadchar(passwords[count])) {
            cout << "spaces and | are not allowed in the password.\n"; 
            continue;
        }
        break;   // valid input, leave the loop
    }

        status[count] = "P";  // pending status for new users unless admin approves it
        
        count++;  // increment the count of users after adding a new user
        cout << "signup successful! waiting for admin approval.\n";

        saveusers(); // save the new user to the file
    }
}

int main(){
    int choice;
      do {
        cout << "\n===== LOGIN PAGE =====\n";
        cout << "1. Sign Up\n";
        cout << "2. Log In\n";
        cout << "3. admin login\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        choice = readnum(1, 5);

        switch (choice) {
            case 1:
                cout << "Sign Up selected\n";
                //signup();
                break;
            case 2:
                cout << "Log In selected\n";
               // logIn();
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
