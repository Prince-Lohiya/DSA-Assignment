#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "randgen.h"

#define ID_MIN 1
#define ID_MAX 99999
#define ID_MAX_RETRIES 1000

static const int AGE_WEIGHTS[] = {10, 20, 45, 22, 3};
static const int AGE_LO[]      = { 0, 18, 40, 71, 96};
static const int AGE_HI[]      = {17, 39, 70, 95, 110};
static const int AGE_BANDS     = (int)(sizeof(AGE_WEIGHTS) / sizeof(AGE_WEIGHTS[0]));

static const int PRIORITY_WEIGHTS[] = {5, 15, 35, 30, 15};
static const int PRIORITY_COUNT     = (int)(sizeof(PRIORITY_WEIGHTS) / sizeof(PRIORITY_WEIGHTS[0]));

static const char *FIRST_NAMES[] = {
    "Aarav", "Priya", "Rohan", "Ananya", "Vikram",
    "Meera", "Kabir", "Divya", "Arjun", "Neha",
    "Liam", "Emma", "Noah", "Olivia", "Ethan",
    "Sophia", "Lucas", "Clara", "Mason", "Hannah",
    "Wei", "Mei", "Kenji", "Yuki", "Minho",
    "Jiwon", "Hiro", "Sora", "Ling", "Haruto",
    "Omar", "Layla", "Tariq", "Nadia", "Zayd",
    "Amira", "Mateo", "Sofia", "Diego", "Elena"
};

static const char *LAST_NAMES[] = {
    "Sharma", "Patel", "Verma", "Nair", "Iyer",
    "Gupta", "Mehta", "Reddy", "Kulkarni", "Singh",
    "Smith", "Johnson", "Miller", "Brown", "Taylor",
    "Wilson", "Clark", "Walker", "Hall", "Young",
    "Chen", "Wang", "Tanaka", "Sato", "Kim",
    "Park", "Suzuki", "Takahashi", "Lin", "Huang",
    "Hassan", "Ali", "Mansour", "Haddad", "Farouk",
    "Nasser", "Garcia", "Martinez", "Lopez", "Rivera"
};

static const int FIRST_COUNT = (int)(sizeof(FIRST_NAMES) / sizeof(FIRST_NAMES[0]));
static const int LAST_COUNT  = (int)(sizeof(LAST_NAMES) / sizeof(LAST_NAMES[0]));

/* Combine two rand() calls so ranges above Windows RAND_MAX (32767) stay uniform. */
static int randRange(int lo, int hi) {
    unsigned int span = (unsigned int)(hi - lo + 1);
    unsigned int r = (((unsigned int)rand() & 0x7FFFu) << 15)
                   | ((unsigned int)rand() & 0x7FFFu);
    return lo + (int)(r % span);
}

static int weightedPick(const int *weights, int n) {
    int total = 0;
    for (int i = 0; i < n; i++)
        total += weights[i];
    int roll = randRange(0, total - 1);
    int acc = 0;
    for (int i = 0; i < n; i++) {
        acc += weights[i];
        if (roll < acc)
            return i;
    }
    return n - 1;
}

static int generateUniqueId(Heap *h) {
    for (int tries = 0; tries < ID_MAX_RETRIES; tries++) {
        int id = randRange(ID_MIN, ID_MAX);
        if (h == NULL || findIndex(h, id) == -1)
            return id;
    }
    for (int id = ID_MIN; id <= ID_MAX; id++) {
        if (findIndex(h, id) == -1)
            return id;
    }
    return ID_MIN;
}

static int generateAge(void) {
    int band = weightedPick(AGE_WEIGHTS, AGE_BANDS);
    return randRange(AGE_LO[band], AGE_HI[band]);
}

static int generatePriority(int age) {
    int priority = weightedPick(PRIORITY_WEIGHTS, PRIORITY_COUNT) + 1;
    if ((age >= 75 || age <= 5) && priority > 1 && randRange(1, 100) <= 30)
        priority--;
    return priority;
}

static void generateName(char *buf, int size) {
    const char *first = FIRST_NAMES[randRange(0, FIRST_COUNT - 1)];
    const char *last  = LAST_NAMES[randRange(0, LAST_COUNT - 1)];
    snprintf(buf, (size_t)size, "%s %s", first, last);
}

void randInit(void) {
    srand((unsigned int)time(NULL));
}

Patient randomPatient(Heap *h) {
    Patient p;
    p.id = generateUniqueId(h);
    generateName(p.name, NAME_LEN);
    p.age = generateAge();
    p.priority = generatePriority(p.age);
    p.seq = 0;
    return p;
}
