#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <limits>
#include <termios.h> // For password masking
#include <unistd.h>  // For password masking

using namespace std;

class AuditoriumBookingSystem {
private:
    struct Booking {
        string name;
        string date;
        string time;
        int seats;
    };

    struct User {
        string username;
        string password;
    };

    vector<Booking> bookings;
    vector<User> users;
    string currentUser;

    // Function to mask password input
    string getMaskedPassword() {
        termios oldt;
        tcgetattr(STDIN_FILENO, &oldt);
        termios newt = oldt;
        newt.c_lflag &= ~ECHO;
        tcsetattr(STDIN_FILENO, TCSANOW, &newt);

        string password;
        getline(cin, password);

        tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
        return password;
    }

    void saveUsers() {
        ofstream file("users.txt");
        if (!file.is_open()) {
            cerr << "❌ Error: Unable to save users!" << endl;
            return;
        }
        for (const auto& user : users) {
            file << user.username << " " << user.password << endl;
        }
        file.close();
    }

    void loadUsers() {
        ifstream file("users.txt");
        if (!file.is_open()) {
            cerr << "⚠ No users file found. A new one will be created." << endl;
            return;
        }
        User user;
        while (file >> user.username >> user.password) {
            users.push_back(user);
        }
        file.close();
    }

    void saveBookings() {
        ofstream file("bookings.txt");
        if (!file.is_open()) {
            cerr << "❌ Error: Unable to save bookings!" << endl;
            return;
        }
        for (const auto& booking : bookings) {
            file << booking.name << " " << booking.date << " " << booking.time << " " << booking.seats << endl;
        }
        file.close();
    }

    void loadBookings() {
        ifstream file("bookings.txt");
        if (!file.is_open()) {
            cerr << "⚠ No bookings file found. A new one will be created." << endl;
            return;
        }
        Booking booking;
        while (file >> booking.name >> booking.date >> booking.time >> booking.seats) {
            bookings.push_back(booking);
        }
        file.close();
    }

    bool isBookingConflict(const string& date, const string& time) {
        for (const auto& booking : bookings) {
            if (booking.date == date && booking.time == time) {
                return true;
            }
        }
        return false;
    }

    void registerUser() {
        User user;
        cout << "\n👤 Enter username: ";
        cin >> user.username;

        // Check if username already exists
        for (const auto& u : users) {
            if (u.username == user.username) {
                cout << "❌ Username already exists!" << endl;
                return;
            }
        }

        cout << "🔑 Enter password: ";
        cin.ignore(); // Clear input buffer
        user.password = getMaskedPassword();

        users.push_back(user);
        saveUsers();
        cout << "✅ Registration successful!" << endl;
    }

    bool loginUser() {
        string username, password;
        cout << "\n👤 Enter username: ";
        cin >> username;
        cout << "🔑 Enter password: ";
        cin.ignore(); // Clear input buffer
        password = getMaskedPassword();

        for (const auto& user : users) {
            if (user.username == username && user.password == password) {
                currentUser = username;
                cout << "✅ Login successful!" << endl;
                return true;
            }
        }
        cout << "❌ Invalid credentials!" << endl;
        return false;
    }

    void forgotPassword() {
        string username;
        cout << "\n🔍 Enter your username: ";
        cin >> username;
        for (const auto& user : users) {
            if (user.username == username) {
                cout << "🔑 Your password is: " << user.password << endl;
                return;
            }
        }
        cout << "❌ User not found!" << endl;
    }

    void bookAuditorium() {
        Booking booking;
        cout << "\n🎭 Enter event name: ";
        cin.ignore();
        getline(cin, booking.name);

        cout << "📅 Enter date (YYYY-MM-DD): ";
        cin >> booking.date;

        cout << "⏰ Enter time (HH:MM): ";
        cin >> booking.time;

        if (isBookingConflict(booking.date, booking.time)) {
            cout << "❌ Time slot already booked!" << endl;
            return;
        }

        cout << "🪑 Enter number of seats: ";
        while (!(cin >> booking.seats) || booking.seats <= 0) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "❌ Invalid input. Please enter a positive number: ";
        }

