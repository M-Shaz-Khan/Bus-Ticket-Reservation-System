#include <iostream> 
#include <fstream> // file stream for file handling
#include <sstream> // stringstream, used to split a line of a file into words
#include <string>
#include <limits> // for numeric limits used in choiceInput function
#include <cstdio> // for remove() and rename() used on the temp files
#include <cctype> // for tolower()
#include <ctime> // for the current time, used in the cancellation refund
using namespace std;

// without comments, I was lost the first time i opened the project after a few days of gap between prior coding session
// I wont make the same mistake again, it also makes searching data with naked eye easier...
// ...even if it is obvious from reading the code. I also make comments longer, hehe-heh :P

// constants for the Bus No. of Seats, Types & Capacity

const int ROWS = 10;  //we set the number of rows in the bus seating grid
const int COLS = 4;  //we set the number of seats in each row (A, B, C, D)
const int BUS_CAPACITY = ROWS * COLS;  //total seats in the bus, rows multiplied by columns
const int ECONOMY = 1000;  //extra fare added for each bus class
const int EXECUTIVE = 2000;
const int BUSINESS = 3000;
// Fixed Fare rates for cities in Rupees
const int ISLAMABAD = 500;  //base fare of each destination in rupees
const int RAWALPINDI = 550;
const int ABBOTTABAD = 750;
const int PESHAWAR = 600;
const int HASANABDAL = 250;
const string DESTINATIONS[5] = {"Islamabad", "Rawalpindi", "Abbottabad", "Peshawar", "Hasan_Abdal"};  //we store the destination names in a 1D array, Hasan_Abdal has an underscore so it can be saved in the file as one word
const int DESTINATION_FARES[5] = {ISLAMABAD, RAWALPINDI, ABBOTTABAD, PESHAWAR, HASANABDAL};  //the fares are stored in the same order as the destinations array so index i matches in both
// constants for file names
const string USERS_FILE = "users.txt";  //names of the three files the program uses to save data
const string BOOKING_FILE = "bookings.txt";
const string TRANSACTION_FILE = "transactions.txt";

string currentUser; // variable to store the username of the currently logged-in user  //global variable that stores the username of whoever is logged in right now

void printHeading(const string& title) {  //we define the function printHeading, it returns nothing and takes the title as a reference so it is not copied
    cout << "=============================================================\n";
    cout << "  " << title << "\n";
    cout << "=============================================================\n";
}

string toLower(string value) {  //we define the function toLower, it takes a string by value (a copy) and returns it in small letters
    for (unsigned int i = 0; i < value.length(); i++)
        value[i] = (char)tolower((unsigned char)value[i]);  //we change each character to lower case one by one
    return value;
}

string nameForFile(string name) {  //we define the function nameForFile, it replaces spaces with underscores so the name is saved as one word in the file
    for (unsigned int i = 0; i < name.length(); i++)
        if (name[i] == ' ') name[i] = '_';
    return name;
}

string nameForScreen(string name) {  //we define the function nameForScreen, it does the opposite and puts the spaces back for displaying
    for (unsigned int i = 0; i < name.length(); i++)
        if (name[i] == '_') name[i] = ' ';
    return name;
}

void choiceInput(int& choice) {  //we define the function choiceInput, it takes choice by reference so the value entered here changes the variable of the caller
    while (true) {  //loop keeps running until we return from inside it
        cout << "Enter your choice: ";
        if (cin >> choice) {  //if the user entered a number then it is valid
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }
        cin.clear();  //if the user typed letters we clear the error and throw away the wrong input
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "\nInvalid input. Please enter a number.\n\n";
    }
}

bool readUser(const string& wanted, string& name, string& username, string& password,  //we define the function readUser, it searches users.txt for a username and gives back its details through reference parameters, returns true if found
              int& balance, string& recoveryName) {
    ifstream file(USERS_FILE);  //we open the users file for reading
    string line;
    while (getline(file, line)) {  //we read the file one line at a time
        stringstream row(line);  //stringstream lets us split the line into separate words
        string savedName, savedUsername, savedPassword, savedRecovery;
        int savedBalance = 0;
        if (row >> savedName >> savedUsername >> savedPassword) {
            // Old user files have only three fields, so the wallet starts at zero.
            if (!(row >> savedBalance)) savedBalance = 0;
            if (!(row >> savedRecovery)) savedRecovery = savedName;
            if (savedUsername == wanted) {  //if this line belongs to the username we are looking for, we copy its data out
                name = savedName;
                username = savedUsername;
                password = savedPassword;
                balance = savedBalance;
                recoveryName = savedRecovery;
                return true;
            }
        }
    }
    return false;
}

