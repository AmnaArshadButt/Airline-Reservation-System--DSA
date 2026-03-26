#include <iostream>
#include <string>
#include <iomanip>
#include <fstream>
#include <cctype>
#include <limits>
#include <cstring>
#include <cstdlib>
#include <regex>
#include <cstdio>
using namespace std;

// ======================= STRUCTURE DEFINITIONS =======================
struct BookedPackage
{
    int packageId;
    string packageName;
    string destination;
    string departurePlace;
    double price;
    BookedPackage* next;
};

struct UserNode
{
    string username;
    string password; // encrypted
    string cnic;
    string email;
    UserNode* next;
};

struct Flight
{
    int id;
    string airline;
    string destination;
    string date;
    string departure;
    string arrivalTime;
    string departureTime;
    double price;
    int seats;
    int rows;
    int columns;
    char** seatingChart;
    string status;
    Flight* next;
};

struct Booking
{
    int bookingId, flightId, seatsBooked;
    string passengerName;
    double totalPaid;
    Booking* next = nullptr;

    string toString() const
    {
        return to_string(bookingId) + "|" + to_string(flightId) + "|" + passengerName + "|" +
               to_string(seatsBooked) + "|" + to_string(totalPaid);
    }
};

// --- Travel Package Management using a Binary Search Tree (BST) ---
struct TravelPackage
{
    int packageId;
    string packageName;
    string destination;
    string departurePlace;
    double price;
    TravelPackage* left;
    TravelPackage* right;

    TravelPackage(int id, string name, string dest, string depart, double p) : packageId(id), packageName(name), destination(dest), departurePlace(depart), price(p), left(nullptr), right(nullptr) {}
};

// --- Promo Code Management (Using Linked List) ---
struct PromoCode
{
    string code;
    double discountPercentage;
    int minBookings;
    int maxBookings;
    PromoCode* next;
};

// ======================= GLOBAL VARIABLES =======================
Flight* head = nullptr;
UserNode* adminUsers = nullptr;
UserNode* passengerUsers = nullptr;
PromoCode* promoCodeList = nullptr;
TravelPackage* packageTreeRoot = nullptr;
Booking* bookingListHead = nullptr;
BookedPackage* bookedPackageListHead = nullptr;

const int MAX_BOOKINGS = 100;
BookedPackage bookings[MAX_BOOKINGS];

int nextBookingId = 1001;
string username, password, role;

const int MAX_STACK_SIZE = 100;
int trackHistoryStack[MAX_STACK_SIZE];
string lastKnownStatus[MAX_STACK_SIZE];
int top = -1;

int bookingCount = 0;

// ======================= CONSTANTS =======================
const string ADMIN_FILE = "admin_users.txt";
const string PASSENGER_FILE = "passenger_users.txt";
const string FLIGHT_FILE = "flights.txt";
const string PROMO_FILE = "promocodes.txt";
// ======================= FUNCTION DECLARATIONS =======================
void addFlight();
void displayFlights();
void bookFlight();
void cancelBookingPassenger();
void bookPackageById(TravelPackage* root);
void displayAdminMenu();
void displayUserMenu();
void cancelBookedPackage();
void displayCancellationMenu();
void displayRoleSelection();
void displayRoleSelectionR();
bool isDuplicateID(int id);
void saveFlightToFile(Flight* flight);
Flight* createFlight(int id, string airline, string destination, string date, string departure, string arrivalTime, string departureTime, double price, int seats, int rows, int columns, string status);
void saveAllFlightsToFile();
void deleteSeatingChart(char**& seatingChart, int rows);
UserNode* createUser(string username, string password, string cnic, string email);

// ======================= FUNCTION DEFINITIONS =======================

// --- Encryption ---
string encrypt(string password)
{
    for (char &c : password)
    {
        c += 3;
    }
    return password;
}

string decrypt(string password)
{
    for (char &c : password)
    {
        c -= 3;
    }
    return password;
}

// --- Input Validation ---
bool isValidCNIC(const string& cnic) {
    regex cnic_pattern_no_dashes("^\\d{13}$");
    regex cnic_pattern_dashes("^\\d{5}-\\d{7}-\\d{1}$");
    if (regex_match(cnic, cnic_pattern_no_dashes) || regex_match(cnic, cnic_pattern_dashes)) {
        return true;
    }
    return false;
}

bool isValidUsername(const string& username) {
    if (username.empty()) {
        cout << "Username cannot be empty.\n";
        return false;
    }
    if (username.find(' ') != string::npos) {
        cout << "Username cannot contain spaces.\n";
        return false;
    }
    return true;
}

bool isValidPasswordLength(const string& password) {
    const int MIN_PASSWORD_LENGTH = 6;
    if (password.length() < MIN_PASSWORD_LENGTH) {
        cout << "Password must be at least " << MIN_PASSWORD_LENGTH << " characters long.\n";
        return false;
    }
    return true;
}

bool isValidEmail(const string& email) {
    regex email_pattern("^[a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\\.[a-zA-Z]{2,}$");
    if (regex_match(email, email_pattern)) {
        return true;
    }
    return false;
}
// Place this in the "Input Validation" section
bool isValidDate(const string& dateStr) {
    // 1. Check the format first (YYYY-MM-DD)
    regex datePattern("^\\d{4}-\\d{2}-\\d{2}$");
    if (!regex_match(dateStr, datePattern)) {
        cout << "Invalid format. Please use YYYY-MM-DD.\n";
        return false;
    }

    try {
        // 2. Extract year, month, and day as integers
        int year = stoi(dateStr.substr(0, 4));
        int month = stoi(dateStr.substr(5, 2));
        int day = stoi(dateStr.substr(8, 2));

        // 3. Perform logical checks
        if (year < 2024 || year > 2040) { // A reasonable range for flights
            cout << "Error: Year must be between 2024 and 2040.\n";
            return false;
        }
        if (month < 1 || month > 12) {
            cout << "Error: Month must be between 01 and 12.\n";
            return false;
        }
        if (day < 1) {
            cout << "Error: Day must be 01 or greater.\n";
            return false;
        }

        // 4. Check for valid day based on month and leap year
        if (month == 2) { // February
            bool isLeapYear = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
            if (isLeapYear && day > 29) {
                cout << "Error: For a leap year, February cannot have more than 29 days.\n";
                return false;
            }
            if (!isLeapYear && day > 28) {
                cout << "Error: For a non-leap year, February cannot have more than 28 days.\n";
                return false;
            }
        }
        // Months with 30 days
        else if (month == 4 || month == 6 || month == 9 || month == 11) {
            if (day > 30) {
                cout << "Error: This month cannot have more than 30 days.\n";
                return false;
            }
        }
        // Months with 31 days (no check needed as day > 31 is not possible due to regex, but we check for completeness)
        else {
             if (day > 31) {
                cout << "Error: This month cannot have more than 31 days.\n";
                return false;
            }
        }

    } catch (const std::logic_error& e) {
        // This will catch errors from stoi if the string is somehow invalid despite regex
        cout << "Internal error parsing date. Please re-enter a valid date.\n";
        return false;
    }

    // If all checks pass, the date is valid
    return true;
}

// --- Memory Management ---
void cleanupUsers(UserNode*& head) {
    UserNode* current = head;
    while (current != nullptr) {
        UserNode* next = current->next;
        delete current;
        current = next;
    }
    head = nullptr;
}

// --- User Management ---
UserNode* createUser(string username, string password, string cnic, string email) {
    UserNode* newNode = new UserNode;
    newNode->username = username;
    newNode->password = encrypt(password); // Encrypt password upon creation
    newNode->cnic = cnic;
    newNode->email = email;
    newNode->next = nullptr;
    return newNode;
}

//Register user
//Register user
void registerUser(string role) {
    if (role == "admin" && adminUsers != nullptr) {
        cout << "Admin already exists. Registration denied.\n";
        return;
    }
    string username, password, cnic, email;

    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clear buffer before getline

    // --- Input Username with validation ---
    while (true) {
        cout << "Enter username: ";
        getline(cin, username);
        if (isValidUsername(username)) break;
    }

    // --- Input Password with validation ---
    while (true) {
        cout << "Enter password (min 6 chars): ";
        getline(cin, password);
        if (isValidPasswordLength(password)) break;
    }

    // --- Input CNIC with validation ---
    while (true) {
        cout << "Enter CNIC (e.g., 12345-1234567-1): ";
        getline(cin, cnic);
        if (isValidCNIC(cnic)) break;
        else cout << "Invalid CNIC format. Please try again.\n";
    }

    // --- Input Email with validation ---
    while (true) {
        cout << "Enter Email (e.g., user@example.com): ";
        getline(cin, email);
        if (isValidEmail(email)) break;
        else cout << "Invalid email format. Please try again.\n";
    }

    // =================================================================
    // NEW: Check for duplicate CNIC across ALL roles
    // =================================================================
    UserNode* temp = adminUsers;
    while(temp != nullptr) {
        if (temp->cnic == cnic) {
            cout << "Error: This CNIC is already registered as an admin.\n";
            return;
        }
        temp = temp->next;
    }
    temp = passengerUsers;
    while(temp != nullptr) {
        if (temp->cnic == cnic) {
            cout << "Error: This CNIC is already registered as a passenger.\n";
            return;
        }
        temp = temp->next;
    }
    // =================================================================

    UserNode*& head = (role == "admin") ? adminUsers : passengerUsers;

    // Check if username or Email already exists for the current role
    UserNode* current = head;
    while (current != nullptr) {
        if (current->username == username) {
            cout << "Error: That username is already taken for this role.\n";
            return;
        }
        // The CNIC check for the *specific role* is now redundant but harmless.
        // We'll leave it for consistency.
        if (current->cnic == cnic) {
            cout << "Error: That CNIC is already registered for this role.\n";
            return;
        }
        if (current->email == email) {
            cout << "Error: That email is already registered for this role.\n";
            return;
        }
        current = current->next;
    }

    // If all checks pass, create and add the new user
    UserNode* newUser = createUser(username, password, cnic, email);
    newUser->next = head;
    head = newUser;

    // Save to file
    string filename = (role == "admin") ? ADMIN_FILE : PASSENGER_FILE;
    ofstream file(filename, ios::app);
    if (file.is_open()) {
        file << newUser->username << " " << newUser->password << " " << newUser->cnic << " " << newUser->email << endl;
        file.close();
        cout << "Registration successful for " << role << ".\n";
    } else {
        cout << "Error: Could not open file to save user data.\n";
    }
}

