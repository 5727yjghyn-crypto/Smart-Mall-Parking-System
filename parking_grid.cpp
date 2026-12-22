#include <iostream>
#include <vector>
#include <stack>
#include <string>

using namespace std;

struct CarInfo {
    string plate;
    int floor;
    int row;
    int col;
    int entryTime;
};

struct ParkAction {
    int floor;
    int row;
    int col;
    string plate;
};

class ParkingGrid {
private:
    int floors;
    int rows;
    int cols;

    vector<vector<vector<string>>> grid;
    stack<ParkAction> undoStack;

    bool inBounds(int f, int r, int c) const {
        return f >= 0 && f < floors &&
               r >= 0 && r < rows &&
               c >= 0 && c < cols;
    }

public:

    ParkingGrid(int f = 2, int r = 3, int c = 4)
        : floors(f), rows(r), cols(c),
          grid(f, vector<vector<string>>(r, vector<string>(c, "E"))) {}

    int getFloors() const { return floors; }
    int getRows() const { return rows; }
    int getCols() const { return cols; }

    bool freeSpot(int f, int r, int c) const {
        return inBounds(f, r, c) && grid[f][r][c] == "E";
    }

    string getSpot(int f, int r, int c) const {
        if (!inBounds(f, r, c)) return "";
        return grid[f][r][c];
    }

    bool isFull() const {
        for (int f = 0; f < floors; ++f) {
            for (int r = 0; r < rows; ++r) {
                for (int c = 0; c < cols; ++c) {
                    if (grid[f][r][c] == "E") return false;
                }
            }
        }
        return true;
    }


    bool setSpotDirect(const string& plate, int f, int r, int c) {
        if (!inBounds(f, r, c)) return false;
        grid[f][r][c] = plate;
        return true;
    }

    bool clearSpotDirect(int f, int r, int c) {
        if (!inBounds(f, r, c)) return false;
        grid[f][r][c] = "E";
        return true;
    }

    void seedInitialCars() {
        if (inBounds(0, 0, 1)) grid[0][0][1] = "EGY101";
        if (inBounds(0, 1, 0)) grid[0][1][0] = "EGY202";
        if (inBounds(1, 0, 2)) grid[1][0][2] = "EGY303";
        if (inBounds(1, 2, 3)) grid[1][2][3] = "EGY404";
    }

    bool parkCar(const string& plate, int f, int r, int c, bool recordUndo = true) {
        if (!freeSpot(f, r, c)) {
            cout << "Spot is not available (occupied or out of bounds).\n";
            return false;
        }
        grid[f][r][c] = plate;
        if (recordUndo) {
            undoStack.push({f, r, c, plate});
        }
        cout << "Parked [" << plate << "] at (" << f << "," << r << "," << c << ")\n";
        return true;
    }

    bool parkCarAuto(const string& plate, int& outF, int& outR, int& outC) {
        for (int f = 0; f < floors; ++f) {
            for (int r = 0; r < rows; ++r) {
                for (int c = 0; c < cols; ++c) {
                    if (grid[f][r][c] == "E") {
                        outF = f; outR = r; outC = c;
                        return parkCar(plate, f, r, c, true);
                    }
                }
            }
        }
        cout << "Lot is FULL.\n";
        return false;
    }

    bool moveCar(int f1, int r1, int c1, int f2, int r2, int c2) {
        if (!inBounds(f1, r1, c1) || !inBounds(f2, r2, c2)) {
            cout << "Invalid source or destination coordinates.\n";
            return false;
        }
        if (grid[f1][r1][c1] == "E") {
            cout << "Source spot is already E.\n";
            return false;
        }
        if (grid[f2][r2][c2] != "E") {
            cout << "Destination spot is occupied by: " << grid[f2][r2][c2] << "\n";
            return false;
        }
        string plate = grid[f1][r1][c1];
        grid[f2][r2][c2] = plate;
        grid[f1][r1][c1] = "E";
        cout << "Moved [" << plate << "] from (" << f1 << "," << r1 << "," << c1
             << ") to (" << f2 << "," << r2 << "," << c2 << ")\n";
        return true;
    }

    bool undoLastPark() {
        if (undoStack.empty()) {
            cout << "Nothing to undo.\n";
            return false;
        }
        ParkAction last = undoStack.top();
        undoStack.pop();
        if (inBounds(last.floor, last.row, last.col) &&
            grid[last.floor][last.row][last.col] == last.plate) {
            grid[last.floor][last.row][last.col] = "E";
            cout << "Undid park of [" << last.plate << "] at ("
                 << last.floor << "," << last.row << "," << last.col << ")\n";
            return true;
        }
        cout << "Could not undo: spot state changed.\n";
        return false;
    }

    void displayParkingMap(int targetFloor = -1, int hiF = -1, int hiR = -1, int hiC = -1) const {
        int startF = (targetFloor == -1) ? 0 : targetFloor;
        int endF   = (targetFloor == -1) ? floors - 1 : targetFloor;

        if (startF < 0 || endF >= floors) {
            cout << "Invalid floor.\n";
            return;
        }

        for (int f = startF; f <= endF; ++f) {
            cout << "--- Floor " << f << " Map ---\n";
            for (int r = 0; r < rows; ++r) {
                for (int c = 0; c < cols; ++c) {
                    string cell;
                    if (grid[f][r][c] == "E") {
                        cell = "[E]";
                    } else if (f == hiF && r == hiR && c == hiC) {
                        cell = "[★]";
                    } else {
                        cell = "[X]";
                    }
                    cout << cell << "\t";
                }
                cout << "\n";
            }
        }
    }
};

int main() {
    ParkingGrid lot(2, 3, 4);
    lot.seedInitialCars();

    int choice;
    while (true) {
        cout << "\n=== Smart Mall Parking - Member 1 (3D Vector + Stack) ===\n";
        cout << "1. Park Car (Manual spot)\n";
        cout << "2. Park Car (First E spot)\n";
        cout << "3. Move Car to another E spot\n";
        cout << "4. Undo Last Park\n";
        cout << "5. Display Parking Map (Single Floor or All)\n";
        cout << "6. Check if Full\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Please enter a valid number.\n";
            continue;
        }

        if (choice == 0) break;

        if (choice == 1) {
            string plate;
            int f, r, c;
            cout << "Plate: ";
            cin >> plate;
            cout << "Floor, Row, Col: ";
            cin >> f >> r >> c;
            lot.parkCar(plate, f, r, c);
        } else if (choice == 2) {
            string plate;
            int f, r, c;
            cout << "Plate: ";
            cin >> plate;
            lot.parkCarAuto(plate, f, r, c);
        } else if (choice == 3) {
            int f1, r1, c1, f2, r2, c2;
            cout << "From Floor, Row, Col: ";
            cin >> f1 >> r1 >> c1;
            cout << "To Floor, Row, Col: ";
            cin >> f2 >> r2 >> c2;
            lot.moveCar(f1, r1, c1, f2, r2, c2);
        } else if (choice == 4) {
            lot.undoLastPark();
        } else if (choice == 5) {
            int fl;
            cout << "Floor (-1 for ALL, or 0-" << lot.getFloors() - 1 << "): ";
            cin >> fl;
            lot.displayParkingMap(fl);
        } else if (choice == 6) {
            cout << (lot.isFull() ? "Lot is FULL.\n" : "E spots available.\n");
        } else {
            cout << "Invalid choice.\n";
        }
    }
    return 0;
}
