#include <iostream>
#include <string>
#include "flight.h"
using namespace std;

const int MAX_HANGAR = 4;
const int MAX_UNDO = 50;

struct LogNode {
    Flight f;
    LogNode* next;
};

Flight hangarArr[MAX_HANGAR];
int top = -1;

Flight tempArr[MAX_HANGAR];
int tempTop = -1;

LogNode* landedHead = NULL;         // History of all landed flights
LogNode* readyForHangarHead = NULL; // Landed flights waiting to push into hangar
LogNode* departedHead = NULL;       // History of flights that took off

string undoActionList[MAX_UNDO];
int undoFlightList[MAX_UNDO];
int undoTop = -1;

int getHangarTop() {
    return top;
}

bool hasReadyHangarFlight() {
    return (readyForHangarHead != NULL);
}

bool popReadyHangarFlight(Flight &outFlight) {
    if (readyForHangarHead == NULL) {
        return false;
    }
    LogNode* temp = readyForHangarHead;
    outFlight = temp->f;
    readyForHangarHead = readyForHangarHead->next;
    delete temp;
    return true;
}

void addReadyHangarFlight(Flight flightData) {
    LogNode* n = new LogNode;
    n->f = flightData;
    n->next = readyForHangarHead;
    readyForHangarHead = n;
}

void addLandedRecord(Flight flightData) {
    LogNode* n = new LogNode;
    n->f = flightData;
    n->next = landedHead;
    landedHead = n;

    addReadyHangarFlight(flightData);
}

void addDepartedRecord(Flight flightData) {
    LogNode* n = new LogNode;
    n->f = flightData;
    n->next = departedHead;
    departedHead = n;
}

bool pushStack(Flight flightData) {
    if (top >= MAX_HANGAR - 1) {
        cout << "Hangar Stack is FULL (" << MAX_HANGAR << "/" << MAX_HANGAR
             << ")! Flight #" << flightData.flightNo << " stays waiting for Hangar.\n";
        return false;
    }
    top++;
    hangarArr[top] = flightData;
    cout << "PUSHED Flight #" << flightData.flightNo << " onto Hangar Stack (top = " << top << ").\n";
    return true;
}

bool popStack(Flight &poppedFlight) {
    if (top < 0) {
        cout << "Hangar Stack is empty (top = -1).\n";
        return false;
    }
    poppedFlight = hangarArr[top];
    top--;
    cout << "POPPED Flight #" << poppedFlight.flightNo << " from TOP of Hangar Stack (top = " << top << ").\n";
    return true;
}

bool releaseFromHangar(int targetNo, Flight &releasedFlight) {
    if (top < 0) {
        cout << "Hangar Stack is empty.\n";
        return false;
    }

    int pos = -1;
    for (int i = top; i >= 0; i--) {
        if (hangarArr[i].flightNo == targetNo) {
            pos = i;
            break;
        }
    }

    if (pos == -1) {
        cout << "Flight #" << targetNo << " not found in Hangar.\n";
        return false;
    }

    tempTop = -1;

    while (top > pos) {
        Flight blocker;
        popStack(blocker);
        tempTop++;
        tempArr[tempTop] = blocker;
        cout << "  Moved blocker #" << blocker.flightNo << " to Temp Stack.\n";
    }

    popStack(releasedFlight);

    while (tempTop >= 0) {
        Flight backFlight = tempArr[tempTop];
        tempTop--;
        pushStack(backFlight);
    }

    return true;
}

void showHangarStack() {
    cout << "Hangar Stack [TOP -> BOTTOM]: ";
    if (top < 0) {
        cout << "Empty\n";
        return;
    }
    for (int i = top; i >= 0; i--) {
        cout << "#" << hangarArr[i].flightNo;
        if (i == top) cout << "(TOP)";
        cout << " | ";
    }
    cout << "\n";
}

void showLog(LogNode* head, string title) {
    cout << title << ": ";
    if (head == NULL) {
        cout << "Empty\n";
        return;
    }
    LogNode* curr = head;
    while (curr != NULL) {
        cout << "#" << curr->f.flightNo << " -> ";
        curr = curr->next;
    }
    cout << "END\n";
}

void showAllLogs() {
    showLog(readyForHangarHead, "Waiting for Hangar");
    showLog(landedHead, "Landed Log (History)");
    showLog(departedHead, "Departed Log (History)");
}

void pushUndo(string actionName, int flightNum) {
    if (undoTop < MAX_UNDO - 1) {
        undoTop++;
        undoActionList[undoTop] = actionName;
        undoFlightList[undoTop] = flightNum;
    }
}

void popUndo() {
    if (undoTop < 0) {
        cout << "Nothing to undo.\n";
        return;
    }
    cout << "Undo step: " << undoActionList[undoTop]
         << " (Flight #" << undoFlightList[undoTop] << ")\n";
    undoTop--;
}
