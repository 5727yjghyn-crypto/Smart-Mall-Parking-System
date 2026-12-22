#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

// 1. Car Data Structure & Hash Map
struct CarInfo {
    string plateNumber;
    int floor;
    int row;
    int col;
    int entryHour;
};

unordered_map<string, CarInfo> carDatabase;

// 2. Integration Helper Functions (Add, Remove, Get)
void addCarToDatabase(const string& plate, int floor, int row, int col, int hour) {
    CarInfo newCar = {plate, floor, row, col, hour};
    carDatabase[plate] = newCar;
}

void removeCarFromDatabase(const string& plate) {
    carDatabase.erase(plate);
}

bool getCarInfo(const string& plate, CarInfo& outCar) {
    auto it = carDatabase.find(plate);
    if (it != carDatabase.end()) {
        outCar = it->second;
        return true;
    }
    return false;
}

// 3. Instant Car Search & Map Highlight Function
void findMyCar(const string& plate, const vector<vector<vector<string>>>& parkingGrid) {
    auto it = carDatabase.find(plate);

    if (it == carDatabase.end()) {
        cout << "\n[!] Sorry, car with plate (" << plate << ") was not found in the garage!\n";
        return;
    }

    CarInfo car = it->second;

    cout << "\n========================================\n";
    cout << "        CAR FOUND! (O(1) Search)        \n";
    cout << "========================================\n";
    cout << "Plate Number : " << car.plateNumber << "\n";
    cout << "Location     : Floor " << car.floor + 1 
         << ", Row " << car.row + 1 
         << ", Column " << car.col + 1 << "\n";
    cout << "Entry Time   : " << car.entryHour << ":00\n";
    cout << "----------------------------------------\n";
    cout << "Garage Map ([ * ] marks your car):\n\n";

    int floors = parkingGrid.size();
    int rows = parkingGrid[0].size();
    int cols = parkingGrid[0][0].size();

    for (int f = 0; f < floors; f++) {
        cout << "--- Floor " << f + 1 << " ---\n";
        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                if (f == car.floor && r == car.row && c == car.col) {
                    cout << "[  *  ] ";
                } else if (parkingGrid[f][r][c] == "EMPTY") {
                    cout << "[     ] ";
                } else {
                    cout << "[  X  ] ";
                }
            }
            cout << "\n";
        }
        cout << "\n";
    }
    cout << "========================================\n";
}

// 4. Test Main Function (Remove this part only when merging with teammates)
int main() {
    vector<vector<vector<string>>> parkingGrid(2, vector<vector<string>>(3, vector<string>(3, "EMPTY")));

    // Test 1: Adding cars
    cout << "--- Test 1: Adding Cars to Hash Map ---\n";
    parkingGrid[0][1][2] = "ABC-123";
    addCarToDatabase("ABC-123", 0, 1, 2, 10);

    parkingGrid[1][0][1] = "XYZ-999";
    addCarToDatabase("XYZ-999", 1, 0, 1, 12);
    cout << "2 cars added successfully! Current Hash Map size: " << carDatabase.size() << "\n";

    // Test 2: Finding an existing car
    cout << "\n--- Test 2: Search for ABC-123 ---";
    findMyCar("ABC-123", parkingGrid);

    // Test 3: Getting car info (for exit cost calculation)
    CarInfo tempCar;
    if (getCarInfo("ABC-123", tempCar)) {
        cout << "\n--- Test 3: Get Info Success ---\n";
        cout << "Car " << tempCar.plateNumber << " entered at " << tempCar.entryHour << ":00\n";
    }

    // Test 4: Removing a car and searching for it again
    removeCarFromDatabase("ABC-123");
    parkingGrid[0][1][2] = "EMPTY";
    cout << "\n--- Test 4: Search after removing ABC-123 ---";
    findMyCar("ABC-123", parkingGrid);

    return 0;
}