// rename() fails if the old file still exists, so delete it first
bool replaceFile(const string& tempName, const string& realName) {  //we define the function replaceFile, it deletes the old file and renames the temp file to take its place
    remove(realName.c_str());
    return rename(tempName.c_str(), realName.c_str()) == 0;
}

bool saveWallet(const string& wanted, int newBalance) {  //we define the function saveWallet, it changes the balance of one user by copying every line to a temp file and then replacing users.txt
    ifstream inFile(USERS_FILE);
    ofstream temp("users_temp.txt");  //temp file where the updated lines are written
    string line;
    bool updated = false;
    while (getline(inFile, line)) {
        stringstream row(line);
        string name, username, password, recoveryName;
        int balance = 0;
        if (row >> name >> username >> password) {
            if (!(row >> balance)) balance = 0;
            if (!(row >> recoveryName)) recoveryName = name;
            if (username == wanted) {
                balance = newBalance;  //only for the wanted user we change the balance
                updated = true;
            }
            temp << name << " " << username << " " << password << " " << balance  //we write the user back to the temp file in the same format
                 << " " << recoveryName << "\n";
        } else {
            temp << line << "\n";
        }
    }
    inFile.close();
    temp.close();
    if (!updated) {  //if the username was not found nothing was changed so we delete the temp file
        remove("users_temp.txt");
        return false;
    }
    if (!replaceFile("users_temp.txt", USERS_FILE)) return false;
    return true;
}

int walletBalance(const string& wanted) {  //we define the function walletBalance, it returns the wallet balance of a user using readUser
    string name, username, password, recoveryName;
    int balance = 0;
    readUser(wanted, name, username, password, balance, recoveryName);
    return balance;
}

bool isAdmin(const string& wanted) {  //we define the function isAdmin, it returns true if the username is the admin
    if (wanted == "admin") return true;  //the default account named admin is always the administrator
    // Older versions treated the first account in the file as the administrator.
    ifstream file(USERS_FILE);
    string firstName, firstUsername, firstPassword;
    if (file >> firstName >> firstUsername >> firstPassword)
        return wanted == firstUsername;
    return false;
}

void createDefaultAdmin() {  //we define the function createDefaultAdmin, it makes users.txt with the default admin account when the program is run for the first time
    ifstream check(USERS_FILE);
    if (check) return;  //if the file already opens then it exists and we have nothing to do
    check.close();
    ofstream file(USERS_FILE);
    if (file) {
        file << "Admin admin admin123 0 Admin\n";  //the admin line is name, username, password, balance and recovery word
        cout << "\nFirst time running the program, so users.txt was created.\n";  //we tell the user that the file was created and show the admin login because the program did not mention it before
        cout << "A default admin account was made automatically:\n";
        cout << "  Username: admin\n  Password: admin123\n";
        cout << "Log in with it to open the Admin Menu. Everyone who registers after this is a passenger.\n\n";
    }
}

// makes an empty file if it is not there yet (first run)
void createFileIfMissing(const string& fileName) {  //we define the function createFileIfMissing, it takes the file name as a reference and creates an empty file if it is not there
    ifstream check(fileName);
    if (check) return;  //if the file already opens then it exists and we have nothing to do
    ofstream file(fileName);
}

void saveTransaction(const string& username, const string& kind, int amount,  //we define the function saveTransaction, it adds one line to transactions.txt for every deposit, ticket payment and refund
                     const string& status, int balance) {
    ofstream file(TRANSACTION_FILE, ios::app);  //ios::app adds the new line at the end without deleting the old ones
    if (file) file << username << " " << kind << " " << amount << " " << status << " " << balance << "\n";
}

