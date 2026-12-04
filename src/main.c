#include <stdio.h>
#include "ui.h"
#include "randgen.h"

#define TREE_MAX_NODES 15

void addPatient(Heap *h) {
    if (isFull(h)) {
        printf("Emergency room is full. Cannot admit more patients.\n");
        return;
    }
    Patient p;
    if (!readIntCancel("Enter patient ID (1-99999, 0/q to cancel): ", 1, 99999, &p.id)) {
        printf("Action cancelled.\n");
        return;
    }
    if (findIndex(h, p.id) != -1) {
        printf("A patient with ID %d is already in the queue.\n", p.id);
        return;
    }
    if (!readNameCancel(p.name)) {
        printf("Action cancelled.\n");
        return;
    }
    if (!readIntCancel("Enter age (0-120, q/Enter to cancel): ", 0, 120, &p.age)) {
        printf("Action cancelled.\n");
        return;
    }
    printPriorityGuide();
    if (!readIntCancel("Enter priority (1-5, 0/q to cancel): ", 1, 5, &p.priority)) {
        printf("Action cancelled.\n");
        return;
    }
    insertPatient(h, p);
    printf("Patient %s admitted with priority: %s.\n", p.name, levelName[p.priority]);
}

void treatNext(Heap *h) {
    Patient p;
    if (!extractMin(h, &p)) {
        printf("No patients waiting.\n");
        return;
    }
    printf("Now treating:\n");
    printHeader();
    printPatient(p);
    printTableFooter();
}

void viewNext(Heap *h) {
    Patient p;
    if (!peekMin(h, &p)) {
        printf("No patients waiting.\n");
        return;
    }
    printf("Next patient to be treated:\n");
    printHeader();
    printPatient(p);
    printTableFooter();
}

void searchPatient(Heap *h) {
    if (isEmpty(h)) {
        printf("No patients waiting.\n");
        return;
    }
    int id;
    if (!readIntCancel("Enter patient ID to search (0/q to cancel): ", 1, 99999, &id)) {
        printf("Action cancelled.\n");
        return;
    }
    int i = findIndex(h, id);
    if (i == -1) {
        printf("Patient with ID %d not found.\n", id);
        return;
    }
    printHeader();
    printPatient(h->data[i]);
    printTableFooter();
}

void changePriority(Heap *h) {
    if (isEmpty(h)) {
        printf("No patients waiting.\n");
        return;
    }
    int id;
    if (!readIntCancel("Enter patient ID (0/q to cancel): ", 1, 99999, &id)) {
        printf("Action cancelled.\n");
        return;
    }
    if (findIndex(h, id) == -1) {
        printf("Patient with ID %d not found.\n", id);
        return;
    }
    printPriorityGuide();
    int np;
    if (!readIntCancel("Enter new priority (1-5, 0/q to cancel): ", 1, 5, &np)) {
        printf("Action cancelled.\n");
        return;
    }
    updatePriority(h, id, np);
    printf("Priority updated to %s.\n", levelName[np]);
}

void dischargePatient(Heap *h) {
    if (isEmpty(h)) {
        printf("No patients waiting.\n");
        return;
    }
    int id;
    if (!readIntCancel("Enter patient ID to remove (0/q to cancel): ", 1, 99999, &id)) {
        printf("Action cancelled.\n");
        return;
    }
    int i = findIndex(h, id);
    if (i == -1) {
        printf("Patient with ID %d not found.\n", id);
        return;
    }
    printf("Patient %s removed from the queue.\n", h->data[i].name);
    removeAt(h, i);
}

void displayQueue(Heap *h) {
    if (isEmpty(h)) {
        printf("No patients waiting.\n");
        return;
    }
    Heap copy = *h;
    Patient p;
    printf("Patients in treatment order (%d waiting):\n", h->size);
    printHeader();
    while (extractMin(&copy, &p))
        printPatient(p);
    printTableFooter();
}

void displayHeapArray(Heap *h) {
    if (isEmpty(h)) {
        printf("Heap is empty.\n");
        return;
    }
    if (h->size <= TREE_MAX_NODES) {
        printHeapTree(h);
        printf("\n");
    } else {
        printf(GREY "Heap has %d patients (too large to show the tree properly; showing array view):\n" RESET,
               h->size);
    }
    printf("Heap array (index: id/priority):\n");
    for (int i = 0; i < h->size; i++)
        printf("[%d] %d/P%d  ", i, h->data[i].id, h->data[i].priority);
    printf("\n");
}

void addRandomPatient(Heap *h) {
    if (isFull(h)) {
        printf("Emergency room is full. Cannot admit more patients.\n");
        return;
    }
    int remaining = MAX - h->size;
    char prompt[80];
    snprintf(prompt, sizeof(prompt),
             "How many patients to add (1-%d, Enter for 1, 0/q to cancel): ", remaining);
    int count = 0;
    if (!readIntDefault(prompt, 1, remaining, 1, &count)) {
        printf("Action cancelled.\n");
        return;
    }
    printf("Randomized %s admitted (%d):\n", count == 1 ? "patient" : "patients", count);
    printHeader();
    for (int i = 0; i < count; i++) {
        Patient p = randomPatient(h);
        insertPatient(h, p);
        int idx = findIndex(h, p.id);
        if (idx != -1)
            p = h->data[idx];
        printPatient(p);
    }
    printTableFooter();
}

int main(void) {
    randInit();
    enableAnsi();
    enableUtf8();
    enterAltScreen();
    clearScreen();
    printBanner();
    spinner("Loading triage engine", 15);

    Heap h;
    h.size = 0;
    int choice;
    do {
        clearBody();
        printStatusBar(&h);
        printMenu();
        choice = readInt("Enter choice: ", 1, MENU_EXIT);
        printf("\n");
        switch (choice) {
            case 1: addPatient(&h); break;
            case 2: treatNext(&h); break;
            case 3: viewNext(&h); break;
            case 4: searchPatient(&h); break;
            case 5: changePriority(&h); break;
            case 6: dischargePatient(&h); break;
            case 7: displayQueue(&h); break;
            case 8: displayHeapArray(&h); break;
            case 9: addRandomPatient(&h); break;
            case MENU_EXIT: break;
        }
        if (choice != MENU_EXIT)
            waitForEnter();
    } while (choice != MENU_EXIT);
    vaporizeExit();
    leaveAltScreen();
    printf("Exiting. Stay safe.\n");
    return 0;
}