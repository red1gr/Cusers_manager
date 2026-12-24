# USERS MANAGER

[![GitHub issues](https://img.shields.io/github/issues/red1gr/Cusers_manager?style=for-the-badge&logo=github&logoColor=white)](https://github.com/red1gr/Cusers_manager/issues)
[![GitHub license](https://img.shields.io/github/license/red1gr/Cusers_manager?style=for-the-badge&logo=apache&logoColor=white)](LICENSE)

## OVERVIEW
Users Manager is a C-based command-line application designed to manage user records. By utilizing a menu-driven interface and local file storage, the project provides a structured way to handle user data, making it a practical implementation of file I/O and modular programming in C.

## FEATURES
- **Manage Users:** Add, list, search and delete users (up to 100). IDs must be unique.
- **Sort by Age:** View users ordered by age without changing the stored order.
- **Persistence:** Option 5 saves to `users.dat`, which is loaded at startup. Unsaved changes are lost on exit.
- **Input Validation:** Invalid numbers and overlong input are rejected.
- **Math Tools:** Add or multiply two integers.

> `users.dat` is obfuscated with XOR. This is not encryption, so do not store sensitive data in it.

## TECH STACK
[![C](https://img.shields.io/badge/C-11-00599C.svg?style=for-the-badge&logo=c&logoColor=white)](https://en.cppreference.com/w/c)

### INSTALLATION
1. **Clone the Repository**
    - Download the source code to your local machine.
    ```bash
    git clone https://github.com/red1gr/Cusers_manager.git
    cd "Cusers_manager"
    ```
2. **Build**
    ```bash
    make
    ```
    Or without `make`:
    ```bash
    gcc -std=c11 main.c menu.c user.c utils.c math_tools.c -o Cusers_manager
    ```
3. **Run**
    ```bash
    ./Cusers_manager
    ```

## PROJECT STRUCTURE
```
Cusers_manager/
├── main.c          # Entry point and main loop
├── menu.c / .h     # Menu display and dispatch
├── user.c / .h     # User management and file storage
├── utils.c / .h    # Safe input helpers
├── math_tools.c/.h # Math menu
└── Makefile
```

## CONTRIBUTING
- WE WELCOME CONTRIBUTIONS! IF YOU HAVE SUGGESTIONS FOR IMPROVEMENTS, FEATURE REQUESTS, OR BUG REPORTS, PLEASE OPEN AN ISSUE OR SUBMIT A PULL REQUEST ON OUR GITHUB REPOSITORY.

## LICENSE
THIS PROJECT IS LICENSED UNDER THE [APACHE-2.0](LICENSE) - SEE THE [LICENSE](LICENSE) FILE FOR DETAILS.

## SUPPORT & CONTACT
- ISSUES: [GITHUB ISSUES](https://github.com/red1gr/Cusers_manager/issues)
- CONTACT: [SUPPORT CONTACT](mailto:mail@red1gr.dev)