int cancellationRefund(const string& departure, int fare) {  //we define the function cancellationRefund, it returns the full fare if there are 5 or more hours left, otherwise 0
    // Each booking is for the next occurrence of its daily departure time.
    time_t now = time(NULL);  //we get the current time from the system
    tm* localTime = localtime(&now);
    int currentMinutes = localTime->tm_hour * 60 + localTime->tm_min;  //we convert the current time into minutes since midnight
    int departureHour = (departure[0] - '0') * 10 + departure[1] - '0';  //we read the hour and minute from the text like 08:00 by subtracting the character '0' from each digit
    int departureMinute = (departure[3] - '0') * 10 + departure[4] - '0';
    int minutesUntilDeparture = departureHour * 60 + departureMinute - currentMinutes;
    if (minutesUntilDeparture < 0) minutesUntilDeparture += 24 * 60;  //if the departure time has passed today then the next one is tomorrow, so we add 24 hours
    if (minutesUntilDeparture >= 5 * 60) return fare;  //5 hours or more before departure gives the full refund
    return 0;
}

void updateSeat(int* seat, int value) {  //we define the function updateSeat, it takes a pointer to one seat of the array and changes its value
    *seat = value;  //the * gives us the actual seat so we can change it
}

// This function uses a two-dimensional array to show occupied and free seats.
void displaySeats(int seatMap[][COLS]) {  //we pass the 2D array to the function, only the number of columns is needed in the parameter
    cout << "\nBus seating grid (XX means booked):\n";
    cout << "        A   B   C   D\n";
    for (int r = 0; r < ROWS; r++) {
        cout << "Row " << r + 1 << (r + 1 < 10 ? "  " : " ");  //we print the row label, the extra space keeps row 10 in line with the others
        for (int c = 0; c < COLS; c++) {
            int seatNumber = r * COLS + c + 1;
            if (seatMap[r][c] == 1) cout << " XX ";  //1 means the seat is booked so we show XX, otherwise we show its number
            else {
                if (seatNumber < 10) cout << " 0" << seatNumber << " ";
                else cout << " " << seatNumber << " ";
            }
        }
        cout << "\n";
    }
}

// Recursively count open seats in the 2D seat grid.
int countFreeSeats(int seatMap[][COLS], int index) {  //we define the function countFreeSeats, it is recursive, it calls itself for the next seat until all 40 seats are checked
    if (index == BUS_CAPACITY) return 0;  //base case, when we have checked every seat we stop
    int row = index / COLS;  //we convert the single index into a row and a column of the 2D array
    int col = index % COLS;
    int freeHere = (seatMap[row][col] == 0) ? 1 : 0;
    return freeHere + countFreeSeats(seatMap, index + 1);  //we add this seat to the count of the remaining seats
}

void fillSeatMap(int seatMap[][COLS], const string& wantedDeparture) {  //we define the function fillSeatMap, it marks the seats already booked for the chosen departure by reading bookings.txt
    for (int r = 0; r < ROWS; r++)
        for (int c = 0; c < COLS; c++) seatMap[r][c] = 0;  //first we make all the seats free

    ifstream file(BOOKING_FILE);
    int id, fare;
    string username, bus, destination, seat, type, departure, status;
    while (file >> id >> username >> bus >> destination >> seat >> type >> departure >> fare >> status) {
        if (bus == "Bus1" && departure == wantedDeparture && status == "Confirmed") {  //only confirmed bookings of this departure block a seat, cancelled ones are free again
            int number = 0;
            stringstream seatText(seat);
            seatText >> number;
            if (number >= 1 && number <= BUS_CAPACITY) {
                int row = (number - 1) / COLS;
                int col = (number - 1) % COLS;
                updateSeat(&seatMap[row][col], 1);  //we send the address of the seat to updateSeat so it is marked as booked
            }
        }
    }
}

int seatInput() {  //we define the function seatInput, it keeps asking until the user enters a seat from 1 to 40
    int seat;
    while (true) {
        cout << "Choose a seat number (1-" << BUS_CAPACITY << "): ";
        if (cin >> seat) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            if (seat >= 1 && seat <= BUS_CAPACITY) return seat;
        } else {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        cout << "Invalid seat number. Please choose a seat from 1 to " << BUS_CAPACITY << ".\n\n";
    }
}

