تمام، ده نفس الكود بتاع جزئك بس بالانجلش كله:
#include <iostream>
#include <queue>
#include <string>
#include <map>
using namespace std;

// ===== My Part: Smart Parking =====

struct Car {
    string plate;
    int spot;
    string type;
};

map<string, Car> parkedCars; // Stores parked cars - BST for fast search
queue<string> waitingQueue; // Waiting queue
bool spots[25] = {false}; // 24 spots, from 1 to 24
int totalSpots = 24;

// Park function - finds first free spot
void parkCar(string plate, string type = "Regular") {
    int freeSpot = -1;
    for (int i = 1; i <= totalSpots; i++) {
        if (!spots[i]) {
            freeSpot = i;
            break;
        }
    }

    if (freeSpot != -1) {
        spots[freeSpot] = true;
        parkedCars[plate] = {plate, freeSpot, type};
        cout << "Car " << plate << " parked in spot " << freeSpot << endl;
    } else {
        // Garage is full -> add to queue
        waitingQueue.push(plate);
        cout << "Garage is full! Car " << plate << " is waiting in queue, number " << waitingQueue.size() << endl;
    }
}

// Exit function - when a spot becomes free, call the next car in queue
void exitCar(string plate) {
    if (parkedCars.find(plate) == parkedCars.end()) {
        cout << "This car is not in the garage" << endl;
        return;
    }

    int freedSpot = parkedCars[plate].spot;
    spots[freedSpot] = false;
    parkedCars.erase(plate);
    cout << "Car " << plate << " left spot " << freedSpot << endl;
    cout << "Spot " << freedSpot << " is now free" << endl;

    // The important part:
    // As soon as a spot is free, call the first car in the queue
    if (!waitingQueue.empty()) {
        string nextPlate = waitingQueue.front(); // Get first car
        waitingQueue.pop(); // Remove it from queue
        cout << "Next car " << nextPlate << ", please come in, a spot is free!" << endl;
        parkCar(nextPlate); // Park it
    }
}

void showParking() {
    cout << "\n--- Garage Status ---\n";
    for (int i = 1; i <= totalSpots; i++) {
        cout << "Spot " << i << " : " << (spots[i] ? "Occupied" : "Free") << endl;
    }
    cout << "Waiting in queue: " << waitingQueue.size() << " cars" << endl;
    cout << "--------------------\n";
}

void searchCar(string plate) {
    if (parkedCars.find(plate) != parkedCars.end()) {
        cout << "Car " << plate << " is parked in spot " << parkedCars[plate].spot << endl;
    } else {
        cout << "This car is not in the garage" << endl;
    }
}

int main() {
    int choice;
    string plate, type;

    while (true) {
        cout << "\n===== Smart Mall Parking =====\n";
        cout << "1. Park Car\n";
        cout << "2. Remove Car\n";
        cout << "3. Show Parking\n";
        cout << "4. Search Car\n";
        cout << "0. Exit\n";
        cout << "Choose: ";
        cin >> choice;

        if (choice == 1) {
            cout << "Enter plate number: ";
            cin >> plate;
            parkCar(plate);
        }
        else if (choice == 2) {
            cout << "Enter plate number to exit: ";
            cin >> plate;
            exitCar(plate);
        }
        else if (choice == 3) {
            showParking();
        }
        else if (choice == 4) {
            cout << "Enter plate number to search: ";
            cin >> plate;
            searchCar(plate);
        }
        else if (choice == 0) {
            break;
        }
        else {
            cout << "Invalid choice!" << endl;
        }
    }
    return 0;
}

خديه Copy وحطيه في الفيجوال ستوديو، هيشتغل على طول.
