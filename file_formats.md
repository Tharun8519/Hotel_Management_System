# Data file formats

## rooms.txt: one room per line
    number,type,price_per_night,status
    101,Standard,1800,free
    103,Standard,1800,booked
status is free or booked. There is no header line in the file.

## bookings.txt: one current booking per line
    room,guest_name,phone,check_in,nights
    103,Mohit Rao M,0123403531,2026-12-05,3
Dates are YYYY-MM-DD. Guest names may contain spaces but never commas.

## Reading a file line by line
```cpp
#include <fstream>
#include <sstream>
#include <string>

std::ifstream in("rooms.txt");
std::string line;
while (std::getline(in, line)) {
    if (line.empty()) continue;
    std::stringstream ss(line);
    std::string number, type, price, status;
    std::getline(ss, number, ',');
    std::getline(ss, type, ',');
    std::getline(ss, price, ',');
    std::getline(ss, status, ',');
    // convert with std::stoi / std::stod inside try { } catch (...) { } and skip bad lines
}
```

## Saving after every change
Open the file with std::ofstream (this empties it), write every room or booking again, and close it.
Write the whole list each time: it is simple and keeps the file and the program in step.

If the files do not exist when the program starts (first run), start with an empty list or create the
default rooms, instead of crashing.

You may use another format (for example one field per line); describe it in your README.
