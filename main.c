#include <limits.h>
#include "menu.h"
#include "user.h"
#include "utils.h"

int main(void) {
    int choice = 0;

    loadUsersFromFile();
    do {
        showMenu();
        if (!readInt("Choose: ", INT_MIN, INT_MAX, &choice)) {
            break;
        }
        handleChoice(choice);
    } while (choice != 0);

    return 0;
}