// --- Login User ---

bool loginUser(string username, string password, string role) {
    UserNode* current = (role == "admin") ? adminUsers : passengerUsers;
    while (current != nullptr) {
        if (current->username == username) {
            if (current->password == encrypt(password)) {
                cout << "Welcome, " << username << " (" << role << ")! Login successful.\n";
                return true;
            } else {
                cout << "Incorrect password.\n";
                return false;
            }
        }
        current = current->next;
    }
    cout << "User not found.\n";
    return false;
}

// --- Display Users (for testing) ---
void displayUsers(UserNode* head) {
    cout << "\n--- User List ---\n";
    cout << left << setw(20) << "Username" << setw(20) << "Encrypted Password" << setw(20) << "CNIC" << setw(25) << "Email" << endl;
    cout << string(85, '-') << endl;
    if (head == nullptr) {
        cout << "No users to display in this list." << endl;
        return;
    }
    UserNode* temp = head;
    while (temp != nullptr) {
        cout << left << setw(20) << temp->username
             << setw(20) << temp->password
             << setw(20) << temp->cnic
             << setw(25) << temp->email << endl;
        temp = temp->next;
    }
    cout << string(85, '-') << endl;
}

// --- Load users from file ---
void loadUsersFromFile(string role) {
    string filename = (role == "admin") ? ADMIN_FILE : PASSENGER_FILE;
    ifstream file(filename);

    if (role == "admin") {
        cleanupUsers(adminUsers);
    } else {
        cleanupUsers(passengerUsers);
    }

    if (!file.is_open()) {

        return;
    }

    string username, password_encrypted, cnic, email;
    while (file >> username >> password_encrypted >> cnic >> email)
    {
        // Create user node with the raw encrypted password from file
        UserNode* newUser = new UserNode;
        newUser->username = username;
        newUser->password = password_encrypted;
        newUser->cnic = cnic;
        newUser->email = email;
        newUser->next = nullptr;

        if (role == "admin") {
            newUser->next = adminUsers;
            adminUsers = newUser;
        } else {
            newUser->next = passengerUsers;
            passengerUsers = newUser;
        }
    }
    file.close();
}

// ======================= ADMIN FLIGHT MANAGEMENT =======================

// Function to ensure no same flight id
bool isDuplicateID(int id) {
    Flight* temp = head;
    while (temp != nullptr) {
        if (temp->id == id) return true;
        temp = temp->next;
    }
    return false;
}

// Function to create a new flight node
Flight* createFlight(int id, string airline, string date, string destination, string departure, string arrivalTime, string departureTime, double price, int seats, int rows, int columns, string status) {
    Flight* newFlight = new Flight;
    newFlight->id = id;
    newFlight->airline = airline;
    newFlight->destination = destination;
    newFlight->date=date;
    newFlight->departure = departure;
    newFlight->arrivalTime = arrivalTime;
    newFlight->departureTime = departureTime;
    newFlight->price = price;
    newFlight->seats = seats;
    newFlight->rows = rows;
    newFlight->columns = columns;
    newFlight->seatingChart = nullptr;
    newFlight->status = status;
    newFlight->next = nullptr;
    return newFlight;
}

// --- Seating Chart File I/O ---
void saveSeatingChart(Flight* flight) {
    if (flight == nullptr || flight->seatingChart == nullptr) return;

    string filename = "seating_" + to_string(flight->id) + ".txt";
    ofstream outFile(filename);
    if (!outFile) {
        cout << "Error: Could not save seating chart for flight " << flight->id << endl;
        return;
    }
    for (int i = 0; i < flight->rows; ++i) {
        for (int j = 0; j < flight->columns; ++j) {
            outFile << flight->seatingChart[i][j];
        }
        outFile << "\n";
    }
    outFile.close();
}

void loadSeatingChart(Flight* flight) {
    if (flight == nullptr) return;

    // First, allocate memory for the chart.
    flight->seatingChart = new char*[flight->rows];
    for (int i = 0; i < flight->rows; ++i) {
        flight->seatingChart[i] = new char[flight->columns];
    }

    string filename = "seating_" + to_string(flight->id) + ".txt";
    ifstream inFile(filename);

    if (!inFile) {
        // If file doesn't exist, initializeas a new blank chart.
        for (int i = 0; i < flight->rows; ++i) {
            for (int j = 0; j < flight->columns; ++j) {
                flight->seatingChart[i][j] = 'O'; // 'O' for Open
            }
        }
        return;
    }

    // If file exists, load data from it.
    string line;
    for (int i = 0; i < flight->rows && getline(inFile, line); ++i) {
        for (int j = 0; j < flight->columns && j < line.length(); ++j) {
            flight->seatingChart[i][j] = line[j];
        }
    }
    inFile.close();
}


// Save single flight to main flights file (used for appending)
void saveFlightToFile(Flight* flight) {
    ofstream outFile(FLIGHT_FILE, ios::app); // Append mode
    if (!outFile) {
        cout << "Error opening file to save flight.\n";
        return;
    }
    outFile << flight->id << "|"
            << flight->airline << "|"
            << flight->date << "|"
            << flight->destination << "|"
            << flight->departure << "|"
            << flight->arrivalTime << "|"
            << flight->departureTime << "|"
            << flight->price << "|"
            << flight->seats << "|"
            << flight->rows << "|"
            << flight->columns << "|"
            << flight->status << "\n";
    outFile.close();
}


