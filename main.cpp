#include <iostream> // input output stream, for cin, cout, etc
#include <limits> // for numeric limits used in choiceInput function
#include <fstream> // file stream for file handling
#include <string> 
using namespace std;

// without comments, I was lost the first time i opened the project after a few days of gap between prior coding session
// I wont make the same mistake again, it also makes searching data with naked eye easier...
// ...even if it is obvious from reading the code. I also make comments longer, hehe-heh :P

// constants for the Bus No. of Seats, Types & Capacity

const int ROWS = 10;
const int COLS = 4;
const int ECONOMY = 1000;
const int EXECUTIVE = 2000;
const int BUSINESS = 3000;
const int BUS_CAPACITY = ROWS * COLS;

// Fixed Fare rates for cities in Rupees, & %age refund on ticket
const int ISLAMABAD = 500;
const int RAWALPINDI = 550;
const int ABBOTTABAD = 750;
const int PESHAWAR = 600;
const int HASANABDAL = 250;
const int REFUND_PERCENT = 80;  // % returned on cancellation 5 hours before departure

// Constants for User Roles
const int ROLE_PASSENGER = 1;
const int ROLE_DRIVER = 2;
const int ROLE_ADMIN = 3;

// Constants for Booking Status, (ST for status)
const int ST_CANCELLED = 0;
const int ST_CONFIRMED = 1;
const int ST_COMPLETED = 2;

// constants for file names
const string USERS_FILE = "users.txt";
const string BOOKING_FILE = "bookings.txt";

// header printer
void printHeading(string title) {
    cout << "=============================================================\n";
    cout << "  " << title << endl;
    cout << "=============================================================\n";
}

//convert input to lower case
string toLower(string s) {
    for (int i = 0; i < s.length(); i++) {
        s[i] = tolower(s[i]);
    }
    return s;
}

// validates yes / no input and returns boolean
bool yesNo(const string& prompt) {
    string s;
    while (true) {
        cout << prompt + " (y/n): ";
        getline (cin, s);
        s = toLower(s);
        if (s == "y" || s == "yes") return true;
        if (s == "n" || s == "no") return false;
        cout << "  Please type y or n.\n\n";
    }
}

// validates if input is a number / integer value, for error handling
void choiceInput(int &choice) {
    cout << "Enter your choice: ";
    do {
        cin >> choice;
        if (cin.fail()) {
            cin.clear(); // clear the error flag
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // discard the invalid input buffer
            choice = -1; // set choice to an invalid state to continue the loop
            cout << "\nInvalid input. Please enter a number: ";
        }
    } while (choice == -1);
}

// empty function placeholders for later
void bookTicket(string &currentUser) {
    ;
}

void viewBookings(string &currentUser) {
    ;
}

void cancelBooking(string &currentUser) {
    ;
}

void cancelBus(string &currentUser) {
    ;
}

void viewUsers() {
    ;
}

void registerUser() {
    ifstream inFile(USERS_FILE);
    string name, username, password; 
    inFile.close();
}

void recoverPassword(string &currentUser) {
    ;
}


void login(string &currentUser) {
    ifstream inFile(USERS_FILE); // opens the user file to read user data
    string name, username, password; // variables to store data read from each line in the file
    int lineNumber = 0; // variable to keep track of the line number in the file, it skips line 1 that stores admin credentials

    string inpUsername, inpPassword;
    cout << "Enter Your Username: ";
    cin >> inpUsername;
    cout << "Enter Your Password: ";
    cin >> inpPassword;

    while (inFile >> name >> username >> password) { // reads each line of the file and stores the data in the variables, works like cin
        lineNumber++; // increment line number for each user read
        if (username == inpUsername && password == inpPassword) {
            cout << "Login successful! Welcome, " << name << ".\n\n";
            currentUser = username; // store the username of the currently logged-in user
            if (lineNumber == 1) { // if line number is 1, it means the user is admin
                adminMenu();
            } else { // otherwise, the user is a passenger
                PassengerMenu();
            }
            inFile.close(); // closes the file after reading the data
            return; // exit the function after successful login
        }
    }

    inFile.close(); // closes the file after reading the data
    cout << "Invalid username or password.\n\n";

    cout << "1. Try Again\n2. Register\n3. Recover Password\n0. Exit\n";
    int choice;
    choiceInput(choice);
    switch (choice) {
        case 1: {login(currentUser); break;}
        case 2: {registerUser(); break;}
        case 3: {recoverPassword(currentUser); break;}
        case 0: {cout << "Exiting program...\n\n"; break;}
        default: {cout << "Invalid choice. Please try again.\n\n";}
    }
}

// passenger Menu
void PassengerMenu() {
    printHeading("Passenger Menu");
    int choice;
    do {
        cout << "\n1. Book Ticket\n2. View Bookings\n3. Cancel Booking\n0. Logout\n";
        choiceInput(choice);
        switch (choice) {
            case 1: {bookTicket(currentUser); break;}
            case 2: {viewBookings(currentUser); break;}
            case 3: {cancelBooking(currentUser); break;}
            case 0: {cout << "Logging out...\n\n"; break;}
            default: {cout << "Invalid choice. Please try again.\n\n";}
        }
    } while (choice != 0);
}

// Admin Menu
void adminMenu() {
    printHeading("Admin Menu");
    int choice;
    do {
        cout << "\n1. View Users\n2. Cancel a Booking\n3. Cancel a Bus\n0. Logout\n";
        choiceInput(choice);
        switch (choice) {
            case 1: {viewUsers(currentUser); break;}
            case 2: {cancelBooking(currentUser); break;}
            case 3: {cancelBus(currentUser); break;}
            case 0: {cout << "Logging out...\n\n"; break;}
            default: {cout << "Invalid choice. Please try again.\n\n";}
        }
    } while (choice != 0);
}

// main program
int main() {
    printHeading("Bus Ticket Reservation System");
    cout << "\n1. Login\n2. Register\n3. Recover Password\n0. Exit\n"; 
    string currentUser; // variable to store the username of the currently logged-in user
    int choice = -1;
    do {
        choiceInput(choice);
        switch (choice) {
            case 1: {login(currentUser); break;}
            case 2: {registerUser(); break;}
            case 3: {recoverPassword(currentUser); break;}
            case 0: {cout << "Exiting program...\n\n"; break;}
            default: {cout << "Invalid choice. Please try again.\n\n";}
        }
    } while (choice != 0);
    return 0;
}