void bookTicket() {  //we define the function bookTicket, it takes the destination, class, departure and seat from the user, takes the payment from the wallet and saves the booking
    string username, bus, destination, seatText, type, departure, status;
    int id, fare = 0;
    ifstream oldBookings(BOOKING_FILE);
    int nextId = 1;
    while (oldBookings >> id >> username >> bus >> destination >> seatText >> type >> departure >> fare >> status)  //we read all the old bookings to find the highest id so the new booking gets the next id
        if (id >= nextId) nextId = id + 1;
    oldBookings.close();

    cout << "\nChoose a destination:\n";
    for (int i = 0; i < 5; i++) cout << i + 1 << ". " << nameForScreen(DESTINATIONS[i]) << "\n";
    int choice;
    choiceInput(choice);
    if (choice < 1 || choice > 5) {
        cout << "\nInvalid destination. Please choose 1 to 5.\n\n";
        return;
    }
    destination = DESTINATIONS[choice - 1];
    fare = DESTINATION_FARES[choice - 1];  //fare starts with the destination fare, the class fare is added next

    cout << "\nChoose bus type:\n1. Economy (Rs " << ECONOMY << ")\n2. Executive (Rs " << EXECUTIVE
         << ")\n3. Business (Rs " << BUSINESS << ")\n";
    choiceInput(choice);
    if (choice == 1) { type = "Economy"; fare += ECONOMY; }  //we add the fare of the chosen bus class
    else if (choice == 2) { type = "Executive"; fare += EXECUTIVE; }
    else if (choice == 3) { type = "Business"; fare += BUSINESS; }
    else { cout << "\nInvalid bus type. Please choose 1 to 3.\n\n"; return; }

    cout << "\nChoose departure:\n1. 08:00\n2. 13:00\n3. 18:00\n";
    choiceInput(choice);
    if (choice == 1) departure = "08:00";  //we set the departure time according to the choice
    else if (choice == 2) departure = "13:00";
    else if (choice == 3) departure = "18:00";
    else { cout << "\nInvalid departure time. Please choose 1 to 3.\n\n"; return; }

    int seatMap[ROWS][COLS];  //2D array that stores which seats are booked (1) and free (0)
    fillSeatMap(seatMap, departure);
    displaySeats(seatMap);
    cout << "Open seats: " << countFreeSeats(seatMap, 0) << " / " << BUS_CAPACITY << "\n";
    int seatNumber = seatInput();  //we convert the seat number into a row and column to check it in the array
    int row = (seatNumber - 1) / COLS;
    int col = (seatNumber - 1) % COLS;
    if (seatMap[row][col] == 1) {  //if the seat is already booked the user has to book again with another seat
        cout << "\nThat seat is already booked for this departure. Please choose another seat.\n\n";
        return;
    }

    int balance = walletBalance(currentUser);  //we get the wallet balance of the logged in user
    cout << "\nTicket fare: Rs " << fare << "\nWallet balance: Rs " << balance << "\n";
    if (balance < fare) {  //if the wallet does not have enough money the payment fails and it is saved in transactions as FAILED
        cout << "Payment failed: your wallet does not have enough funds.\n";
        cout << "Please add Rs " << fare - balance << " or more and try again.\n\n";
        saveTransaction(currentUser, "TICKET", fare, "FAILED", balance);
        return;
    }

    if (!saveWallet(currentUser, balance - fare)) {  //we take the fare out of the wallet, if this fails no ticket is booked
        cout << "\nPayment failed: could not update your wallet. No ticket was booked.\n\n";
        saveTransaction(currentUser, "TICKET", fare, "FAILED", balance);
        return;
    }
    ofstream outFile(BOOKING_FILE, ios::app);  //we open the booking file to add the new booking at the end
    if (!outFile) {
        saveWallet(currentUser, balance);
        cout << "\nPayment failed: could not open the booking file. Your wallet was not charged.\n\n";
        saveTransaction(currentUser, "TICKET", fare, "FAILED", balance);
        return;
    }
    outFile << nextId << " " << currentUser << " Bus1 " << destination << " " << seatNumber << " "  //we save the booking in the file, one booking per line
            << type << " " << departure << " " << fare << " Confirmed\n";
    outFile.close();
    if (!outFile) {
        saveWallet(currentUser, balance);
        cout << "\nPayment failed while saving the ticket. Your wallet was restored.\n\n";
        saveTransaction(currentUser, "TICKET", fare, "FAILED", balance);
        return;
    }
    saveTransaction(currentUser, "TICKET", fare, "SUCCESS", balance - fare);  //payment was successful so we save it in transactions
    cout << "\nPayment successful. Ticket booked.\n";
    cout << "Booking ID: " << nextId << " | Fare: Rs " << fare
         << " | New wallet balance: Rs " << balance - fare << "\n\n";
}

