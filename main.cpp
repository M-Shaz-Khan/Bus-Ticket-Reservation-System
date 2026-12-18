#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <limits>
#include <cstdio>
#include <cctype>
#include <ctime>
using namespace std;

const int ROWS = 10;
const int COLS = 4;
const int BUS_CAPACITY = ROWS * COLS;
const int ECONOMY = 1000;
const int EXECUTIVE = 2000;
const int BUSINESS = 3000;
const int ISLAMABAD = 500;
const int RAWALPINDI = 550;
const int ABBOTTABAD = 750;
const int PESHAWAR = 600;
const int HASANABDAL = 250;
const string DESTINATIONS[5] = {"Islamabad", "Rawalpindi", "Abbottabad", "Peshawar", "Hasan_Abdal"};
const int DESTINATION_FARES[5] = {ISLAMABAD, RAWALPINDI, ABBOTTABAD, PESHAWAR, HASANABDAL};
const string USERS_FILE = "users.txt";
const string BOOKING_FILE = "bookings.txt";
const string TRANSACTION_FILE = "transactions.txt";

string currentUser;

void printHeading(const string& title) {
    cout << "=============================================================\n";
    cout << "  " << title << "\n";
    cout << "=============================================================\n";
}

string toLower(string value) {
    for (unsigned int i = 0; i < value.length(); i++)
        value[i] = (char)tolower((unsigned char)value[i]);
    return value;
}

string nameForFile(string name) {
    for (unsigned int i = 0; i < name.length(); i++)
        if (name[i] == ' ') name[i] = '_';
    return name;
}

string nameForScreen(string name) {
    for (unsigned int i = 0; i < name.length(); i++)
        if (name[i] == '_') name[i] = ' ';
    return name;
}

void choiceInput(int& choice) {
    while (true) {
        cout << "Enter your choice: ";
        if (cin >> choice) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "\nInvalid input. Please enter a number.\n\n";
    }
}

