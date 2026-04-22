#ifndef AUTH_H
#define AUTH_H

struct User {
    char username[50];
    char password[50];

    char fullname[100];
    char phone[20];
    char email[50];
    char nid[30];
    char address[100];
    char role[20];
};

extern char currentUserRole[20];

void loginOrRegister();
void viewAllUsers();
void seedAdmin();
void hashPassword(char *pass);

#endif