void viewBookings() {  //we define the function viewBookings, it shows only the bookings of the logged in user
    ifstream file(BOOKING_FILE);
    int id, fare, count = 0;
    string username, bus, destination, seat, type, departure, status;
    cout << "\nYour bookings:\n";
    cout << "ID  Bus  Destination  Seat  Class  Departure  Fare  Status\n";
    while (file >> id >> username >> bus >> destination >> seat >> type >> departure >> fare >> status) {
        if (username == currentUser) {  //other users bookings are skipped so passengers cannot see each other
            cout << id << "   " << bus << "  " << nameForScreen(destination) << "  " << seat << "  " << type
                 << "  " << departure << "  Rs " << fare << "  " << status << "\n";
            count++;
        }
    }
    if (count == 0) cout << "No bookings found.\n";  //if the counter is still 0 the user has no bookings
    cout << "\n";
}

void walletMenu() {  //we define the function walletMenu, it shows the balance and lets the user add funds
    int balance = walletBalance(currentUser);  //we get the wallet balance of the logged in user
    cout << "\nWallet balance: Rs " << balance << "\n";
    cout << "1. Add funds\n0. Back\n";
    int choice;
    choiceInput(choice);
    if (choice == 0) return;
    if (choice != 1) { cout << "\nInvalid wallet choice.\n\n"; return; }  //any choice other than 0 and 1 is invalid

    int amount;
    while (true) {
        cout << "\nAmount to add (in rupees): ";
        if (cin >> amount) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            if (amount > 0) break;  //only an amount greater than zero is accepted, then we leave the loop
        } else {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        cout << "Please enter an amount greater than zero.\n";
    }
    if (saveWallet(currentUser, balance + amount)) {  //we add the amount to the wallet and save the deposit in transactions
        saveTransaction(currentUser, "DEPOSIT", amount, "SUCCESS", balance + amount);
        cout << "\nFunds added. New wallet balance: Rs " << balance + amount << "\n\n";
    } else {
        saveTransaction(currentUser, "DEPOSIT", amount, "FAILED", balance);
        cout << "\nTransaction failed. Your wallet was not changed.\n\n";
    }
}

bool updateBookingStatus(int wanted, bool allForBus, const string& busWanted) {  //we define the function updateBookingStatus, it cancels one booking by id or all bookings of a bus, and refunds the wallet if the policy allows
    ifstream inFile(BOOKING_FILE);
    ofstream temp("bookings_temp.txt");  //we copy every booking to a temp file and change the status of the cancelled ones
    if (!inFile || !temp) {
        cout << "Could not open the booking file.\n\n";
        return false;
    }
    int id, fare;
    string username, bus, destination, seat, type, departure, status;
    bool found = false;
    while (inFile >> id >> username >> bus >> destination >> seat >> type >> departure >> fare >> status) {
        bool isOwner = (username == currentUser || currentUser == "admin");  //a passenger can cancel only their own booking, the admin can cancel any
        bool match = (allForBus && bus == busWanted) || (!allForBus && id == wanted);  //match is true if this is the booking id we want or any booking of the bus we want
        if (match && isOwner && status == "Confirmed") {  //only confirmed bookings can be cancelled
            status = "Cancelled";
            int refund = cancellationRefund(departure, fare);  //we check how much money should be given back
            int balance = walletBalance(username);
            if (refund == 0 || saveWallet(username, balance + refund)) {  //we add the refund to the wallet of the booking owner
                saveTransaction(username, "REFUND", refund, "SUCCESS", balance + refund);
                cout << "Booking " << id << " cancelled. Rs " << refund << " refunded to " << username;
                if (refund == 0) cout << " (cancellation was less than 5 hours before departure)";
                cout << ".\n";
                found = true;
            } else {
                status = "Confirmed";  //if the refund failed then the ticket stays confirmed
                saveTransaction(username, "REFUND", refund, "FAILED", balance);
                cout << "Refund failed for booking " << id << ". The ticket remains confirmed.\n";
            }
        }
        temp << id << " " << username << " " << bus << " " << destination << " " << seat << " "  //we write the booking line to the temp file with its status
             << type << " " << departure << " " << fare << " " << status << "\n";
    }
    inFile.close();
    temp.close();
    if (!replaceFile("bookings_temp.txt", BOOKING_FILE)) {  //the temp file takes the place of bookings.txt
        cout << "Could not update the booking file.\n\n";
        return false;
    }
    return found;
}