bool readUser(const string& wanted, string& name, string& username, string& password,
              int& balance, string& recoveryName) {
    ifstream file(USERS_FILE);
    string line;
    while (getline(file, line)) {
        stringstream row(line);
        string savedName, savedUsername, savedPassword, savedRecovery;
        int savedBalance = 0;
        if (row >> savedName >> savedUsername >> savedPassword) {
            // Old user files have only three fields, so the wallet starts at zero.
            if (!(row >> savedBalance)) savedBalance = 0;
            if (!(row >> savedRecovery)) savedRecovery = savedName;
            if (savedUsername == wanted) {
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

bool saveWallet(const string& wanted, int newBalance) {
    ifstream inFile(USERS_FILE);
    ofstream temp("users_temp.txt");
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
                balance = newBalance;
                updated = true;
            }
            temp << name << " " << username << " " << password << " " << balance
                 << " " << recoveryName << "\n";
        } else {
            temp << line << "\n";
        }
    }
    inFile.close();
    temp.close();
    if (!updated) {
        remove("users_temp.txt");
        return false;
    }
    if (rename("users_temp.txt", USERS_FILE.c_str()) != 0) return false;
    return true;
}

int walletBalance(const string& wanted) {
    string name, username, password, recoveryName;
    int balance = 0;
    readUser(wanted, name, username, password, balance, recoveryName);
    return balance;
}

bool isAdmin(const string& wanted) {
    if (wanted == "admin") return true;
    // Older versions treated the first account in the file as the administrator.
    ifstream file(USERS_FILE);
    string firstName, firstUsername, firstPassword;
    if (file >> firstName >> firstUsername >> firstPassword)
        return wanted == firstUsername;
    return false;
}

void createDefaultAdmin() {
    ifstream check(USERS_FILE);
    if (check) return;
    check.close();
    ofstream file(USERS_FILE);
    if (file) file << "Admin admin admin123 0 Admin\n";
}

void saveTransaction(const string& username, const string& kind, int amount,
                     const string& status, int balance) {
    ofstream file(TRANSACTION_FILE, ios::app);
    if (file) file << username << " " << kind << " " << amount << " " << status << " " << balance << "\n";
}

int cancellationRefund(const string& departure, int fare) {
    // Each booking is for the next occurrence of its daily departure time.
    time_t now = time(NULL);
    tm* localTime = localtime(&now);
    int currentMinutes = localTime->tm_hour * 60 + localTime->tm_min;
    int departureHour = (departure[0] - '0') * 10 + departure[1] - '0';
    int departureMinute = (departure[3] - '0') * 10 + departure[4] - '0';
    int minutesUntilDeparture = departureHour * 60 + departureMinute - currentMinutes;
    if (minutesUntilDeparture < 0) minutesUntilDeparture += 24 * 60;
    if (minutesUntilDeparture >= 5 * 60) return fare;
    return 0;
}

void updateSeat(int* seat, int value) {
    *seat = value;
}

// This function uses a two-dimensional array to show occupied and free seats.
void displaySeats(int seatMap[][COLS]) {
    cout << "\nBus seating grid (XX means booked):\n";
    cout << "      A   B   C   D\n";
    for (int r = 0; r < ROWS; r++) {
        cout << "Row " << r + 1 << " ";
        for (int c = 0; c < COLS; c++) {
            int seatNumber = r * COLS + c + 1;
            if (seatMap[r][c] == 1) cout << " XX ";
            else {
                if (seatNumber < 10) cout << " 0" << seatNumber << " ";
                else cout << " " << seatNumber << " ";
            }
        }
        cout << "\n";
    }
}

// Recursively count open seats in the 2D seat grid.
int countFreeSeats(int seatMap[][COLS], int index) {
    if (index == BUS_CAPACITY) return 0;
    int row = index / COLS;
    int col = index % COLS;
    int freeHere = (seatMap[row][col] == 0) ? 1 : 0;
    return freeHere + countFreeSeats(seatMap, index + 1);
}

void fillSeatMap(int seatMap[][COLS], const string& wantedDeparture) {
    for (int r = 0; r < ROWS; r++)
        for (int c = 0; c < COLS; c++) seatMap[r][c] = 0;

    ifstream file(BOOKING_FILE);
    int id, fare;
    string username, bus, destination, seat, type, departure, status;
    while (file >> id >> username >> bus >> destination >> seat >> type >> departure >> fare >> status) {
        if (bus == "Bus1" && departure == wantedDeparture && status == "Confirmed") {
            int number = 0;
            stringstream seatText(seat);
            seatText >> number;
            if (number >= 1 && number <= BUS_CAPACITY) {
                int row = (number - 1) / COLS;
                int col = (number - 1) % COLS;
                updateSeat(&seatMap[row][col], 1);
            }
        }
    }
}

int seatInput() {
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

void bookTicket() {
    string username, bus, destination, seatText, type, departure, status;
    int id, fare = 0;
    ifstream oldBookings(BOOKING_FILE);
    int nextId = 1;
    while (oldBookings >> id >> username >> bus >> destination >> seatText >> type >> departure >> fare >> status)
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
    fare = DESTINATION_FARES[choice - 1];

    cout << "\nChoose bus type:\n1. Economy (Rs " << ECONOMY << ")\n2. Executive (Rs " << EXECUTIVE
         << ")\n3. Business (Rs " << BUSINESS << ")\n";
    choiceInput(choice);
    if (choice == 1) { type = "Economy"; fare += ECONOMY; }
    else if (choice == 2) { type = "Executive"; fare += EXECUTIVE; }
    else if (choice == 3) { type = "Business"; fare += BUSINESS; }
    else { cout << "\nInvalid bus type. Please choose 1 to 3.\n\n"; return; }

    cout << "\nChoose departure:\n1. 08:00\n2. 13:00\n3. 18:00\n";
    choiceInput(choice);
    if (choice == 1) departure = "08:00";
    else if (choice == 2) departure = "13:00";
    else if (choice == 3) departure = "18:00";
    else { cout << "\nInvalid departure time. Please choose 1 to 3.\n\n"; return; }

    int seatMap[ROWS][COLS];
    fillSeatMap(seatMap, departure);
    displaySeats(seatMap);
    cout << "Open seats: " << countFreeSeats(seatMap, 0) << " / " << BUS_CAPACITY << "\n";
    int seatNumber = seatInput();
    int row = (seatNumber - 1) / COLS;
    int col = (seatNumber - 1) % COLS;
    if (seatMap[row][col] == 1) {
        cout << "\nThat seat is already booked for this departure. Please choose another seat.\n\n";
        return;
    }

    int balance = walletBalance(currentUser);
    cout << "\nTicket fare: Rs " << fare << "\nWallet balance: Rs " << balance << "\n";
    if (balance < fare) {
        cout << "Payment failed: your wallet does not have enough funds.\n";
        cout << "Please add Rs " << fare - balance << " or more and try again.\n\n";
        saveTransaction(currentUser, "TICKET", fare, "FAILED", balance);
        return;
    }

    if (!saveWallet(currentUser, balance - fare)) {
        cout << "\nPayment failed: could not update your wallet. No ticket was booked.\n\n";
        saveTransaction(currentUser, "TICKET", fare, "FAILED", balance);
        return;
    }
    ofstream outFile(BOOKING_FILE, ios::app);
    if (!outFile) {
        saveWallet(currentUser, balance);
        cout << "\nPayment failed: could not open the booking file. Your wallet was not charged.\n\n";
        saveTransaction(currentUser, "TICKET", fare, "FAILED", balance);
        return;
    }
    outFile << nextId << " " << currentUser << " Bus1 " << destination << " " << seatNumber << " "
            << type << " " << departure << " " << fare << " Confirmed\n";
    outFile.close();
    if (!outFile) {
        saveWallet(currentUser, balance);
        cout << "\nPayment failed while saving the ticket. Your wallet was restored.\n\n";
        saveTransaction(currentUser, "TICKET", fare, "FAILED", balance);
        return;
    }
    saveTransaction(currentUser, "TICKET", fare, "SUCCESS", balance - fare);
    cout << "\nPayment successful. Ticket booked.\n";
    cout << "Booking ID: " << nextId << " | Fare: Rs " << fare
         << " | New wallet balance: Rs " << balance - fare << "\n\n";
}

void viewBookings() {
    ifstream file(BOOKING_FILE);
    int id, fare, count = 0;
    string username, bus, destination, seat, type, departure, status;
    cout << "\nYour bookings:\n";
    cout << "ID  Bus  Destination  Seat  Class  Departure  Fare  Status\n";
    while (file >> id >> username >> bus >> destination >> seat >> type >> departure >> fare >> status) {
        if (username == currentUser) {
            cout << id << "   " << bus << "  " << nameForScreen(destination) << "  " << seat << "  " << type
                 << "  " << departure << "  Rs " << fare << "  " << status << "\n";
            count++;
        }
    }
    if (count == 0) cout << "No bookings found.\n";
    cout << "\n";
}

void walletMenu() {
    int balance = walletBalance(currentUser);
    cout << "\nWallet balance: Rs " << balance << "\n";
    cout << "1. Add funds\n0. Back\n";
    int choice;
    choiceInput(choice);
    if (choice == 0) return;
    if (choice != 1) { cout << "\nInvalid wallet choice.\n\n"; return; }

    int amount;
    while (true) {
        cout << "\nAmount to add (in rupees): ";
        if (cin >> amount) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            if (amount > 0) break;
        } else {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        cout << "Please enter an amount greater than zero.\n";
    }
    if (saveWallet(currentUser, balance + amount)) {
        saveTransaction(currentUser, "DEPOSIT", amount, "SUCCESS", balance + amount);
        cout << "\nFunds added. New wallet balance: Rs " << balance + amount << "\n\n";
    } else {
        saveTransaction(currentUser, "DEPOSIT", amount, "FAILED", balance);
        cout << "\nTransaction failed. Your wallet was not changed.\n\n";
    }
}

bool updateBookingStatus(int wanted, bool allForBus, const string& busWanted) {
    ifstream inFile(BOOKING_FILE);
    ofstream temp("bookings_temp.txt");
    if (!inFile || !temp) {
        cout << "Could not open the booking file.\n\n";
        return false;
    }
    int id, fare;
    string username, bus, destination, seat, type, departure, status;
    bool found = false;
    while (inFile >> id >> username >> bus >> destination >> seat >> type >> departure >> fare >> status) {
        bool isOwner = (username == currentUser || currentUser == "admin");
        bool match = (allForBus && bus == busWanted) || (!allForBus && id == wanted);
        if (match && isOwner && status == "Confirmed") {
            status = "Cancelled";
            int refund = cancellationRefund(departure, fare);
            int balance = walletBalance(username);
            if (refund == 0 || saveWallet(username, balance + refund)) {
                saveTransaction(username, "REFUND", refund, "SUCCESS", balance + refund);
                cout << "Booking " << id << " cancelled. Rs " << refund << " refunded to " << username;
                if (refund == 0) cout << " (cancellation was less than 5 hours before departure)";
                cout << ".\n";
                found = true;
            } else {
                status = "Confirmed";
                saveTransaction(username, "REFUND", refund, "FAILED", balance);
                cout << "Refund failed for booking " << id << ". The ticket remains confirmed.\n";
            }
        }
        temp << id << " " << username << " " << bus << " " << destination << " " << seat << " "
             << type << " " << departure << " " << fare << " " << status << "\n";
    }
    inFile.close();
    temp.close();
    if (rename("bookings_temp.txt", BOOKING_FILE.c_str()) != 0) {
        cout << "Could not update the booking file.\n\n";
        return false;
    }
    return found;
}

void cancelBooking() {
    cout << "\nEnter booking ID to cancel (0 to go back): ";
    int id;
    if (!(cin >> id)) {
        cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "\nInvalid booking ID. Please enter a number.\n\n";
        return;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    if (id == 0) return;
    if (!updateBookingStatus(id, false, "")) cout << "\nConfirmed booking not found for this account.\n\n";
}

void cancelBus() {
    cout << "\nEnter bus number to cancel (Bus1): ";
    string bus;
    cin >> bus;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    if (bus != "Bus1") { cout << "\nBus not found.\n\n"; return; }
    if (!updateBookingStatus(0, true, bus)) cout << "\nNo confirmed bookings were cancelled.\n\n";
}

void viewUsers() {
    ifstream file(USERS_FILE);
    string line;
    cout << "\nName                 Username\n";
    cout << "--------------------------------\n";
    while (getline(file, line)) {
        string name, username, password;
        stringstream row(line);
        if (!(row >> name >> username >> password)) continue;
        cout << nameForScreen(name) << "  " << username << "\n";
    }
    cout << "\n";
}

void registerUser() {
    string newName, newUsername, newPassword, recoveryAnswer;
    cout << "\nEnter your username (used to log in): ";
    cin >> newUsername;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    newUsername = toLower(newUsername);

    string name, username, password, recoveryName;
    int balance;
    if (readUser(newUsername, name, username, password, balance, recoveryName)) {
        cout << "\nThat username is already registered. Please log in or choose another username.\n\n";
        return;
    }
    cout << "Enter your password: ";
    cin >> newPassword;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter your full name: ";
    getline(cin, newName);
    if (newName.empty()) {
        cout << "\nYour name cannot be empty. Registration was not completed.\n\n";
        return;
    }
    cout << "Enter a recovery word (one word you can remember): ";
    cin >> recoveryAnswer;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    string savedName = nameForFile(newName);
    ofstream file(USERS_FILE, ios::app);
    if (!file) {
        cout << "\nRegistration failed: could not save the user file.\n\n";
        return;
    }
    file << savedName << " " << newUsername << " " << newPassword << " 0 "
         << toLower(recoveryAnswer) << "\n";
    file.close();
    cout << "\nRegistration successful. You can now log in with username '" << newUsername << "'.\n\n";
}

void recoverPassword() {
    string wanted, name, username, password, recoveryName, enteredAnswer;
    int balance;
    cout << "\nPassword recovery\n";
    cout << "Enter your username: ";
    cin >> wanted;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    wanted = toLower(wanted);
    if (!readUser(wanted, name, username, password, balance, recoveryName)) {
        cout << "\nNo account was found with that username. Check the spelling and try again.\n\n";
        return;
    }
    cout << "Enter your recovery word: ";
    cin >> enteredAnswer;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    if (toLower(enteredAnswer) != toLower(recoveryName)) {
        cout << "\nThe recovery word did not match. Your password was not changed.\n\n";
        return;
    }
    cout << "Enter your new password: ";
    cin >> password;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    ifstream inFile(USERS_FILE);
    ofstream temp("users_temp.txt");
    string line;
    while (getline(inFile, line)) {
        string oldName, oldUsername, oldPassword, oldRecovery;
        int oldBalance = 0;
        stringstream row(line);
        if (row >> oldName >> oldUsername >> oldPassword) {
            if (!(row >> oldBalance)) oldBalance = 0;
            if (!(row >> oldRecovery)) oldRecovery = oldName;
            if (oldUsername == wanted) oldPassword = password;
            temp << oldName << " " << oldUsername << " " << oldPassword << " "
                 << oldBalance << " " << oldRecovery << "\n";
        }
    }
    inFile.close(); temp.close();
    if (rename("users_temp.txt", USERS_FILE.c_str()) == 0)
        cout << "\nPassword updated. You can now log in with your new password.\n\n";
    else
        cout << "\nPassword recovery failed while saving the user file.\n\n";
}

void PassengerMenu() {
    int choice;
    do {
        printHeading("Passenger Menu");
        cout << "\n1. Book Ticket\n2. View Bookings\n3. Cancel Booking\n4. Wallet\n0. Logout\n";
        choiceInput(choice);
        switch (choice) {
            case 1: bookTicket(); break;
            case 2: viewBookings(); break;
            case 3: cancelBooking(); break;
            case 4: walletMenu(); break;
            case 0: cout << "\nLogging out...\n\n"; break;
            default: cout << "\nInvalid choice. Please choose 0 to 4.\n\n";
        }
    } while (choice != 0);
}

void adminMenu() {
    int choice;
    do {
        printHeading("Admin Menu");
        cout << "\n1. View Users\n2. Cancel a Booking\n3. Cancel a Bus\n0. Logout\n";
        choiceInput(choice);
        switch (choice) {
            case 1: viewUsers(); break;
            case 2: cancelBooking(); break;
            case 3: cancelBus(); break;
            case 0: cout << "\nLogging out...\n\n"; break;
            default: cout << "\nInvalid choice. Please choose 0 to 3.\n\n";
        }
    } while (choice != 0);
}

void login() {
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
        currentUser = username;
        cout << "\nLogin successful. Welcome, " << nameForScreen(name) << ".\n\n";
        // The first account is the default administrator account.
        if (isAdmin(currentUser)) adminMenu();
        else PassengerMenu();
        return;
    }

    cout << "\nLogin failed: the username or password was incorrect.\n\n";
    cout << "1. Try again\n2. Register\n3. Recover password\n0. Return to main menu\n";
    int choice;
    choiceInput(choice);
    switch (choice) {
        case 1: login(); break;
        case 2: registerUser(); break;
        case 3: recoverPassword(); break;
        case 0: break;
        default: cout << "\nInvalid choice. Please choose 0 to 3.\n\n";
    }
}

int main() {
    createDefaultAdmin();
    int choice;
    do {
        printHeading("Bus Ticket Reservation System");
        cout << "\n1. Login\n2. Register\n3. Recover Password\n0. Exit\n";
        choiceInput(choice);
        switch (choice) {
            case 1: login(); break;
            case 2: registerUser(); break;
            case 3: recoverPassword(); break;
            case 0: cout << "\nExiting program...\n"; break;
            default: cout << "\nInvalid choice. Please choose 0 to 3.\n\n";
        }
    } while (choice != 0);
    return 0;
}
