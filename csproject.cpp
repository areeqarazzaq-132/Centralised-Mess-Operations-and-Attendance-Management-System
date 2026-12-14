#include <iostream>
using namespace std;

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