void cancelBooking() {  //we define the function cancelBooking, it asks for the booking id and sends it to updateBookingStatus
    cout << "\nEnter booking ID to cancel (0 to go back): ";
    int id;
    if (!(cin >> id)) {  //if the user typed letters instead of a number we show an error
        cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "\nInvalid booking ID. Please enter a number.\n\n";
        return;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    if (id == 0) return;  //0 means go back
    if (!updateBookingStatus(id, false, "")) cout << "\nConfirmed booking not found for this account.\n\n";
    else cout << "\n";
}

void cancelBus() {  //we define the function cancelBus (admin only), it cancels all confirmed bookings of the bus
    cout << "\nEnter bus number to cancel (Bus1): ";
    string bus;
    cin >> bus;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    if (bus != "Bus1") { cout << "\nBus not found.\n\n"; return; }  //Bus1 is the only bus in the system
    if (!updateBookingStatus(0, true, bus)) cout << "\nNo confirmed bookings were cancelled.\n\n";
    else cout << "\n";
}

void viewUsers() {  //we define the function viewUsers (admin only), it prints the name and username of every user but not the passwords
    ifstream file(USERS_FILE);
    string line;
    cout << "\nName                 Username\n";
    cout << "--------------------------------\n";
    while (getline(file, line)) {
        string name, username, password;
        stringstream row(line);
        if (!(row >> name >> username >> password)) continue;  //lines that do not have the user data are skipped
        cout << nameForScreen(name) << "  " << username << "\n";
    }
    cout << "\n";
}

void registerUser() {  //we define the function registerUser, it takes the new username, password, name and recovery word and saves the user in users.txt
    string newName, newUsername, newPassword, recoveryAnswer;
    cout << "\nEnter your username (used to log in): ";
    cin >> newUsername;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    newUsername = toLower(newUsername);  //usernames are saved in small letters so login is not case sensitive

    string name, username, password, recoveryName;
    int balance;
    if (readUser(newUsername, name, username, password, balance, recoveryName)) {  //if the username is already in the file then it cannot be used again
        cout << "\nThat username is already registered. Please log in or choose another username.\n\n";
        return;
    }
    cout << "Enter your password: ";
    cin >> newPassword;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter your full name: ";
    getline(cin, newName);  //getline is used for the name because it can have spaces
    if (newName.empty()) {  //the name cannot be empty
        cout << "\nYour name cannot be empty. Registration was not completed.\n\n";
        return;
    }
    cout << "Enter a recovery word (one word you can remember): ";
    cin >> recoveryAnswer;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    string savedName = nameForFile(newName);  //spaces in the name are changed to underscores before saving
    ofstream file(USERS_FILE, ios::app);
    if (!file) {
        cout << "\nRegistration failed: could not save the user file.\n\n";
        return;
    }
    file << savedName << " " << newUsername << " " << newPassword << " 0 "  //new users start with a wallet balance of 0
         << toLower(recoveryAnswer) << "\n";
    file.close();
    cout << "\nRegistration successful. You can now log in with username '" << newUsername << "'.\n\n";
}

void recoverPassword() {  //we define the function recoverPassword, it lets the user set a new password if they enter the right recovery word
    string wanted, name, username, password, recoveryName, enteredAnswer;
    int balance;
    cout << "\nPassword recovery\n";
    cout << "Enter your username: ";
    cin >> wanted;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    wanted = toLower(wanted);
    if (!readUser(wanted, name, username, password, balance, recoveryName)) {  //if the username does not exist we stop here
        cout << "\nNo account was found with that username. Check the spelling and try again.\n\n";
        return;
    }
    cout << "Enter your recovery word: ";
    cin >> enteredAnswer;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    if (toLower(enteredAnswer) != toLower(recoveryName)) {  //the recovery word is checked in small letters so the case does not matter
        cout << "\nThe recovery word did not match. Your password was not changed.\n\n";
        return;
    }
    cout << "Enter your new password: ";
    cin >> password;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    ifstream inFile(USERS_FILE);
    ofstream temp("users_temp.txt");  //temp file where the updated lines are written
    string line;
    while (getline(inFile, line)) {
        string oldName, oldUsername, oldPassword, oldRecovery;
        int oldBalance = 0;
        stringstream row(line);
        if (row >> oldName >> oldUsername >> oldPassword) {
            if (!(row >> oldBalance)) oldBalance = 0;
            if (!(row >> oldRecovery)) oldRecovery = oldName;
            if (oldUsername == wanted) oldPassword = password;  //only the password of this user is changed
            temp << oldName << " " << oldUsername << " " << oldPassword << " "
                 << oldBalance << " " << oldRecovery << "\n";
        }
    }
    inFile.close(); temp.close();
    if (replaceFile("users_temp.txt", USERS_FILE))
        cout << "\nPassword updated. You can now log in with your new password.\n\n";
    else
        cout << "\nPassword recovery failed while saving the user file.\n\n";
}

void PassengerMenu() {  //we define the function PassengerMenu, it shows the passenger options in a loop until the user logs out
    int choice;
    do {
        printHeading("Passenger Menu");
        cout << "\n1. Book Ticket\n2. View Bookings\n3. Cancel Booking\n4. Wallet\n0. Logout\n";
        choiceInput(choice);
        switch (choice) {  //switch calls the function for the option chosen
            case 1: bookTicket(); break;
            case 2: viewBookings(); break;
            case 3: cancelBooking(); break;
            case 4: walletMenu(); break;
            case 0: cout << "\nLogging out...\n\n"; break;
            default: cout << "\nInvalid choice. Please choose 0 to 4.\n\n";
        }
    } while (choice != 0);  //the menu keeps showing until 0 is entered
}

void adminMenu() {  //we define the function adminMenu, it shows the admin options in a loop until the admin logs out
    int choice;
    do {
        printHeading("Admin Menu");
        cout << "\n1. View Users\n2. Cancel a Booking\n3. Cancel a Bus\n0. Logout\n";
        choiceInput(choice);
        switch (choice) {  //switch calls the function for the option chosen
            case 1: viewUsers(); break;
            case 2: cancelBooking(); break;
            case 3: cancelBus(); break;
            case 0: cout << "\nLogging out...\n\n"; break;
            default: cout << "\nInvalid choice. Please choose 0 to 3.\n\n";
        }
    } while (choice != 0);  //the menu keeps showing until 0 is entered
}

void login() {  //we define the function login, it checks the username and password and opens the admin or passenger menu
    createDefaultAdmin();

    string enteredUsername, enteredPassword;
    cout << "\nEnter your username: ";
    cin >> enteredUsername;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    enteredUsername = toLower(enteredUsername);
    cout << "Enter your password: ";
    cin >> enteredPassword;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    string name, username, password, recoveryName;
    int balance;
    if (readUser(enteredUsername, name, username, password, balance, recoveryName) && password == enteredPassword) {
        currentUser = username;  //we save who is logged in so the other functions know the user
        cout << "\nLogin successful. Welcome, " << nameForScreen(name) << ".\n\n";
        // The first account is the default administrator account.
        if (isAdmin(currentUser)) adminMenu();  //admin gets the admin menu, everyone else gets the passenger menu
        else PassengerMenu();
        return;
    }

    cout << "\nLogin failed: the username or password was incorrect.\n\n";  //if the login fails the user can try again, register or recover the password
    cout << "1. Try again\n2. Register\n3. Recover password\n0. Return to main menu\n";
    int choice;
    choiceInput(choice);
    switch (choice) {  //switch calls the function for the option chosen
        case 1: login(); break;
        case 2: registerUser(); break;
        case 3: recoverPassword(); break;
        case 0: break;
        default: cout << "\nInvalid choice. Please choose 0 to 3.\n\n";
    }
}

int main() {  //this is our main function where the program starts, it creates the files if needed and shows the main menu
    createDefaultAdmin();
    createFileIfMissing(BOOKING_FILE);  //bookings.txt and transactions.txt are created on the first run too
    createFileIfMissing(TRANSACTION_FILE);
    int choice;
    do {
        printHeading("Bus Ticket Reservation System");
        cout << "\n1. Login\n2. Register\n3. Recover Password\n0. Exit\n";
        choiceInput(choice);
        switch (choice) {  //switch calls the function for the option chosen
            case 1: login(); break;
            case 2: registerUser(); break;
            case 3: recoverPassword(); break;
            case 0: cout << "\nExiting program...\n"; break;
            default: cout << "\nInvalid choice. Please choose 0 to 3.\n\n";
        }
    } while (choice != 0);  //the menu keeps showing until 0 is entered
    return 0;
}
