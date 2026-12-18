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
string currentUser; // variable to store the username of the currently logged-in user

// header printer
void printHeading(string title) {
    cout << "=============================================================\n";
    cout << "  " << title << endl;
    cout << "=============================================================\n";
}

//convert input to lower case
string toLower(string s) {
    for (unsigned int i = 0; i < s.length(); i++) {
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

// booking file fields: id, username, bus, destination, seat, class, departure, fare, status
void bookTicket() {
    string username, bus, destination, seat, type, departure, status;
    int id, fare;
    ifstream inFile(BOOKING_FILE);
    int nextId = 1;
    while (inFile >> id >> username >> bus >> destination >> seat >> type >> departure >> fare >> status)
        if (id >= nextId) nextId = id + 1;
    inFile.close();

    cout << "Choose a destination:\n1. Islamabad\n2. Rawalpindi\n3. Abbottabad\n4. Peshawar\n5. Hasan Abdal\n";
    int destinationChoice;
    choiceInput(destinationChoice);
    switch (destinationChoice) {
        case 1: destination = "Islamabad"; fare = ISLAMABAD; break;
        case 2: destination = "Rawalpindi"; fare = RAWALPINDI; break;
        case 3: destination = "Abbottabad"; fare = ABBOTTABAD; break;
        case 4: destination = "Peshawar"; fare = PESHAWAR; break;
        case 5: destination = "HasanAbdal"; fare = HASANABDAL; break;
        default: cout << "Invalid destination.\n"; return;
    }

    cout << "Choose bus type:\n1. Economy (Rs " << ECONOMY << ")\n2. Executive (Rs " << EXECUTIVE << ")\n3. Business (Rs " << BUSINESS << ")\n";
    int typeChoice;
    choiceInput(typeChoice);
    if (typeChoice == 1) { type = "Economy"; fare += ECONOMY; }
    else if (typeChoice == 2) { type = "Executive"; fare += EXECUTIVE; }
    else if (typeChoice == 3) { type = "Business"; fare += BUSINESS; }
    else { cout << "Invalid bus type.\n"; return; }

    cout << "Choose departure:\n1. 08:00\n2. 13:00\n3. 18:00\n";
    int timeChoice;
    choiceInput(timeChoice);
    if (timeChoice == 1) departure = "08:00";
    else if (timeChoice == 2) departure = "13:00";
    else if (timeChoice == 3) departure = "18:00";
    else { cout << "Invalid departure time.\n"; return; }

    cout << "Enter seat number (1-" << BUS_CAPACITY << "): ";
    cin >> seat;
    if (seat.size() == 0) { cout << "Invalid seat.\n"; return; }
    for (unsigned int i = 0; i < seat.size(); i++) {
        if (seat[i] < '0' || seat[i] > '9') { cout << "Invalid seat.\n"; return; }
    }
    int seatNumber = 0;
    for (unsigned int i = 0; i < seat.size(); i++) seatNumber = seatNumber * 10 + seat[i] - '0';
    if (seatNumber < 1 || seatNumber > BUS_CAPACITY) { cout << "Invalid seat.\n"; return; }
    string selectedSeat = to_string(seatNumber);

    string selectedDeparture = departure;
    ifstream bookings(BOOKING_FILE);
    while (bookings >> id >> username >> bus >> destination >> seat >> type >> departure >> fare >> status) {
        if (status == "Confirmed" && seat == selectedSeat && bus == "Bus1" && departure == selectedDeparture) {
            cout << "That seat is already booked.\n";
            bookings.close();
            return;
        }
    }
    bookings.close();
    ofstream outFile(BOOKING_FILE, ios::app);
    if (!outFile) { cout << "Could not save booking.\n"; return; }
    outFile << nextId << " " << currentUser << " Bus1 " << destination << " " << seatNumber << " "
            << type << " " << departure << " " << fare << " Confirmed\n";
    cout << "Ticket booked. Booking ID: " << nextId << ". Fare: Rs " << fare << "\n";
}

void viewBookings() {
    ifstream inFile(BOOKING_FILE);
    int id, fare, count = 0;
    string username, bus, destination, seat, type, departure, status;
    cout << "\nID  Bus  Destination  Seat  Class  Departure  Fare  Status\n";
    while (inFile >> id >> username >> bus >> destination >> seat >> type >> departure >> fare >> status) {
        if (username == currentUser) {
            cout << id << "   " << bus << "  " << destination << "  " << seat << "  " << type
                 << "  " << departure << "  Rs " << fare << "  " << status << "\n";
            count++;
        }
    }
    if (count == 0) cout << "No bookings found.\n";
}

void cancelBooking() {
    int wanted;
    cout << "Enter booking ID to cancel: ";
    cin >> wanted;
    ifstream inFile(BOOKING_FILE);
    ofstream temp("bookings_temp.txt");
    int id, fare, found = 0;
    string username, bus, destination, seat, type, departure, status;
    while (inFile >> id >> username >> bus >> destination >> seat >> type >> departure >> fare >> status) {
        if (id == wanted && (currentUser == "admin" || username == currentUser) && status == "Confirmed") {
            status = "Cancelled";
            found = 1;
        }
        temp << id << " " << username << " " << bus << " " << destination << " " << seat << " "
             << type << " " << departure << " " << fare << " " << status << "\n";
    }
    inFile.close();
    temp.close();
    ifstream check("bookings_temp.txt");
    ofstream outFile(BOOKING_FILE);
    while (check >> id >> username >> bus >> destination >> seat >> type >> departure >> fare >> status)
        outFile << id << " " << username << " " << bus << " " << destination << " " << seat << " "
                << type << " " << departure << " " << fare << " " << status << "\n";
    check.close();
    outFile.close();
    remove("bookings_temp.txt");
    if (found) cout << "Booking cancelled.\n";
    else cout << "Confirmed booking not found.\n";
}

void cancelBus() {
    cout << "Enter bus number to cancel (Bus1): ";
    string busToCancel;
    cin >> busToCancel;
    if (busToCancel != "Bus1") { cout << "Bus not found.\n"; return; }
    ifstream inFile(BOOKING_FILE);
    ofstream temp("bookings_temp.txt");
    int id, fare;
    string username, bus, destination, seat, type, departure, status;
    int count = 0;
    while (inFile >> id >> username >> bus >> destination >> seat >> type >> departure >> fare >> status) {
        if (bus == busToCancel && status == "Confirmed") { status = "Cancelled"; count++; }
        temp << id << " " << username << " " << bus << " " << destination << " " << seat << " "
             << type << " " << departure << " " << fare << " " << status << "\n";
    }
    inFile.close(); temp.close();
    ifstream check("bookings_temp.txt");
    ofstream outFile(BOOKING_FILE);
    while (check >> id >> username >> bus >> destination >> seat >> type >> departure >> fare >> status)
        outFile << id << " " << username << " " << bus << " " << destination << " " << seat << " "
                << type << " " << departure << " " << fare << " " << status << "\n";
    check.close(); outFile.close(); remove("bookings_temp.txt");
    cout << count << " booking(s) cancelled for " << busToCancel << ".\n";
}

void viewUsers() {
    ifstream inFile(USERS_FILE);
    string name, username, password;
    cout << "\nName  Username\n";
    while (inFile >> name >> username >> password) cout << name << "  " << username << "\n";
}

void registerUser() {
    ifstream check(USERS_FILE);
    if (!check) {
        ofstream create(USERS_FILE);
        create << "Admin admin admin123\n";
    }
    check.close();
    string newname, newusername, newpassword, name, username, password;
    while (true) {
        cout << "Enter Your Username (this will be used to log in): ";
        cin >> newusername;
        newusername = toLower(newusername);
        bool exists = false;
        ifstream inFile(USERS_FILE);
        while (inFile >> name >> username >> password)
            if (username == newusername) exists = true;
        inFile.close();
        if (!exists) break;
        cout << "Username already exists. Please try again.\n";
    }
    cout << "Enter Your Password: ";
    cin >> newpassword;
    cout << "Enter Your Name: ";
    cin >> newname;

    ofstream outFile(USERS_FILE, ios::app); // now open the file in append mode to add new user data, it automatically puts to pointer to the last line of the file.
    if (!outFile) {
        cout << "Error opening file for writing.\n";
        return;
    }
    outFile << newname << " " << newusername << " " << newpassword << "\n"; // add the new data to file separated by spaces
    outFile.close();
}

void recoverPassword() {
    string wanted, name, username, password;
    cout << "Enter your username: ";
    cin >> wanted;
    wanted = toLower(wanted);
    ifstream inFile(USERS_FILE);
    ofstream temp("users_temp.txt");
    bool found = false;
    while (inFile >> name >> username >> password) {
        if (username == wanted) {
            cout << "Enter a new password: ";
            cin >> password;
            found = true;
        }
        temp << name << " " << username << " " << password << "\n";
    }
    inFile.close(); temp.close();
    if (!found) { remove("users_temp.txt"); cout << "Username not found.\n"; return; }
    ifstream check("users_temp.txt");
    ofstream outFile(USERS_FILE);
    while (check >> name >> username >> password) outFile << name << " " << username << " " << password << "\n";
    check.close(); outFile.close(); remove("users_temp.txt");
    cout << "Password updated.\n";
}


// passenger Menu
void PassengerMenu() {
    printHeading("Passenger Menu");
    int choice;
    do {
        cout << "\n1. Book Ticket\n2. View Bookings\n3. Cancel Booking\n0. Logout\n";
        choiceInput(choice);
        switch (choice) {
            case 1: {bookTicket(); break;}
            case 2: {viewBookings(); break;}
            case 3: {cancelBooking(); break;}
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
            case 1: {viewUsers(); break;}
            case 2: {cancelBooking(); break;}
            case 3: {cancelBus(); break;}
            case 0: {cout << "Logging out...\n\n"; break;}
            default: {cout << "Invalid choice. Please try again.\n\n";}
        }
    } while (choice != 0);
}

void login(){
    ifstream checkFile(USERS_FILE); // check if the user file exists, default in ios::in mode
    if (!checkFile) { // if the file does not exist do following...
        ofstream createFile(USERS_FILE); // ...create the file, default mode ios::trunc
        createFile << "Admin admin admin123\n"; // ...add admin credentials to the first line of the file
        createFile.close(); // ...close the file.
    }
    checkFile.close(); // close the file 

    ifstream userFile(USERS_FILE); // opens the user file to read user data, default in ios::in mode
    string name, username, password; // variables to store data read from each line in the file
        int lineNumber = 0; // variable to keep track of the line number in the file

    string inpUsername, inpPassword;
    cout << "Enter Your Username: ";
    cin >> inpUsername;
    cout << "Enter Your Password: ";
    cin >> inpPassword;

    while (userFile >> name >> username >> password) { // reads each line of the file and stores the data in the variables, works like cin
        lineNumber++; // increment line number for each user read
        if (username == inpUsername && password == inpPassword) {
            cout << "Login successful! Welcome, " << name << ".\n\n";
            currentUser = username; // store the username of the currently logged-in user
            if (lineNumber == 1) { // if line number is 1, it means the user is admin
                adminMenu();
            } else { // otherwise, the user is a passenger
                PassengerMenu();
            }
            userFile.close(); // closes the file after reading the data
            return; // exit the function after successful login
        }
    }

    userFile.close(); // closes the file after reading the data
    cout << "Invalid username or password.\n\n";

    cout << "1. Try Again\n2. Register\n3. Recover Password\n0. Exit\n";
    int choice;
    choiceInput(choice);
    switch (choice) {
        case 1: {login(); break;}
        case 2: {registerUser(); break;}
        case 3: {recoverPassword(); break;}
        case 0: {cout << "Exiting program...\n\n"; break;}
        default: {cout << "Invalid choice. Please try again.\n\n";}
    }
}


// main program
int main() {
    printHeading("Bus Ticket Reservation System");
    cout << "\n1. Login\n2. Register\n3. Recover Password\n0. Exit\n"; 
    int choice = -1;
    do {
        choiceInput(choice);
        switch (choice) {
            case 1: {login(); break;}
            case 2: {registerUser(); break;}
            case 3: {recoverPassword(); break;}
            case 0: {cout << "Exiting program...\n\n"; break;}
            default: {cout << "Invalid choice. Please try again.\n\n";}
        }
    } while (choice != 0);
    return 0;
}
