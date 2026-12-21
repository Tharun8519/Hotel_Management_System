#include <algorithm>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

class Room {
public:
    int number = 0;
    std::string type;
    double rate = 0.0;
    bool booked = false;

    int getNumber() const { return number; }
    const std::string& getType() const { return type; }
    double getRate() const { return rate; }
    bool isBooked() const { return booked; }
    void setBooked(bool value) { booked = value; }
};

class Booking {
public:
    int roomNumber = 0;
    std::string guestName;
    std::string gender;
    std::string phone;
    std::string checkInDate;
    int nights = 0;

    int getRoomNumber() const { return roomNumber; }
    const std::string& getGuestName() const { return guestName; }
    const std::string& getPhone() const { return phone; }
    int getNights() const { return nights; }
};

class Hotel {
public:
    bool load(const std::string& roomsFile, const std::string& bookingsFile);
    bool save(const std::string& roomsFile, const std::string& bookingsFile) const;
    void showFreeRooms() const;
    void bookRoom();
    void checkOut();
    void listBookings() const;

private:
    std::vector<Room> rooms;
    std::vector<Booking> bookings;

    Room* findRoom(int roomNumber) {
        for (auto& r : rooms) {
            if (r.number == roomNumber) return &r;
        }
        return nullptr;
    }

    const Room* findRoom(int roomNumber) const {
        for (const auto& r : rooms) {
            if (r.number == roomNumber) return &r;
        }
        return nullptr;
    }

    static std::string trim(const std::string& s) {
        const auto start = s.find_first_not_of(" \t\r\n");
        if (start == std::string::npos) return "";
        const auto end = s.find_last_not_of(" \t\r\n");
        return s.substr(start, end - start + 1);
    }
};

bool Hotel::load(const std::string& roomsFile, const std::string& bookingsFile) {
    rooms.clear();
    bookings.clear();

    std::ifstream rIn(roomsFile);
    if (!rIn.is_open()) {
        std::cerr << "Error: could not open " << roomsFile << "\n";
        return false;
    }

    std::string line;
    while (std::getline(rIn, line)) {
        line = trim(line);
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::string numStr, type, rateStr, statusStr;
        if (!std::getline(ss, numStr, ',')) continue;
        std::getline(ss, type, ',');
        std::getline(ss, rateStr, ',');
        std::getline(ss, statusStr, ',');

        Room r;
        r.number = std::stoi(trim(numStr));
        r.type = trim(type);
        r.rate = std::stod(trim(rateStr));
        std::string status = trim(statusStr);
        r.booked = (status == "1" || status == "booked" || status == "BOOKED" || status == "true");
        rooms.push_back(r);
    }

    std::ifstream bIn(bookingsFile);
    if (!bIn.is_open()) {
        std::cerr << "Error: could not open " << bookingsFile << "\n";
        return false;
    }

    while (std::getline(bIn, line)) {
        line = trim(line);
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::vector<std::string> fields;
        std::string cell;
        while (std::getline(ss, cell, ',')) {
            fields.push_back(trim(cell));
        }
        if (fields.size() < 5) continue;

        Booking b;
        b.roomNumber = std::stoi(fields[0]);
        b.guestName = fields[1];
        if (fields.size() >= 6) {
            b.gender = fields[2];
            b.phone = fields[3];
            b.checkInDate = fields[4];
            b.nights = std::stoi(fields[5]);
        } else {
            b.phone = fields[2];
            b.checkInDate = fields[3];
            b.nights = std::stoi(fields[4]);
        }
        bookings.push_back(b);

        if (Room* r = findRoom(b.roomNumber)) {
            r->setBooked(true);
        }
    }

    return true;
}

bool Hotel::save(const std::string& roomsFile, const std::string& bookingsFile) const {
    std::ofstream rOut(roomsFile);
    if (!rOut.is_open()) {
        std::cerr << "Error: could not write " << roomsFile << "\n";
        return false;
    }
    for (const auto& r : rooms) {
        rOut << r.number << "," << r.type << "," << r.rate << ","
             << (r.booked ? "booked" : "free") << "\n";
    }

    std::ofstream bOut(bookingsFile);
    if (!bOut.is_open()) {
        std::cerr << "Error: could not write " << bookingsFile << "\n";
        return false;
    }
    for (const auto& b : bookings) {
        bOut << b.roomNumber << "," << b.guestName << ",";
        if (!b.gender.empty()) {
            bOut << b.gender << ",";
        }
        bOut << b.phone << "," << b.checkInDate << "," << b.nights << "\n";
    }
    return true;
}

