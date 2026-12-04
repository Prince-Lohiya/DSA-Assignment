#ifndef UI_H
#define UI_H

#include "config.h"
#include "heap.h"

#define MENU_EXIT 10

extern const char *levelName[];

void enableAnsi(void);
void enableUtf8(void);
void clearScreen(void);
void clearBody(void);
void enterAltScreen(void);
void leaveAltScreen(void);
void vaporizeExit(void);

int  readLine(char *buf, int size);
int  readInt(const char *prompt, int lo, int hi);
int  readIntCancel(const char *prompt, int lo, int hi, int *out);
int  readIntDefault(const char *prompt, int lo, int hi, int defaultVal, int *out);
int  readNameCancel(char *name);

void printBanner(void);
void printStatusBar(Heap *h);
void spinner(const char *msg, int frames);
void printBadge(int priority);

void printPriorityGuide(void);
void printHeader(void);
void printPatient(Patient p);
void printTableFooter(void);
void printHeapTree(Heap *h);
void printMenu(void);
void waitForEnter(void);

#endif