#include <stdio.h>
#include <string.h>
#include "auth.h"

char currentUserRole[20];

// password simple hash
void hashPassword(char *pass){
    for(int i = 0; pass[i] != '\0'; i++){
        pass[i] = pass[i] + 3;
    }
}

void registerUser(){
    struct User u, temp;
    FILE *fp = fopen("data/user.dat", "ab+");

    if(fp == NULL){
        printf("File error\n");
        return;
    }

    printf("\n========== Registration ==========\n");

    printf("Full Name: ");
    scanf(" %[^\n]", u.fullname);

    printf("Phone: ");
    scanf("%s", u.phone);

    printf("Email: ");
    scanf("%s", u.email);

    printf("NID: ");
    scanf("%s", u.nid);

    printf("Address: ");
    scanf(" %[^\n]", u.address);

    printf("Username: ");
    scanf("%s", u.username);

    // duplicate check
    rewind(fp);
    while(fread(&temp, sizeof(temp), 1, fp)){
        if(strcmp(temp.username, u.username) == 0){
            printf("Username already exists!\n");
            fclose(fp);
            return;
        }
    }

    printf("Password: ");
    scanf("%s", u.password);

    hashPassword(u.password);
    strcpy(u.role, "user");

    fwrite(&u, sizeof(u), 1, fp);
    fclose(fp);

    printf("Registration successful!\n");
}

int loginUser(int loginType){
    struct User u, temp;
    FILE *fp = fopen("data/user.dat", "rb");

    if(fp == NULL){
        printf("No user found!\n");
        return 0;
    }

    printf("\n===== Login =====\n");

    printf("Username: ");
    scanf("%s", u.username);

    printf("Password: ");
    scanf("%s", u.password);

    hashPassword(u.password);

    while(fread(&temp, sizeof(temp), 1, fp)){
        if(strcmp(temp.username, u.username) == 0 &&
           strcmp(temp.password, u.password) == 0){

            // role check
            if(loginType == 1 && strcmp(temp.role, "admin") != 0){
                printf("Not admin account!\n");
                fclose(fp);
                return 0;
            }

            if(loginType == 2 && strcmp(temp.role, "user") != 0){
                printf("Not user account!\n");
                fclose(fp);
                return 0;
            }

            strcpy(currentUserRole, temp.role);
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

void loginOrRegister(){
    int choice, loginType;

    while(1){
        printf("\n===== Welcome =====\n");
        printf("1. Login\n");
        printf("2. Register\n");
        printf("Select: ");
        scanf("%d", &choice);

        if(choice == 1){

            printf("\nLogin As:\n");
            printf("1. Admin\n");
            printf("2. User\n");
            printf("Select: ");
            scanf("%d", &loginType);

            if(loginUser(loginType)){
                printf("Login Successful!\n");
                break;
            } else {
                printf("Invalid credentials or role mismatch!\n");
            }
        }
        else if(choice == 2){
            registerUser();
        }
        else{
            printf("Invalid choice!\n");
        }
    }
}

void viewAllUsers(){

    struct User u;
    FILE *fp = fopen("data/user.dat", "rb");

    if(fp == NULL){
        printf("\nNo users found!\n");
        return;
    }

    int found = 0;

    printf("\n================= USERS LIST =================\n\n");

    printf("%-5s %-20s %-15s %-20s %-10s\n",
           "ID", "Name", "Username", "Phone", "Role");

    printf("--------------------------------------------------------------------------------\n");

    int id = 1;

    while(fread(&u, sizeof(u), 1, fp)){

        found = 1;

        printf("%-5d %-20s %-15s %-20s %-10s\n",
               id++,
               u.fullname,
               u.username,
               u.phone,
               u.role);
    }

    if(!found){
        printf("No users found!\n");
    }

    fclose(fp);
}