void addFlight() {
    int id, rows, columns, statusChoice;
    double price;
    string airline, date, destination, departure, arrivalTime, departureTime, status;

    cout << "Enter flight ID: ";
    while (!(cin >> id) || id <= 0) {
        cout << "Invalid input. Please enter a positive integer for flight ID: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    if (isDuplicateID(id)) {
        cout << "Flight ID already exists. Please enter a unique ID.\n";
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clear buffer
    regex textPattern("^[a-zA-Z ]+$"); // letters and spaces only
        do {
            cout << "Enter airline name: ";
            getline(cin, airline);
            if (airline.empty() || !regex_match(airline, textPattern)) {
                cout << "Invalid input. Airline name should contain only letters and spaces.\n";
            }
        } while (airline.empty() || !regex_match(airline, textPattern));


    do {
    cout << "Enter destination: ";
    getline(cin, destination);
    if (destination.empty() || !regex_match(destination, textPattern)) {
        cout << "Invalid input. Destination should contain only letters and spaces.\n";
    }
} while (destination.empty() || !regex_match(destination, textPattern));
    regex datePattern("^\\d{4}-\\d{2}-\\d{2}$");


    do {
        cout << "Enter date (YYYY-MM-DD): ";
        getline(cin, date);
    } while (!isValidDate(date));

    do {
    cout << "Enter departure place: ";
    getline(cin, departure);
    if (departure.empty() || !regex_match(departure, textPattern)) {
        cout << "Invalid input. Departure place should contain only letters and spaces.\n";
    }
} while (departure.empty() || !regex_match(departure, textPattern));

    regex timePattern("^([01]?\\d|2[0-3]):[0-5]\\d$");

    do {
    cout << "Enter arrival time (HH:MM, 24-hour format): ";
    getline(cin, arrivalTime);
    if (arrivalTime.empty() || !regex_match(arrivalTime, timePattern)) {
        cout << "Invalid time. Use 24-hour format like 14:30.\n";
    }
} while (arrivalTime.empty() || !regex_match(arrivalTime, timePattern));


    do {
    cout << "Enter departure time (HH:MM, 24-hour format): ";
    getline(cin, departureTime);
    if (departureTime.empty() || !regex_match(departureTime, timePattern)) {
        cout << "Invalid time. Use 24-hour format like 08:00.\n";
    }
} while (departureTime.empty() || !regex_match(departureTime, timePattern));


    cout << "Enter price: ";
    while (!(cin >> price) || price < 0) {
        cout << "Invalid input. Please enter a non-negative number for price: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    cout << "Enter number of seat rows: ";
    while (!(cin >> rows) || rows <= 0) {
        cout << "Invalid input. Please enter a positive integer for rows: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    cout << "Enter number of seat columns: ";
    while (!(cin >> columns) || columns <= 0) {
        cout << "Invalid input. Please enter a positive integer for columns: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    int seats = rows * columns;

    cout << "Select flight status:\n";
    cout << "1. On Time\n";
    cout << "2. Delayed\n";
    cout << "3. Cancelled\n";
    cout << "Enter your choice (1-3): ";
    while (!(cin >> statusChoice) || statusChoice < 1 || statusChoice > 3) {
        cout << "Invalid choice. Enter a number between 1 and 3: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    switch (statusChoice) {
    case 1: status = "On Time"; break;
    case 2: status = "Delayed"; break;
    case 3: status = "Cancelled"; break;
    }

    Flight* newFlight = createFlight(id, airline, date, destination, departure, arrivalTime, departureTime, price, seats, rows, columns, status);

    // Allocate and initialize seating chart
    newFlight->seatingChart = new char*[rows];
    for (int i = 0; i < rows; ++i) {
        newFlight->seatingChart[i] = new char[columns];
        for (int j = 0; j < columns; ++j)
            newFlight->seatingChart[i][j] = 'O'; // 'O' for Open
    }

    // Add to linked list
    if (head == nullptr) {
        head = newFlight;
    } else {
        Flight* temp = head;
        while (temp->next != nullptr)
            temp = temp->next;
        temp->next = newFlight;
    }

    cout << "Flight added successfully with status: " << status << "\n";
    saveFlightToFile(newFlight); // Save main flight data
    saveSeatingChart(newFlight);
}


// Helper function to correctly deallocate the 2D seating chart array
void deleteSeatingChart(char**& seatingChart, int rows) {
    if (seatingChart != nullptr) {
        for (int i = 0; i < rows; ++i) {
            delete[] seatingChart[i];
        }
        delete[] seatingChart;
        seatingChart = nullptr;
    }
}


void loadFlightsFromFile() {
    ifstream inFile(FLIGHT_FILE);
    if (!inFile) {
        // Not an error, just no saved data.
        return;
    }

    string line;
    while (getline(inFile, line)) {
        stringstream ss(line);
        string token;

        int id, seats, rows, columns;
        double price;
        string airline, date, destination, departure, arrivalTime, departureTime, status;

        getline(ss, token, '|'); id = stoi(token);
        getline(ss, airline, '|');
        getline(ss, date, '|');
        getline(ss, destination, '|');
        getline(ss, departure, '|');
        getline(ss, arrivalTime, '|');
        getline(ss, departureTime, '|');
        getline(ss, token, '|'); price = stod(token);
        getline(ss, token, '|'); seats = stoi(token);
        getline(ss, token, '|'); rows = stoi(token);
        getline(ss, token, '|'); columns = stoi(token);
        getline(ss, status, '|');

        Flight* newFlight = createFlight(id, airline, date, destination, departure, arrivalTime, departureTime, price, seats, rows, columns, status);

        // Load the specific seating chart for this flight from its file
        loadSeatingChart(newFlight);

        // Add to linked list
        if (head == nullptr) {
            head = newFlight;
        } else {
            Flight* temp = head;
            while (temp->next != nullptr) temp = temp->next;
            temp->next = newFlight;
        }
    }
    inFile.close();
}


void displayFlights() {
    if (head == nullptr) {
        cout << "No flights available.\n";
        return;
    }
    cout << "\n\t\t\t\t\tFLIGHTS\n";
    cout << string(117, '-') << endl;
    cout << left << setw(5) << "ID"
         << setw(14) << "Airline"
         << setw(14) << "Date"
         << setw(14) << "Destination"
         << setw(14) << "Departure"
         << setw(10) << "Arr.Time"
         << setw(10) << "Dep.Time"
         << setw(10) << "Price"
         << setw(10)  << "Seats"
         << setw(10) << "Status" << endl;
    cout << string(117, '-') << endl;

    Flight* temp = head;
    while (temp != nullptr) {
        cout << left << setw(5) << temp->id
             << setw(14) << temp->airline
             << setw(14) << temp->date
             << setw(14) << temp->destination
             << setw(14) << temp->departure
             << setw(10) << temp->arrivalTime
             << setw(10) << temp->departureTime
            << "$" << setw(9) << fixed << setprecision(2) << temp->price
             << setw(10) << temp->seats
             << setw(10) << temp->status << endl;
        temp = temp->next;
    }
    cout << string(117, '-') << endl;
    system("pause");
}


void saveAllFlightsToFile() {
    ofstream file(FLIGHT_FILE, ios::trunc); // Truncate mode to overwrite
    Flight* current = head;
    while (current != nullptr) {
        file << current->id << "|" << current->airline << "|" << current->date << "|"
            << current->destination << "|" << current->departure << "|" << current->arrivalTime << "|"
            << current->departureTime << "|" << current->price << "|" << current->seats << "|"
            << current->rows << "|" << current->columns << "|" << current->status << "\n";
        current = current->next;
    }
    file.close();
}

void deleteFlight(int id) {
    if (head == nullptr) {
        cout << "No flights to delete.\n";
        return;
    }

    Flight* toDelete = nullptr;
    if (head->id == id) {
        toDelete = head;
        head = head->next;
    } else {
        Flight* temp = head;
        while (temp->next != nullptr && temp->next->id != id) {
            temp = temp->next;
        }

        if (temp->next == nullptr) {
            cout << "Flight not found.\n";
            return;
        }
        toDelete = temp->next;
        temp->next = toDelete->next;
    }


    deleteSeatingChart(toDelete->seatingChart, toDelete->rows);

    string chartFilename = "seating_" + to_string(toDelete->id) + ".txt";
    remove(chartFilename.c_str());

    delete toDelete;
    cout << "Flight deleted successfully.\n";
    saveAllFlightsToFile();
}


void updateFlight(int id) {
    Flight* temp = head;
    while (temp != nullptr && temp->id != id) {
        temp = temp->next;
    }

    if (temp == nullptr) {
        cout << "Flight not found.\n";
        return;
    }

    bool continueUpdating = true;
    while (continueUpdating) {
        cout << "\nWhich detail for Flight " << id << " do you want to update?\n";
        cout << "1. Airline Name\n";
        cout << "2. Destination\n";
        cout << "3. Date\n";
        cout << "4. Departure Place\n";
        cout << "5. Arrival Time\n";
        cout << "6. Departure Time\n";
        cout << "7. Price\n";
        cout << "8. Rows and Columns (Resets Seating Chart)\n";
        cout << "9. Status\n";
        cout << "10. Done Updating\n";
        cout << "Enter your choice: ";
        int choice;
        cin >> choice;

        if(cin.fail()){
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a number.\n";
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clear buffer

       switch (choice) {
    case 1: {
        regex textPattern("^[a-zA-Z .-]+$");
        do {
            cout << "Enter new airline name: ";
            getline(cin, temp->airline);
            if (temp->airline.empty() || !regex_match(temp->airline, textPattern)) {
                cout << "Invalid input. Please enter a valid airline name (letters only).\n";
            }
        } while (temp->airline.empty() || !regex_match(temp->airline, textPattern));
        break;
    }

    case 2: {
        regex textPattern("^[a-zA-Z .-]+$");
        do {
            cout << "Enter new destination: ";
            getline(cin, temp->destination);
            if (temp->destination.empty() || !regex_match(temp->destination, textPattern)) {
                cout << "Invalid input. Destination should contain only letters and spaces.\n";
            }
        } while (temp->destination.empty() || !regex_match(temp->destination, textPattern));
        break;
    }

    case 3: {
        do {
            cout << "Enter new date (YYYY-MM-DD): ";
            getline(cin, temp->date);
        } while (!isValidDate(temp->date));
        break;
    }

    case 4: {
        regex textPattern("^[a-zA-Z .-]+$");
        do {
            cout << "Enter new departure place: ";
            getline(cin, temp->departure);
            if (temp->departure.empty() || !regex_match(temp->departure, textPattern)) {
                cout << "Invalid input. Departure place should contain only letters and spaces.\n";
            }
        } while (temp->departure.empty() || !regex_match(temp->departure, textPattern));
        break;
    }

    case 5: {
        regex timePattern("^([01]?\\d|2[0-3]):[0-5]\\d$");
        do {
            cout << "Enter new arrival time (HH:MM): ";
            getline(cin, temp->arrivalTime);
            if (!regex_match(temp->arrivalTime, timePattern)) {
                cout << "Invalid time format. Use HH:MM in 24-hour format.\n";
            }
        } while (!regex_match(temp->arrivalTime, timePattern));
        break;
    }

    case 6: {
        regex timePattern("^([01]?\\d|2[0-3]):[0-5]\\d$");
        do {
            cout << "Enter new departure time (HH:MM): ";
            getline(cin, temp->departureTime);
            if (!regex_match(temp->departureTime, timePattern)) {
                cout << "Invalid time format. Use HH:MM in 24-hour format.\n";
            }
        } while (!regex_match(temp->departureTime, timePattern));
        break;
    }

    case 7: {
        double newPrice;
        cout << "Enter new price: ";
        while (!(cin >> newPrice) || newPrice < 0) {
            cout << "Invalid input. Price must be a non-negative number: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        temp->price = newPrice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        break;
    }

    case 8: {
        cout << "\nWARNING: Changing rows/columns will ERASE the current seating chart and all bookings for this flight.\n";
        cout << "Are you sure you want to continue? (Y/N): ";
        char confirm;
        cin >> confirm;
        if (confirm != 'Y' && confirm != 'y') {
            cout << "Update cancelled.\n";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            break;
        }

        int newRows, newCols;
        cout << "Enter new number of rows: ";
        while (!(cin >> newRows) || newRows <= 0) {
            cout << "Invalid input. Enter a positive number: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        cout << "Enter new number of columns: ";
        while (!(cin >> newCols) || newCols <= 0) {
            cout << "Invalid input. Enter a positive number: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        deleteSeatingChart(temp->seatingChart, temp->rows);
        temp->rows = newRows;
        temp->columns = newCols;
        temp->seats = newRows * newCols;

        temp->seatingChart = new char*[newRows];
        for (int i = 0; i < newRows; ++i) {
            temp->seatingChart[i] = new char[newCols];
            for (int j = 0; j < newCols; ++j) {
                temp->seatingChart[i][j] = 'O';
            }
        }

        cout << "Seating chart has been reset.\n";
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        break;
    }

    case 9: {
        string newStatus;
        do {
            cout << "Enter new status (On Time, Delayed, Cancelled): ";
            getline(cin, newStatus);
            if (newStatus != "On Time" && newStatus != "Delayed" && newStatus != "Cancelled") {
                cout << "Invalid status. Choose from On Time, Delayed, or Cancelled.\n";
            }
        } while (newStatus != "On Time" && newStatus != "Delayed" && newStatus != "Cancelled");
        temp->status = newStatus;
        break;
    }

    case 10:
        continueUpdating = false;
        break;

    default:
        cout << "Invalid choice.\n";
        break;
}

        if (choice >= 1 && choice <= 9) {
            cout << "Detail updated.\n";
        }
    }

    cout << "\nFlight details updated successfully.\n";
    saveAllFlightsToFile(); // Save all changes to flights.txt
    saveSeatingChart(temp); // Resave the potentially modified seating chart
}
// Search flight by ID (with improved formatting)
void searchFlight(int id)
{
    Flight* temp = head;
    while (temp != nullptr)
    {
        if (temp->id == id)
        {
            cout << "\n--- Flight Found ---\n";
            cout << left << setw(18) << "Attribute" << "Details\n";
            cout << string(35, '-') << endl;
            cout << left << setw(18) << "ID:" << temp->id << "\n";
            cout << left << setw(18) << "Airline:" << temp->airline << "\n";
            cout << left << setw(18) << "Destination:" << temp->destination << "\n";
            cout << left << setw(18) << "Date:" << temp->date << "\n";
            cout << left << setw(18) << "Departure:" << temp->departure << "\n";
            cout << left << setw(18) << "Arrival Time:" << temp->arrivalTime << "\n";
            cout << left << setw(18) << "Departure Time:" << temp->departureTime << "\n";
            cout << left << setw(18) << "Price:" << fixed << setprecision(2) << temp->price << "\n";
            cout << left << setw(18) << "Seats Left:" << temp->seats << "\n";
            cout << left << setw(18) << "Status:" << temp->status << "\n";
            cout << string(35, '-') << endl;
            return;
        }
        temp = temp->next;
    }
    cout << "Flight not found.\n";
}

// ======================= PROMO CODES =======================

void addPromoCode(string code, double discount, int minBookings = 0, int maxBookings = -1)
{
    PromoCode* newNode = new PromoCode{code, discount, minBookings, maxBookings, nullptr};
    newNode->next = promoCodeList;
    promoCodeList = newNode;
}


// Display instructions and promo code options
void showPromoCodes()
{
    cout << "\n=== Available Promo Codes ===\n";

    PromoCode* current = promoCodeList;
    while (current)
    {
        cout << current->code << " :" << current->discountPercentage << "percent  off";
        if (current->minBookings > 0 || current->maxBookings != -1)
        {
            cout << " (Valid for ";
            if (current->minBookings > 0) cout  << current->minBookings << " bookings";
            if (current->minBookings > 0 && current->maxBookings != -1) cout << " to ";
            if (current->maxBookings != -1) cout  << current->maxBookings << " bookings";
            cout << ")";
        }
        cout << "\n";
        current = current->next;
    }

    cout << endl;
}


// Finds a promo code from the linked list
PromoCode* findPromoCode(string code)
{
    PromoCode* current = promoCodeList;
    while (current != nullptr)
    {
        if (current->code == code) return current;
        current = current->next;
    }
    return nullptr;
}
void loadPromoCodesFromFile()
{
    ifstream inFile(PROMO_FILE);
    if (!inFile.is_open())
    {
//        cout << "Promo code file not found. Starting with an empty list.\n";
        return;
    }

    string line;
    while (getline(inFile, line))
    {
        istringstream ss(line);
        string code;
        double discount;
        int minBookings = 0, maxBookings = -1;

        if (getline(ss, code, ',') && ss >> discount)
        {
            if (ss.peek() == ',') ss.ignore(); // skip comma
            ss >> minBookings;
            if (ss.peek() == ',') ss.ignore(); // skip comma
            ss >> maxBookings;

            addPromoCode(code, discount, minBookings, maxBookings);
        }
    }

    inFile.close();
}

void savePromoCodesToFile()
{
    ofstream outFile(PROMO_FILE);
    PromoCode* current = promoCodeList;

    while (current)
    {
        outFile << current->code << "," << current->discountPercentage << ","
                << current->minBookings << "," << current->maxBookings << "\n";
        current = current->next;
    }

    outFile.close();
}

void addPromoCodeWithSave(const string& code, double discount, int minBookings = 0, int maxBookings = -1)
{
    addPromoCode(code, discount, minBookings, maxBookings);
    savePromoCodesToFile();
    cout << "Promo code added successfully.\n";
}

void deletePromoCode(const string& code)
{
    PromoCode* current = promoCodeList;
    PromoCode* prev = nullptr;

    while (current)
    {
        if (current->code == code)
        {
            if (prev)
                prev->next = current->next;
            else
                promoCodeList = current->next;

            delete current;
            savePromoCodesToFile();
            cout << "Promo code deleted.\n";
            return;
        }
        prev = current;
        current = current->next;
    }

    cout << "Promo code not found.\n";
}



int countPreviousBookings(const string& username)
{
    ifstream inFile("bookings.txt");
    if (!inFile.is_open()) return 0;

    int count = 0;
    string line;
    while (getline(inFile, line))
    {
        stringstream ss(line);
        string bookingID, flightID, passengerName;

        getline(ss, bookingID, '|');
        getline(ss, flightID, '|');
        getline(ss, passengerName, '|');

        if (passengerName == username)
        {
            count++;
        }
    }
    inFile.close();
    return count;
}

double applyPromoCode(string enteredCode)
{
    PromoCode* promo = findPromoCode(enteredCode);
    if (promo == nullptr)
    {
        cout << "Invalid promo code.\n";
        return 0.0;
    }

    int previousBookings = countPreviousBookings(::username);
    cout << "Previous bookings: " << previousBookings << endl;

    bool minOk = previousBookings >= promo->minBookings;
    bool maxOk = (promo->maxBookings == -1 || previousBookings <= promo->maxBookings);

    if (minOk && maxOk)
    {
        return promo->discountPercentage;
    }

    cout << "Promo code found but booking conditions not met.\n";
    return 0.0;
}

// ======================= FLIGHT TRACKING (STACK) =======================

void trackFlights(int id)
{
    Flight* temp = head;
    while (temp != nullptr)
    {
        if (temp->id == id)
        {
            cout << "\nFlight Found. Current Status: " << temp->status << "\n";

            // Prevent duplicate tracking
            for (int i = 0; i <= top; i++)
            {
                if (trackHistoryStack[i] == id)
                {
                    cout << "Flight " << id << " is already being tracked.\n";
                    return;
                }
            }

            // Push to stack
            if (top < MAX_STACK_SIZE - 1)
            {
                trackHistoryStack[++top] = id;
                lastKnownStatus[top] = temp->status; // Store initial status
                cout << "Now tracking flight " << id << ".\n";
            }
            else
            {
                cout << "Track history is full. Cannot track more flights.\n";
            }
            return;
        }
        temp = temp->next;
    }
    cout << "Flight not found.\n";
}

// ======================= TRAVEL PACKAGES (BST) =======================

TravelPackage* insertPackage(TravelPackage* root, int id, string name, string dest,string departurePlace, double price, bool writeToFile = true)
{
    if (root == nullptr)
    {
        if (writeToFile)
        {
            ofstream outFile("packages.txt", ios::app);
            if (outFile.is_open())
            {
                outFile << id << "," << name << "," << dest << "," << departurePlace << "," << price << endl;
                outFile.close();
            }
            else
            {
                cout << "Error writing package to file.\n";
            }
        }
        return new TravelPackage(id, name, dest, departurePlace, price);
    }

    // Insert based on price to maintain BST property
    if (price < root->price)
    {
        root->left = insertPackage(root->left, id, name, dest, departurePlace, price, writeToFile);
    }
    else
    {
        root->right = insertPackage(root->right, id, name, dest, departurePlace, price, writeToFile);
    }
    return root;
}

TravelPackage* loadPackagesFromFile()
{
    TravelPackage* root = nullptr;
    ifstream inFile("packages.txt");
    if (!inFile) return nullptr;
    string line;
    while (getline(inFile, line))
    {
        stringstream ss(line);
        string part, name, dest, departurePlace;
        int id;
        double price;

        getline(ss, part, ','); id = stoi(part);
        getline(ss, name, ',');
        getline(ss, dest, ',');
        getline(ss, departurePlace, ',');
        getline(ss, part, ','); price = stod(part);

        root = insertPackage(root, id, name, dest,  departurePlace, price, false); // don't write back to file
    }
    inFile.close();
    return root;
}

void viewPackagesInOrder(TravelPackage* root)
{
    if (root != nullptr)
    {
        viewPackagesInOrder(root->left);
        cout << left << setw(10) << root->packageId
             << setw(25) << root->packageName
             << setw(20) << root->destination
             << setw(20) << root->departurePlace
             << "$" << fixed << setprecision(2) << root->price << endl;
        viewPackagesInOrder(root->right);
    }
}


TravelPackage* findPackageById(TravelPackage* root, int id)
{
    if (root == nullptr) return nullptr;
    if (root->packageId == id) return root;

    TravelPackage* found = findPackageById(root->left, id);
    if (found != nullptr) return found;

    return findPackageById(root->right, id);
}

bool isDuplicatePackageId(TravelPackage* root, int id) {
    if (!root) return false;
    if (root->packageId == id) return true;
    return isDuplicatePackageId(root->left, id) || isDuplicatePackageId(root->right, id);
}

void bookPackageById(TravelPackage* root)
{
    int id;
    cout << "Enter the Package ID to book: ";
    while (!(cin >> id) || id <= 0)
    {
        cout << "Invalid input. Enter a valid positive Package ID: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    TravelPackage* pkg = findPackageById(root, id);
    if (pkg == nullptr)
    {
        cout << "Package ID not found.\n";
        return;
    }

    // Add to linked list
    BookedPackage* newBooking = new BookedPackage{pkg->packageId, pkg->packageName, pkg->destination, pkg->departurePlace, pkg->price, nullptr};
    newBooking->next = bookedPackageListHead;
    bookedPackageListHead = newBooking;

    // Display Receipt
    system("cls");
    cout << "\n\t\t\t\t========== PACKAGE RECEIPT ==========\n";
    cout << "\t\t\t\tPassenger: " << ::username << " (current user)\n"; // Use global username
    cout << "\t\t\t\tPackage ID: " << pkg->packageId << "\n";
    cout << "\t\t\t\tPackage Name: " << pkg->packageName << "\n";
    cout << "\t\t\t\tDestination: " << pkg->destination << "\n";
    cout << "\t\t\t\tDeparture Place: " << pkg->departurePlace << "\n";
    cout << "\t\t\t\tPrice: $" << fixed << setprecision(2) << pkg->price << "\n";
    cout << "\t\t\t\tBooking Status: Confirmed\n";
    cout << "\t\t\t\t=====================================\n";

    // Save booking to file
    ofstream outFile("bookingsPackages.txt", ios::app);
    if (outFile.is_open())
    {
        outFile << ::username << "," << pkg->packageId << "," << pkg->packageName << ","
                << pkg->destination << "," << pkg->departurePlace << "," << pkg->price << endl;
        outFile.close();
    }
    else
    {
        cout << "Error saving booking to file.\n";
    }
}


void loadBookedPackagesFromFile()
{
    ifstream inFile("bookingsPackages.txt");
    if (!inFile.is_open()) return;

    string line;
    while (getline(inFile, line))
    {
        stringstream ss(line);
        string fileUsername, part, pkgName, dest, departure;
        int pkgId;
        double price;

        getline(ss, fileUsername, ',');
        getline(ss, part, ','); pkgId = stoi(part);
        getline(ss, pkgName, ',');
        getline(ss, dest, ',');
        getline(ss, departure, ',');
        getline(ss, part); price = stod(part);

        // Add to the front of the linked list
        BookedPackage* newBooking = new BookedPackage{pkgId, pkgName, dest, departure, price, nullptr};
        newBooking->next = bookedPackageListHead;
        bookedPackageListHead = newBooking;
    }
    inFile.close();
}


void showAllBookings(const string& currentUsername)
{
    cout << "\n--- Your Booked Packages ---\n";
    cout << left << setw(10) << "ID"
         << setw(25) << "Package Name"
         << setw(20) << "Destination"
         << setw(20) << "Departure"
         << "Price" << endl;
    cout << string(85, '-') << endl;

    bool hasBookings = false;

    ifstream inFile("bookingsPackages.txt");
     if (!inFile.is_open()) {
        cout << "No package bookings have been made yet." << endl;
        return;
    }

    string line;
    while(getline(inFile, line)) {
        stringstream ss(line);
        string fileUsername, part, pkgName, dest, departure;
        int pkgId;
        double price;

        getline(ss, fileUsername, ',');
        if(fileUsername == currentUsername) {
            hasBookings = true;
            getline(ss, part, ','); pkgId = stoi(part);
            getline(ss, pkgName, ',');
            getline(ss, dest, ',');
            getline(ss, departure, ',');
            getline(ss, part); price = stod(part);

            cout << left << setw(10) << pkgId
                 << setw(25) << pkgName
                 << setw(20) << dest
                 << setw(20) << departure
                 << "$" << fixed << setprecision(2) << price << endl;
        }
    }
    inFile.close();

    if (!hasBookings)
    {
        cout << "You have not booked any packages yet.\n";
    }
    cout << string(85, '-') << endl;
}
void cancelBookedPackage() {
    // First, show the user what packages they have booked
    cout << "--- Your Current Package Bookings ---" << endl;
    showAllBookings(::username);
    cout << "-----------------------------------" << endl;


    int idToCancel;
    cout << "Enter the Package ID of the booking you wish to cancel: ";
    while (!(cin >> idToCancel) || idToCancel <= 0) {
        cout << "Invalid input. Please enter a valid, positive Package ID: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    ifstream inFile("bookingsPackages.txt");
    ofstream tempFile("temp_packages.txt");

    if (!inFile.is_open() || !tempFile.is_open()) {
        cout << "Error: Could not open booking files. Cannot process cancellation.\n";
        return;
    }

    string line;
    bool foundAndCancelled = false;
    while (getline(inFile, line)) {
        stringstream ss(line);
        string fileUsername, pkgIdStr;

        // Parse the username and package ID from the line
        getline(ss, fileUsername, ',');
        getline(ss, pkgIdStr, ',');
        int pkgId = stoi(pkgIdStr);

        // Check if this is the booking to cancel
        // We only cancel if the username and package ID match, and we haven't already cancelled it.
        if (fileUsername == ::username && pkgId == idToCancel && !foundAndCancelled) {
            foundAndCancelled = true; // Mark as cancelled and skip writing this line to temp file
            continue;
        }

        // Otherwise, keep the booking
        tempFile << line << endl;
    }

    inFile.close();
    tempFile.close();

    // Replace the old bookings file with the updated one
    remove("bookingsPackages.txt");
    rename("temp_packages.txt", "bookingsPackages.txt");

    if (!foundAndCancelled) {
        cout << "Booking for Package ID " << idToCancel << " was not found for your account.\n";
        return;
    }

    // Now, remove the booking from the in-memory linked list
    BookedPackage* current = bookedPackageListHead;
    BookedPackage* prev = nullptr;
    while (current != nullptr) {
        if (current->packageId == idToCancel) { // Assuming username is not stored in this list
            if (prev == nullptr) { // It's the head node
                bookedPackageListHead = current->next;
            } else { // It's a middle or tail node
                prev->next = current->next;
            }
            delete current;
            cout << "Package booking with ID " << idToCancel << " has been successfully cancelled.\n";
            return;
        }
        prev = current;
        current = current->next;
    }
}

void viewTrackHistory()
{
    if (top == -1)
    {
        cout << "No tracked flights in history.\n";
        return;
    }

    cout << "\n--- Tracked Flight History (most recent first) ---\n";
    for (int i = top; i >= 0; i--)
    {
        cout << " -> Flight ID: " << trackHistoryStack[i] << endl;
    }
}

void clearTrackHistory()
{
    top = -1;
    cout << "Tracking history cleared.\n";
}

// ======================= MEMORY CLEANUP =======================

void cleanupPromoCodes(PromoCode*& head) {
    while (head != nullptr) {
        PromoCode* temp = head;
        head = head->next;
        delete temp;
    }
}

void cleanupFlights() {
    while (head != nullptr) {
        Flight* temp = head;
        head = head->next;
        deleteSeatingChart(temp->seatingChart, temp->rows);
        delete temp;
    }
}

void cleanupTravelPackages(TravelPackage* node) {
    if (node == nullptr) return;
    cleanupTravelPackages(node->left);
    cleanupTravelPackages(node->right);
    delete node;
}

void cleanupBookedPackages() {
    while (bookedPackageListHead != nullptr) {
        BookedPackage* temp = bookedPackageListHead;
        bookedPackageListHead = bookedPackageListHead->next;
        delete temp;
    }
}

void cleanupBookings() {
    while (bookingListHead != nullptr) {
        Booking* temp = bookingListHead;
        bookingListHead = bookingListHead->next;
        delete temp;
    }
}

// ======================= NOTIFICATIONS =======================
Flight* findFlightById(int id)
{
    // Start searching from the head of the global linked list
    Flight* current = head;

    // Traverse the list until the end is reached
    while (current != nullptr)
    {
        // If the current node's ID matches the target ID, return the pointer
        if (current->id == id)
        {
            return current;
        }
        // Move to the next flight in the list
        current = current->next;
    }

    // If the loop finishes, the flight was not found, so return nullptr
    return nullptr;
}
void checkNotifications()
{
    if (top == -1)
    {
        cout << "No flights being tracked. Nothing to notify.\n";
        return;
    }

    bool anyNotification = false;
    cout << "\n--- Checking for Notifications ---\n";
    for (int i = 0; i <= top; i++)
    {
        int flightId = trackHistoryStack[i];
        Flight* temp = findFlightById(flightId); // Use helper function
        if(temp)
        {
            if (temp->status != lastKnownStatus[i])
            {
                cout << "(!) Notification: Flight ID " << flightId
                     << " status changed from '" << lastKnownStatus[i]
                     << "' to '" << temp->status << "'.\n";
                lastKnownStatus[i] = temp->status; // update status after notifying
                anyNotification = true;
            }
        }
    }

    if (!anyNotification)
    {
        cout << "No status updates for your tracked flights.\n";
    }
}

// ======================= FLIGHT SORTING (MERGE SORT) =======================

Flight* findMid(Flight* currentHead)
{
    if (currentHead == nullptr) return nullptr;
    Flight* slow = currentHead;
    Flight* fast = currentHead->next;
    while (fast && fast->next)
    {
        slow = slow->next;
        fast = fast->next->next;
    }
    return slow;
}


Flight* merge(Flight* left, Flight* right, int option)
{
    if (!left) return right;
    if (!right) return left;

    Flight* result = nullptr;
    bool condition;
    switch (option)
    {
        case 1: condition = (left->id <= right->id); break;
        case 2: condition = (left->price <= right->price); break;
        case 3: condition = (left->destination <= right->destination); break;
        default: condition = (left->id <= right->id); // Default to ID sort
    }

    if (condition)
    {
        result = left;
        result->next = merge(left->next, right, option);
    }
    else
    {
        result = right;
        result->next = merge(left, right->next, option);
    }
    return result;
}

Flight* mergeSort(Flight* currentHead, int option)
{
    if (!currentHead || !currentHead->next) return currentHead;

    Flight* mid = findMid(currentHead);
    Flight* right = mid->next;
    mid->next = nullptr;

    Flight* leftSorted = mergeSort(currentHead, option);
    Flight* rightSorted = mergeSort(right, option);

    return merge(leftSorted, rightSorted, option);
}

void sortFlights(int option)
{
    if (head == nullptr) {
        cout << "No flights to sort." << endl;
        return;
    }
    head = mergeSort(head, option);
    cout << "Flights sorted successfully.\n";
}

// ======================= MENUS =======================

void displayAdminMenu()
{
    int choice;
    while (true)
    {
        cout << "\n=================================================================================================\n";
        cout << setw(60) << "ADMIN PORTAL\n";
        cout << "=================================================================================================\n\n";
        cout << left << setw(50) << "   1. Add Flight" << "2. Display All Flights\n";
        cout << left << setw(50) << "   3. Delete Flight" << "4. Update Flight\n";
        cout << left << setw(50) << "   5. Search Flight" << "6. Sort Flights\n";
        cout << left << setw(50) << "   7. Add Travel Package" << "8. View All Packages\n";
        cout << left << setw(50) << "   9. Add Promo Code" << "10. Show PromoCodes\n";
        cout << left << setw(50) << "   11. Delete Promo Code" << "12. Show all users\n";
        cout << left << setw(50) << "   0. Logout\n\n" ;
        cout << "Enter your choice: ";
        while (!(cin >> choice)) {
            cout << "Invalid input. Please enter a number: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        switch(choice) {
            case 1: addFlight(); break;
            case 2: displayFlights(); break;
            case 3: {

                displayFlights();

                int id;
                cout << "Enter Flight ID to delete: ";
                while (!(cin >> id) || id <= 0) {
                    cout << "Invalid input. Please enter a valid positive flight ID: ";
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                }
                deleteFlight(id);
                break;
            }
            case 4: {
                int id;
                cout << "Enter Flight ID to update: ";
                while (!(cin >> id) || id <= 0) {
                    cout << "Invalid input. Please enter a valid positive flight ID: ";
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                }

                updateFlight(id);
                break;
            }
            case 5: {
                int id;
                cout << "Enter Flight ID to search: ";
                while (!(cin >> id) || id <= 0) {
                    cout << "Invalid input. Please enter a positive integer: ";
                    cin.clear(); // clear fail state
                    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // discard invalid input
}
                searchFlight(id);
                break;
            }
            case 6: {
                int sortOption;
                cout << "Sort by:\n1. ID (Ascending)\n2. Price (Ascending)\n3. Destination (Alphabetical)\nChoose: ";
                while (!(cin >> sortOption) || sortOption < 1 || sortOption > 3) {
                cout << "Invalid input. Please enter a number between 1 and 3: ";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }

            sortFlights(sortOption);
                displayFlights();
                break;
            }
            case 7: {
    int id;
    string name, dest, departurePlace; // Add departurePlace
    double price;

    cout << "--- Add New Travel Package ---\n";

    // Validate ID
    cout << "Enter Package ID (positive number): ";
    while (!(cin >> id) || id <= 0) {
        cout << "Invalid input. Enter a positive integer for Package ID: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    // Check for duplicate ID
    if (isDuplicatePackageId(packageTreeRoot, id)) {
        cout << "A package with this ID already exists. Cannot insert duplicate.\n";
        break;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clear buffer before getline

    // Validate Name
    cout << "Enter Package Name: ";
    getline(cin, name);
    while (name.empty()) {
        cout << "Package name cannot be empty. Enter again: ";
        getline(cin, name);
    }

    // Validate Destination
    cout << "Enter Destination: ";
    getline(cin, dest);
    while (dest.empty()) {
        cout << "Destination cannot be empty. Enter again: ";
        getline(cin, dest);
    }

    // Validate Departure Place // NEW BLOCK
    cout << "Enter Departure Place: ";
    getline(cin, departurePlace);
    while (departurePlace.empty()) {
        cout << "Departure place cannot be empty. Enter again: ";
        getline(cin, departurePlace);
    }

    // Validate Price
    cout << "Enter Price: ";
    while (!(cin >> price) || price <= 0) {
        cout << "Invalid input. Enter a positive price: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    packageTreeRoot = insertPackage(packageTreeRoot, id, name, dest, departurePlace, price); // UPDATED
    cout << "\nPackage added successfully!\n";
    break;
}

            case 8:
                system("cls");
                cout << "--- Travel Packages (Sorted by Price) ---\n\n";
                cout << left << setw(10) << "ID" << setw(25) << "Package Name" << setw(20) << "Destination" << setw(20) << "Departure" << "Price" << endl;
                cout << string(90, '-') << endl;
                if (packageTreeRoot == nullptr) {
                    cout << "No packages available.\n";
                } else {
                    viewPackagesInOrder(packageTreeRoot);
                }
                cout << string(90, '-') << endl;
                system("pause");
                break;
            case 9:{
            string code;
            double discount;
            int minBookings, maxBookings;

            // --- Input and validate promo code ---
            cout << "Enter promo code (no spaces): ";
            cin >> code;
            while (code.empty() || code.find(' ') != string::npos) {
                cout << "Invalid code. Promo code must not be empty or contain spaces: ";
                cin >> code;
            }

            // --- Input and validate discount ---
            cout << "Enter discount percentage : ";
            while (!(cin >> discount) || discount < 0 || discount > 100) {
                cout << "Invalid discount. Enter a value between 0 and 100: ";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }

            // --- Input and validate min bookings ---
            cout << "Enter minimum bookings required: ";
            while (!(cin >> minBookings) || minBookings < 0) {
                cout << "Invalid input. Enter 0 or a positive number: ";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }

            // --- Input and validate max bookings ---
            cout << "Enter maximum bookings allowed (-1 for no limit): ";
            while (!(cin >> maxBookings) || (maxBookings != -1 && maxBookings < minBookings)) {
                cout << "Invalid input. Must be -1 or a number >= minimum bookings (" << minBookings << "): ";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }

            if (findPromoCode(code)) {
                cout << "Promo code already exists. Try a different code.\n";
                break;
            }

            addPromoCodeWithSave(code, discount, minBookings, maxBookings);
            break;
        }

            case 10:{
                showPromoCodes();
                break;}
            case 11:{
                string code;
                 cout << "Enter promo code to delete: ";
                cin >> code;
                deletePromoCode(code);
                break;}
            case 12:
                cout << "\n--- Passenger Users ---\n";
                displayUsers(passengerUsers);
                system("pause");
                system("cls");
                break;
            case 0:
                cout << "Logging out from Admin Portal...\n";
                return;
            default:
                cout << "Invalid choice. Please try again.\n";
        }
    }
}


// ======================= FLIGHT BOOKING PROCESS =======================

void displaySeatingChart(Flight* flight)
{
    if (flight->seatingChart == nullptr)
    {
        cout << "Seating chart not initialized for this flight.\n";
        return;
    }
    cout << "\n*** Seating Chart (O=Open, X=Booked) ***\n";
    cout << "    ";
    for (int j = 0; j < flight->columns; ++j) {
        cout << setw(2) << j + 1;
    }
    cout << "\n";
    cout << "   " << string(flight->columns * 2, '-') << "\n";

    for (int i = 0; i < flight->rows; ++i)
    {
        cout << setw(2) << i + 1 << " |";
        for (int j = 0; j < flight->columns; ++j)
            cout << flight->seatingChart[i][j] << " ";
        cout << "\n";
    }
}

bool bookSeat(Flight* flight, int row, int col)
{
    if (flight->seatingChart[row][col] == 'O')
    {
        flight->seatingChart[row][col] = 'X';
        return true;
    }
    else
    {
        cout << "Seat (" << row + 1 << ", " << col + 1 << ") is already booked. Choose another.\n";
        return false;
    }
}

Booking* addBooking(int flightId, const string& name, int seatsBooked, double totalPaid)
{
    Booking* newBooking = new Booking{nextBookingId++, flightId, seatsBooked, name, totalPaid};
    newBooking->next = bookingListHead;
    bookingListHead = newBooking;
    cout << "Booking confirmed (ID: " << newBooking->bookingId << ").\n";
    return newBooking;
}


void bookFlight()
{
    if (!head)
    {
        cout << "No flights available to book.\n";
        return;
    }

    displayFlights();
    char sortChoice;
    cout << "\nDo you want to sort flights first? (y/n): ";
    cin >> sortChoice;
    while (tolower(sortChoice) != 'y' && tolower(sortChoice) != 'n') {
    cout << "Invalid choice. Please enter 'y' or 'n': ";
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin >> sortChoice;
}
    if (tolower(sortChoice) == 'y')
    {
        int sortOption;
        cout << "Sort by:\n1. ID (Ascending)\n2. Price (Ascending)\n3. Destination (Alphabetical)\nChoose: ";
        while (!(cin >> sortOption) || sortOption < 1 || sortOption > 3)
        {
            cout << "Invalid input. Enter 1, 2 or 3: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        sortFlights(sortOption);
        system("cls");
        displayFlights();
    }

    int id;
    cout << "\nEnter the Flight ID you want to book: ";
    while (!(cin >> id) || id <= 0) {
        cout << "Invalid input. Please enter a valid positive Flight ID: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    Flight* flightToBook = findFlightById(id);

    if (!flightToBook)
    {
        cout << "Flight not found.\n";
        return;
    }

    if (flightToBook->seats <= 0)
    {
        cout << "Sorry, this flight is fully booked.\n";
        return;
    }

    int seatsToBook;
    cout << "Enter number of seats to book (Available: " << flightToBook->seats << "): ";
    while (!(cin >> seatsToBook) || seatsToBook <= 0 || seatsToBook > flightToBook->seats)
    {
        cout << "Invalid input. Enter a number between 1 and " << flightToBook->seats << ": ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clear buffer for getline

    double discount = 0.0;
    char promoChoice;
    cout << "Do you have a promo code? (y/n): ";
    cin >> promoChoice;
    while (tolower(promoChoice) != 'y' && tolower(promoChoice) != 'n') {
    cout << "Invalid input. Please enter 'y' or 'n': ";
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin >> promoChoice;
}

    if (tolower(promoChoice) == 'y') {
        int previousBookings = countPreviousBookings(::username);
        showPromoCodes();
        string enteredCode;
        cout << "Enter promo code: ";
        cin >> enteredCode;

               discount = applyPromoCode(enteredCode);
        if (discount > 0.0) {
            cout << "Promo code applied! You received " << discount << "% discount.\n";
        }

    }
    displaySeatingChart(flightToBook);
    cout << "\nPlease select your seats:\n";
    for (int i = 0; i < seatsToBook;)
    {
        int row, col;
        cout << "Seat #" << (i + 1) << " - Enter row: ";
        cin >> row;
        cout << "Seat #" << (i + 1) << " - Enter column: ";
        cin >> col;

        if (cin.fail() || row < 1 || row > flightToBook->rows || col < 1 || col > flightToBook->columns) {
            cout << "Invalid row or column. Please try again.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        if (bookSeat(flightToBook, row - 1, col - 1)) {
             i++;
        }
    }

    double totalCost = seatsToBook * flightToBook->price;
    double discountAmount = totalCost * (discount / 100.0);
    double finalCost = totalCost - discountAmount;
    flightToBook->seats -= seatsToBook;

    Booking* booking = addBooking(id, ::username, seatsToBook, finalCost);
    saveSeatingChart(flightToBook);
    saveAllFlightsToFile();

    // --- Receipt ---
    cout << fixed << setprecision(2);
    cout << "\n\t\t========== FLIGHT RECEIPT ==========" << endl;
    cout << "\t\tBooking ID: " << booking->bookingId << "\n";
    cout << "\t\tPassenger: " << ::username << "\n";
    cout << "\t\tFlight ID: " << flightToBook->id << " | Airline: " << flightToBook->airline << "\n";
    cout << "\t\tDestination: " << flightToBook->destination << "\n";
    cout << "\t\tDate: " << flightToBook->date << "\n";
    cout << "\t\tSeats Booked: " << seatsToBook << "\n";
    cout << "\t\t------------------------------\n";
    cout << "\t\tPrice per Seat: $" << flightToBook->price << "\n";
    cout << "\t\tSubtotal: $" << totalCost << "\n";
    if(discount > 0) {
        cout << "\t\tDiscount (" << discount << "%): -$" << discountAmount << "\n";
    }
    cout << "\t\tTotal Paid: $" << finalCost << "\n";
    cout << "\t\tStatus: " << flightToBook->status << "\n";
    cout << "\t\t==============================\n";

    ofstream outFile("bookings.txt", ios::app);
    outFile << booking->toString() << "\n";
    outFile.close();

}
// ======================= FLIGHT BOOKING MANAGEMENT =======================

void displayMyFlightBookings()
{
    ifstream inFile("bookings.txt");
    if (!inFile.is_open())
    {
        cout << "No flight bookings found.\n";
        return;
    }

    string line;
    cout << "\n\t\t\t\t========== MY FLIGHT BOOKINGS ==========\n";
    bool hasBookings = false;

    while (getline(inFile, line))
    {
        stringstream ss(line);
        string bookingID, flightID, passengerName, totalCost;
        // We only need a few fields for this check and display
        getline(ss, bookingID, '|');
        getline(ss, flightID, '|');
        getline(ss, passengerName, '|');

        if (passengerName == ::username) // Compare with globally logged-in user
        {
            hasBookings = true;
            // Now parse the rest for display
            string seatsBooked;
            getline(ss, seatsBooked, '|');
            getline(ss, totalCost, '|');

            Flight* f = findFlightById(stoi(flightID)); // Find flight details

            cout << "\t\t\t\t--------------------------------------\n";
            cout << "\t\t\t\tBooking ID: " << bookingID << "\n";
            cout << "\t\t\t\tPassenger: " << passengerName << "\n";
            if (f) { // Check if flight was found
                 cout << "\t\t\t\tFlight: " << f->id << " (" << f->airline << ") to " << f->destination << "\n";
                 cout << "\t\t\t\tDeparture: " << f->departure << " at " << f->departureTime << "\n";
            }
            cout << "\t\t\t\tSeats Booked: " << seatsBooked << "\n";
            cout << "\t\t\t\tTotal Cost: $" << fixed << setprecision(2) << stod(totalCost) << "\n";
        }
    }
    if (!hasBookings) {
        cout << "\n\t\t\t\tYou have no flight bookings.\n";
    }
    cout << "\t\t\t\t======================================" << endl;
    system("pause");
    inFile.close();
}


void cancelBookingPassenger()
{
    int targetBookingId;
    cout << "Enter the Booking ID to cancel: ";
    while(!(cin >> targetBookingId)) {
        cout << "Invalid input. Please enter a numeric Booking ID: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    ifstream inFile("bookings.txt");
    ofstream tempFile("temp.txt");
    if (!inFile || !tempFile)
    {
        cout << "Error opening files.\n";
        return;
    }

    bool bookingFound = false;
    string line;

    while (getline(inFile, line))
    {
        stringstream ss(line);
        string bookingIdStr, flightIdStr, passengerName, seatsBookedStr, totalPaidStr;
        getline(ss, bookingIdStr, '|');
        getline(ss, flightIdStr, '|');
        getline(ss, passengerName, '|');
        getline(ss, seatsBookedStr, '|');
        getline(ss, totalPaidStr, '|');


        if (stoi(bookingIdStr) == targetBookingId)
        {

            if (passengerName != ::username) {
                cout << "Error: You can only cancel your own bookings.\n";
                tempFile << line << "\n";
                continue;
            }

            bookingFound = true;


            Flight* flight = findFlightById(stoi(flightIdStr));
            if (flight)
            {
                flight->seats += stoi(seatsBookedStr);
            }
            cout << "Booking " << targetBookingId << " found and cancelled.\n";
            continue;
        }

        tempFile << line << "\n";
    }

    inFile.close();
    tempFile.close();

    remove("bookings.txt");
    rename("temp.txt", "bookings.txt");

    if (bookingFound)
    {
        Booking* temp = bookingListHead;
        Booking* prev = nullptr;
        while(temp != nullptr && temp->bookingId != targetBookingId) {
            prev = temp;
            temp = temp->next;
        }
        if(temp != nullptr) { // If found in the list
            if(prev == nullptr) { // It's the head node
                bookingListHead = temp->next;
            } else { // It's a middle or tail node
                prev->next = temp->next;
            }
            delete temp;
        }

        saveAllFlightsToFile(); // Persist the updated seat count
        cout << "Booking cancelled successfully and flight seats have been updated.\n";
    }
    else
    {
        cout << "Booking ID " << targetBookingId << " not found or does not belong to you.\n";
    }
}
void displayCancellationMenu() {
    int choice;
    cout << "\n--- Cancellation Menu ---" << endl;
    cout << "What type of booking would you like to cancel?" << endl;
    cout << "  1. A Flight Booking" << endl;
    cout << "  2. A Travel Package Booking" << endl;
    cout << "  0. Go Back to Main Menu" << endl;
    cout << "Enter your choice: ";

    while (!(cin >> choice) || choice < 0 || choice > 2) {
        cout << "Invalid input. Please enter 0, 1, or 2: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    switch (choice) {
        case 1:
            // This is the original logic for cancelling a flight
            displayMyFlightBookings();
            cancelBookingPassenger();
            break;
        case 2:
            // This calls the function to cancel a travel package
            cancelBookedPackage();
            break;
        case 0:
            // Simply return to the previous menu
            cout << "Returning to the main menu." << endl;
            break;
    }
}
void displayUserMenu()
{
    int choice;
    do
    {
        cout << "\n=================================================================================================\n";
        cout << setw(60) << "USER PORTAL (Logged in as: " << ::username << ")\n";
        cout << "=================================================================================================\n\n";
        cout << left << setw(50) << "   1. View All Flights" << "2. Search for a Flight\n";
        cout << left << setw(50) << "   3. Book a Flight" << "4. View My Flight Bookings\n";
        cout << left << setw(50) << "   5. Cancel a Flight Booking" << "6. View Travel Packages\n";
        cout << left << setw(50) << "   7. Book a Travel Package" << "8. View My Package Bookings\n";
        cout << left << setw(50) << "   9. Track a Flight" << "10. Check Flight Notifications\n";
        cout << left << setw(50) << "   11. View Tracking History" << "0. Logout\n\n";

        cout << "Enter your choice: ";
        while (!(cin >> choice)) {
            cout << "Invalid input. Please enter a number: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        switch (choice)
        {
        case 1: displayFlights(); break;
        case 2: {
        int id;
        cout << "Enter flight ID to search: ";
        while (!(cin >> id) || id <= 0) {
            cout << "Invalid input. Please enter a valid positive Flight ID: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // discard invalid input
        }
        searchFlight(id);

            break;
        }
        case 3: bookFlight(); break;
        case 4: displayMyFlightBookings(); break;
        case 5:
            displayCancellationMenu();
            break;
        case 6: {

            system("cls");
            cout << "--- Travel Packages (Sorted by Price) ---\n\n";
            cout << left << setw(10) << "ID" << setw(25) << "Package Name" << setw(20) << "Destination" << "Price" << endl;
            cout << string(70, '-') << endl;
            if (packageTreeRoot == nullptr) {
                cout << "No packages available.\n";
            } else {
                viewPackagesInOrder(packageTreeRoot);
            }
            cout << string(70, '-') << endl;
            system("pause");
            break;
        }
        case 7:
            cout << "--- Travel Packages (Sorted by Price) ---\n\n";
            cout << left << setw(10) << "ID" << setw(25) << "Package Name" << setw(20) << "Destination" << "Price" << endl;
            cout << string(70, '-') << endl;
            if (packageTreeRoot == nullptr) {
                cout << "No packages available.\n";
            } else {
                viewPackagesInOrder(packageTreeRoot);
            }
            cout << string(70, '-') << endl;
            bookPackageById(packageTreeRoot); break;
        case 8: showAllBookings(::username); break;
        case 9: {
            int id;
            cout << "Enter flight ID to track: ";
            while (!(cin >> id) || id <= 0) {
                cout << "Invalid input. Please enter a valid positive Flight ID: ";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
            trackFlights(id);

            break;
        }
        case 10: checkNotifications(); break;
        case 11: viewTrackHistory(); break;
        case 0:
            cout << "Logging out...\n";
            break;
        default:
            cout << "Invalid Choice!\n";
        }

    } while (choice != 0);
}
void displayRoleSelection()
{
    system("cls");
    cout << "\n\n\n\n";
    cout << "\t\t\t\t+--------------------------------------+\n";
    cout << "\t\t\t\t|              Select Role             |\n";
    cout << "\t\t\t\t+--------------------------------------+\n";
    cout << "\t\t\t\t|             1. Admin                 |\n";
    cout << "\t\t\t\t|             2. Passenger             |\n";
    cout << "\t\t\t\t+--------------------------------------+\n";
}
void displayRoleSelectionR()
{
    loadUsersFromFile("admin");

    system("cls");
    cout << "\n\n\n\n";
    cout << "\t\t\t\t+--------------------------------------+\n";
    cout << "\t\t\t\t|              Select Role             |\n";
    cout << "\t\t\t\t+--------------------------------------+\n";

    if (adminUsers == nullptr) {
    cout << "\t\t\t\t|             1. Admin                 |\n";
    } else {
    cout << "\t\t\t\t|         (Admin already exists)       |\n";
    }

    cout << "\t\t\t\t|             2. Passenger             |\n";
    cout << "\t\t\t\t+--------------------------------------+\n";
}


// ======================= Main Function =======================

// LOGIC FIX: Critical new function to load flight bookings into memory.
void loadFlightBookingsFromFile() {
    ifstream inFile("bookings.txt");
    if (!inFile) return;

    string line;
    int maxId = 1000;
    while(getline(inFile, line)) {
        stringstream ss(line);
        string bookingIdStr, flightIdStr, passengerName, seatsBookedStr, totalPaidStr;
        getline(ss, bookingIdStr, '|');
        getline(ss, flightIdStr, '|');
        getline(ss, passengerName, '|');
        getline(ss, seatsBookedStr, '|');
        getline(ss, totalPaidStr, '|');

        int bookingId = stoi(bookingIdStr);
        Booking* newBooking = new Booking{
            bookingId,
            stoi(flightIdStr),
            stoi(seatsBookedStr),
            passengerName,
            stod(totalPaidStr),
            nullptr
        };

        // Add to linked list
        newBooking->next = bookingListHead;
        bookingListHead = newBooking;

        // Keep track of the highest booking ID to avoid duplicates
        if (bookingId > maxId) {
            maxId = bookingId;
        }
    }
    nextBookingId = maxId + 1; // Ensure new bookings get a unique ID
    inFile.close();
}


int main()
{
    // --- Initial Data Loading ---

    loadUsersFromFile("admin");
    loadUsersFromFile("passenger");
    loadFlightsFromFile();
    packageTreeRoot = loadPackagesFromFile(); // Load BST and store in global root
    loadFlightBookingsFromFile(); // Load flight bookings into memory
    loadBookedPackagesFromFile(); // Load package bookings into memory
    loadPromoCodesFromFile();
   int choice;

    do
    {
        cout << "\n\n\t\t==============================================================================================\n";
        cout << "\t\t                     WELCOME TO THE AIRLINE RESERVATION SYSTEM                          \n";
        cout << "\t\t==============================================================================================\n\n";
        cout << "\t\t\t\t\t1. Register\n";
        cout << "\t\t\t\t\t2. Login\n";
        cout << "\t\t\t\t\t0. Exit\n";
        cout << "\n\t\t==============================================================================================\n";
        cout << "Enter your choice: ";

        while (!(cin >> choice)) {
            cout << "Invalid input. Please enter a number: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        switch (choice)
        {
        case 1: // Register
        {
            displayRoleSelectionR();
            int roleChoice;
            cout << "\nSelect Role: ";
            while (!(cin >> roleChoice)) {
                cout << "Invalid input. Please enter a number: ";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }

            if (roleChoice == 1) {
                registerUser("admin");
            } else if (roleChoice == 2) {
                registerUser("passenger");
            } else {
                cout << "Invalid Role Choice!\n";
            }
            system("pause");
            system("cls");
            break;
        }
        case 2: // Login
        {
            displayRoleSelection();
            int roleChoice;
            cout << "\nSelect Role: ";
            while (!(cin >> roleChoice)) {
                cout << "Invalid input. Please enter a number: ";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }

            if (roleChoice == 1) {
                role = "admin";
            } else if (roleChoice == 2) {
                role = "passenger";
            } else {
                cout << "Invalid Role Choice!\n";
                break;
            }

            cout << "Enter username: ";
            cin >> username;
            cout << "Enter password: ";
            cin >> password;

            if (loginUser(username, password, role)) {
                system("pause");
                system("cls");
                if (role == "admin") {
                    displayAdminMenu();
                } else {
                    displayUserMenu();
                }
            } else {
                cout << "Login failed. Please try again.\n";
            }
            system("pause");
            system("cls");
            break;
        }
        case 0:
            cout << "Exiting program. All data will be deallocated.\n";
            break;
        default:
            cout << "Invalid choice.\n";
            system("pause");
            system("cls");
        }
    } while (choice != 0);

    // --- Final Memory Cleanup ---
    cout << "Cleaning up all allocated memory..." << endl;
    cleanupFlights();
    cleanupUsers(adminUsers);
    cleanupUsers(passengerUsers);
    cleanupPromoCodes(promoCodeList);
    cleanupTravelPackages(packageTreeRoot);
    cleanupBookings();
    cleanupBookedPackages();
    cout << "Cleanup complete. Goodbye!" << endl;

    return 0;
}

