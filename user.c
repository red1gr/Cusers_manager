#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "user.h"
#include "utils.h"

/* XOR only obfuscates the saved file. It is not encryption. */
#define XOR_KEY 0xAA

static User users[MAX_USERS];
static int userCount = 0;

static int findUser(int id) {
    for (int i = 0; i < userCount; i++) {
        if (users[i].id == id) {
            return i;
        }
    }
    return -1;
}

static void printUser(const User *u) {
    printf("%d | %s | %d\n", u->id, u->name, u->age);
}

static void xorBytes(void *data, size_t size) {
    unsigned char *bytes = data;
    for (size_t i = 0; i < size; i++) {
        bytes[i] ^= XOR_KEY;
    }
}

/* Record layout: id, age (only their low byte is XORed), then the name. */
static bool readRecord(FILE *file, User *u) {
    if (fread(&u->id, sizeof u->id, 1, file) != 1 ||
        fread(&u->age, sizeof u->age, 1, file) != 1 ||
        fread(u->name, sizeof u->name, 1, file) != 1) {
        return false;
    }
    u->id ^= XOR_KEY;
    u->age ^= XOR_KEY;
    xorBytes(u->name, sizeof u->name);
    u->name[NAME_SIZE - 1] = '\0';
    return true;
}

static bool writeRecord(FILE *file, const User *u) {
    int id = u->id ^ XOR_KEY;
    int age = u->age ^ XOR_KEY;
    char name[NAME_SIZE];

    memcpy(name, u->name, sizeof name);
    xorBytes(name, sizeof name);

    return fwrite(&id, sizeof id, 1, file) == 1 &&
           fwrite(&age, sizeof age, 1, file) == 1 &&
           fwrite(name, sizeof name, 1, file) == 1;
}

void loadUsersFromFile(void) {
    FILE *file = fopen(DATA_FILE, "rb");
    if (file == NULL) {
        return; /* Nothing saved yet. */
    }

    while (userCount < MAX_USERS && readRecord(file, &users[userCount])) {
        userCount++;
    }
    fclose(file);
    printf("Loaded %d user(s) from %s.\n", userCount, DATA_FILE);
}

void saveUsersToFile(void) {
    FILE *file = fopen(DATA_FILE, "wb");
    if (file == NULL) {
        printf("Error: could not open %s for writing.\n", DATA_FILE);
        return;
    }

    bool ok = true;
    for (int i = 0; ok && i < userCount; i++) {
        ok = writeRecord(file, &users[i]);
    }
    if (fclose(file) != 0) {
        ok = false;
    }
    printf(ok ? "Users saved.\n" : "Error: could not save users.\n");
}

void addUser(void) {
    if (userCount >= MAX_USERS) {
        printf("The user list is full (%d users).\n", MAX_USERS);
        return;
    }

    User u = {0};
    if (!readInt("Enter ID: ", 1, INT_MAX, &u.id)) {
        return;
    }
    if (findUser(u.id) >= 0) {
        printf("A user with ID %d already exists.\n", u.id);
        return;
    }

    do {
        if (!readLine("Enter Name: ", u.name, sizeof u.name)) {
            return;
        }
    } while (u.name[0] == '\0');

    if (!readInt("Enter Age: ", 0, 100, &u.age)) {
        return;
    }

    users[userCount++] = u;
    printf("User added.\n");
}

static int compareByAge(const void *a, const void *b) {
    const User *left = a;
    const User *right = b;
    return (left->age > right->age) - (left->age < right->age);
}

void showUsers(void) {
    if (userCount == 0) {
        printf("No users yet.\n");
        return;
    }
    for (int i = 0; i < userCount; i++) {
        printUser(&users[i]);
    }

    char answer[8];
    if (!readLine("Sort users by age (y|n)? ", answer, sizeof answer) ||
        (answer[0] != 'y' && answer[0] != 'Y')) {
        return;
    }

    /* Sort a copy so the stored order does not change. */
    User sorted[MAX_USERS];
    memcpy(sorted, users, (size_t)userCount * sizeof(User));
    qsort(sorted, (size_t)userCount, sizeof(User), compareByAge);

    printf("Users sorted by age:\n");
    for (int i = 0; i < userCount; i++) {
        printUser(&sorted[i]);
    }
}

void searchUserById(void) {
    int id;
    if (!readInt("Enter User ID: ", 1, INT_MAX, &id)) {
        return;
    }

    int index = findUser(id);
    if (index < 0) {
        printf("User with ID %d not found.\n", id);
        return;
    }
    printUser(&users[index]);
}

void deleteUserById(void) {
    int id;
    if (!readInt("Enter User ID: ", 1, INT_MAX, &id)) {
        return;
    }

    int index = findUser(id);
    if (index < 0) {
        printf("User with ID %d not found.\n", id);
        return;
    }

    printf("Deleted: ");
    printUser(&users[index]);
    memmove(&users[index], &users[index + 1],
            (size_t)(userCount - index - 1) * sizeof(User));
    userCount--;
}
