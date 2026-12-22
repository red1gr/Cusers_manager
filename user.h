#ifndef USER_H
#define USER_H

#define MAX_USERS 100
#define NAME_SIZE 50
#define DATA_FILE "users.dat"

typedef struct {
    int id;
    char name[NAME_SIZE];
    int age;
} User;

void loadUsersFromFile(void);
void addUser(void);
void showUsers(void);
void searchUserById(void);
void deleteUserById(void);
void saveUsersToFile(void);

#endif