void Hotel::showFreeRooms() const {
    bool any = false;
    for (const auto& r : rooms) {
        if (!r.isBooked()) {
            std::cout << r.getNumber() << " | " << r.getType()
                      << " | " << std::fixed << std::setprecision(2) << r.getRate() << "\n";
            any = true;
        }
    }
    if (!any) {
        std::cout << "No free rooms available.\n";
    }
}

void Hotel::bookRoom() {
    int roomNum = 0;
    int nights = 0;
    std::string guest, phone, checkIn;

    std::cout << "Room number: ";
    if (!(std::cin >> roomNum)) {
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        std::cout << "Invalid room number.\n";
        return;
    }

    Room* room = findRoom(roomNum);
    if (!room) {
        std::cout << "Refused: room " << roomNum << " does not exist.\n";
        return;
    }
    if (room->isBooked()) {
        std::cout << "Refused: room " << roomNum << " is already booked.\n";
        return;
    }

    std::cout << "Nights: ";
    if (!(std::cin >> nights)) {
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        std::cout << "Invalid nights.\n";
        return;
    }
    if (nights < 1) {
        std::cout << "Refused: nights must be at least 1.\n";
        return;
    }

    std::cin.ignore(10000, '\n');
    std::cout << "Guest name: ";
    std::getline(std::cin, guest);
    std::cout << "Phone: ";
    std::getline(std::cin, phone);
    std::cout << "Check-in date (YYYY-MM-DD): ";
    std::getline(std::cin, checkIn);

    room->setBooked(true);
    Booking b;
    b.roomNumber = roomNum;
    b.guestName = trim(guest);
    b.phone = trim(phone);
    b.checkInDate = trim(checkIn);
    b.nights = nights;
    bookings.push_back(b);

    save("rooms.txt", "bookings.txt");
    std::cout << "Booked room " << roomNum << " for " << b.guestName << ".\n";
}

void Hotel::checkOut() {
    int roomNum = 0;
    std::cout << "Room number to check out: ";
    if (!(std::cin >> roomNum)) {
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        std::cout << "Invalid room number.\n";
        return;
    }

    Room* room = findRoom(roomNum);
    auto it = std::find_if(bookings.begin(), bookings.end(),
                           [roomNum](const Booking& b) { return b.getRoomNumber() == roomNum; });
    if (!room || it == bookings.end()) {
        std::cout << "No active booking found for room " << roomNum << ".\n";
        return;
    }

    const double total = room->getRate() * it->getNights();
    std::cout << std::fixed << std::setprecision(2)
              << "Bill for " << it->getGuestName()
              << " (Room " << roomNum << ", " << it->getNights()
              << " nights): " << total << "\n";

    bookings.erase(it);
    room->setBooked(false);
    save("rooms.txt", "bookings.txt");
}

void Hotel::listBookings() const {
    if (bookings.empty()) {
        std::cout << "No active bookings.\n";
        return;
    }
    for (const auto& b : bookings) {
        std::cout << "Room " << b.getRoomNumber()
                  << " | Guest: " << b.getGuestName()
                  << " | Phone: " << b.getPhone()
                  << " | Nights: " << b.getNights() << "\n";
    }
}

int main() {
    std::cout << "Hotel management\n";
    Hotel hotel;
    if (!hotel.load("rooms.txt", "bookings.txt")) {
        return 1;
    }

    while (true) {
        std::cout << "\n1 Show free rooms  2 Book a room  3 Check out and bill  4 List bookings  5 Exit\n"
                  << "Choice: ";
        int choice = 0;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            continue;
        }

        switch (choice) {
            case 1: hotel.showFreeRooms(); break;
            case 2: hotel.bookRoom(); break;
            case 3: hotel.checkOut(); break;
            case 4: hotel.listBookings(); break;
            case 5: return 0;
            default: std::cout << "Invalid choice.\n"; break;
        }
    }
}
