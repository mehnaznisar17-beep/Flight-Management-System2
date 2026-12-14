#include <iostream>
#include <string>
#include "flight.h"
using namespace std;

BSTNode* getBstRoot();
void setBstRoot(BSTNode* newRoot);
BSTNode* addToBST(BSTNode* curr, Flight flightData, bool &isDuplicate);
void changeStatusInBST(BSTNode* curr, int flightNo, string newStatus);
BSTNode* findInBST(BSTNode* curr, int flightNo);
void showBST(BSTNode* curr);

void enqueueQueue(Flight flightData);
bool dequeueQueue(Flight &removedFlight);
bool removeSpecificFromQueue(int flightNo, Flight &foundFlight);
void showQueue();
void enqueueDeparture(Flight flightData);
bool dequeueDeparture(Flight &depFlight);
void showDepartureQueue();

int getHeapCount();
void insertHeap(Flight flightData);
bool removeTopHeap(Flight &topFlight);
void showHeap();

bool hasReadyHangarFlight();
bool popReadyHangarFlight(Flight &outFlight);
void addReadyHangarFlight(Flight flightData);
void addLandedRecord(Flight flightData);
void addDepartedRecord(Flight flightData);
bool pushStack(Flight flightData);
bool releaseFromHangar(int targetNo, Flight &releasedFlight);
void showHangarStack();
void showAllLogs();
void pushUndo(string actionName, int flightNum);
void popUndo();

int main() {
    int choice = 0;

    while (true) {
        cout << "\n=== AIRPORT FLIGHT SYSTEM ===\n";
        cout << "1. Add Flight\n";
        cout << "2. Upgrade Flight\n";
        cout << "3. Land Next Flight\n";
        cout << "4. Push Hangar\n";
        cout << "5. Release Hangar (to Departure Queue)\n";
        cout << "6. Display & Search BST\n";
        cout << "7. Undo\n";
        cout << "8. Takeoff Next Flight (from Departure Queue)\n";
        cout << "9. Exit\n";
        cout << "Choice: ";
        cin >> choice;

        if (choice == 1) {
            Flight f;
            cout << "Flight No: ";
            cin >> f.flightNo;
            if (findInBST(getBstRoot(), f.flightNo) != NULL) {
                cout << "Flight #" << f.flightNo << " already exists.\n";
                continue;
            }

            cout << "Airline (one word): ";
            cin >> f.airline;
            cout << "24-Hour Time (e.g. 932 for 9:32 AM, 1332 for 1:32 PM): ";
            cin >> f.arrivalTime;
            if (f.arrivalTime < 0 || f.arrivalTime > 2359) f.arrivalTime = 0;

            cout << "Condition (0=Normal, 1=Delay>120m, 2=VIP/Ambulance, 3=Weather, 4=LowFuel, 5=Medical, 6=Mayday): ";
            cin >> f.priorityLevel;
            if (f.priorityLevel < 0 || f.priorityLevel > 6) f.priorityLevel = 0;

            bool dup = false;
            if (f.priorityLevel >= 1 && f.priorityLevel <= 6) {
                f.status = "PriorityHeap";
                setBstRoot(addToBST(getBstRoot(), f, dup));
                insertHeap(f);
                pushUndo("Added priority flight", f.flightNo);
            } else {
                f.priorityLevel = 0;
                f.status = "LandingQueue";
                setBstRoot(addToBST(getBstRoot(), f, dup));
                enqueueQueue(f);
                pushUndo("Added normal flight", f.flightNo);
            }

        } else if (choice == 2) {
            int fNo, newP;
            cout << "Flight No in Landing Queue to upgrade: ";
            cin >> fNo;
            cout << "New Priority (1 to 6): ";
            cin >> newP;
            if (newP < 1) newP = 1;
            if (newP > 6) newP = 6;

            Flight upFlight;
            if (removeSpecificFromQueue(fNo, upFlight)) {
                upFlight.priorityLevel = newP;
                upFlight.status = "PriorityHeap";
                insertHeap(upFlight);
                changeStatusInBST(getBstRoot(), fNo, "PriorityHeap");
                pushUndo("Upgraded flight", fNo);
            } else {
                cout << "Flight #" << fNo << " not found in Landing Queue.\n";
            }

        } else if (choice == 3) {
            Flight landed;
            if (getHeapCount() > 0) {
                removeTopHeap(landed);
                landed.status = "Landed";
                addLandedRecord(landed);
                changeStatusInBST(getBstRoot(), landed.flightNo, "Landed");
                pushUndo("Landed priority flight", landed.flightNo);
            } else if (dequeueQueue(landed)) {
                landed.status = "Landed";
                addLandedRecord(landed);
                changeStatusInBST(getBstRoot(), landed.flightNo, "Landed");
                pushUndo("Landed normal flight", landed.flightNo);
            } else {
                cout << "No flights waiting to land.\n";
            }

        } else if (choice == 4) {
            Flight f;
            if (!popReadyHangarFlight(f)) {
                cout << "No landed flight waiting to push into Hangar.\n";
            } else {
                if (pushStack(f)) {
                    f.status = "Hangar";
                    changeStatusInBST(getBstRoot(), f.flightNo, "Hangar");
                    pushUndo("Pushed flight to Hangar", f.flightNo);
                } else {
                    addReadyHangarFlight(f);
                }
            }

        } else if (choice == 5) {
            int targetNo;
            cout << "Flight No to release from Hangar: ";
            cin >> targetNo;
            Flight rel;
            if (releaseFromHangar(targetNo, rel)) {
                rel.status = "DepartureQueue";
                enqueueDeparture(rel);
                changeStatusInBST(getBstRoot(), rel.flightNo, "DepartureQueue");
                pushUndo("Released flight to Departure Queue", rel.flightNo);
            }

        } else if (choice == 6) {
            int sNo;
            cout << "Search Flight No in BST (0 to skip): ";
            cin >> sNo;
            if (sNo != 0) {
                BSTNode* found = findInBST(getBstRoot(), sNo);
                if (found != NULL) {
                    cout << "Found #" << found->f.flightNo << " | " << found->f.airline
                         << " | Time: " << found->f.arrivalTime
                         << " | Status: " << found->f.status << "\n";
                } else {
                    cout << "Flight #" << sNo << " not found in BST.\n";
                }
            }
            showHeap();
            showQueue();
            showHangarStack();
            showDepartureQueue();
            showAllLogs();
            cout << "BST (Sorted by Flight No):\n";
            showBST(getBstRoot());

        } else if (choice == 7) {
            popUndo();

        } else if (choice == 8) {
            Flight tookOff;
            if (dequeueDeparture(tookOff)) {
                tookOff.status = "Departed";
                addDepartedRecord(tookOff);
                changeStatusInBST(getBstRoot(), tookOff.flightNo, "Departed");
                pushUndo("Flight took off", tookOff.flightNo);
            }

        } else if (choice == 9) {
            cout << "Goodbye and best of luck tomorrow!\n";
            break;
        } else {
            cout << "Invalid choice.\n";
        }
    }

    return 0;
}