        bookings.push_back(booking);
        saveBookings();
        cout << "✅ Booking successful!" << endl;
    }

    void viewBookings() {
        if (bookings.empty()) {
            cout << "\n📜 No bookings found!" << endl;
            return;
        }

        cout << "\n📜 Current Bookings:\n";
        for (const auto& booking : bookings) {
            cout << "🎭 Event: " << booking.name << " | 📅 Date: " << booking.date << " | ⏰ Time: " << booking.time << " | 🪑 Seats: " << booking.seats << endl;
        }
    }

    void editBooking() {
        string name;
        cout << "\n✏ Enter event name to edit: ";
        cin.ignore();
        getline(cin, name);

        for (auto& booking : bookings) {
            if (booking.name == name) {
                cout << "📅 New date (YYYY-MM-DD): ";
                cin >> booking.date;

                cout << "⏰ New time (HH:MM): ";
                cin >> booking.time;

                if (isBookingConflict(booking.date, booking.time)) {
                    cout << "❌ Time slot already booked!" << endl;
                    return;
                }

                cout << "🪑 New number of seats: ";
                while (!(cin >> booking.seats) || booking.seats <= 0) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "❌ Invalid input. Please enter a positive number: ";
                }

                saveBookings();
                cout << "✅ Booking updated!" << endl;
                return;
            }
        }
        cout << "❌ Booking not found!" << endl;
    }

    void deleteBooking() {
        string name;
        cout << "\n🗑 Enter event name to delete: ";
        cin.ignore();
        getline(cin, name);

        auto it = remove_if(bookings.begin(), bookings.end(), [&](Booking& b) { return b.name == name; });
        if (it != bookings.end()) {
            bookings.erase(it, bookings.end());
            saveBookings();
            cout << "✅ Booking deleted!" << endl;
        } else {
            cout << "❌ Booking not found!" << endl;
        }
    }

    void searchBooking() {
        string name;
        cout << "\n🔍 Enter event name to search: ";
        cin.ignore();
        getline(cin, name);

        for (const auto& booking : bookings) {
            if (booking.name == name) {
                cout << "🎭 Event: " << booking.name << " | 📅 Date: " << booking.date << " | ⏰ Time: " << booking.time << " | 🪑 Seats: " << booking.seats << endl;
                return;
            }
        }
        cout << "❌ Booking not found!" << endl;
    }

    void dashboard() {
        int choice;
        do {
            cout<<"\n========== Dasboard ==========\n";
            cout << "\n🔹 1. Book Auditorium\n🔹 2. View Bookings\n🔹 3. Edit Booking\n🔹 4. Delete Booking\n🔹 5. Search Booking\n🔹 6. Logout\n🔹 7. Forgot Password\nEnter choice: ";
            while (!(cin >> choice) || choice < 1 || choice > 7) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "❌ Invalid choice. Please enter a number between 1 and 7: ";
            }

            switch (choice) {
                case 1: bookAuditorium(); break;
                case 2: viewBookings(); break;
                case 3: editBooking(); break;
                case 4: deleteBooking(); break;
                case 5: searchBooking(); break;
                case 6: cout << "👋 Logging out..." << endl; return;
                case 7: forgotPassword(); break;
            }
        } while (true);
    }

public:
    AuditoriumBookingSystem() {
        loadUsers();
        loadBookings();
    }

    void start() {
        int choice;
        do {
            cout << "\n========== Welcome to Auditorium Booking System ==========\n";
            cout << "\n🔷 1. Register\n🔷 2. Login\n🔷 3. Forgot Password\n🔷 4. Exit\nEnter choice: ";
            while (!(cin >> choice) || choice < 1 || choice > 4) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "❌ Invalid choice. Please enter a number between 1 and 4: ";
            }

            switch (choice) {
                case 1: registerUser(); break;
                case 2: if (loginUser()) dashboard(); break;
                case 3: forgotPassword(); break;
                case 4: return;
            }
        } while (true);
    }
};

int main() {
    AuditoriumBookingSystem system;
    system.start();
    return 0;
}
