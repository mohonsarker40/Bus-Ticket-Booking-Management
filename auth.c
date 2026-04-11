#include <stdio.h>
#include <string.h>

struct User {
    char username[50];
    char password[50];
};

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

    printf("\n--- Registration ---\n");

    printf("Enter username(use smallcase): ");
    scanf("%s", u.username);

    // duplicate username checking
    rewind(fp);
    while(fread(&temp, sizeof(temp), 1, fp)){
        if(strcmp(temp.username, u.username) == 0){
            printf("Username already exists!\n");
            fclose(fp);
            return;
        }
    }

    printf("Enter password: ");
    scanf("%s", u.password);

    hashPassword(u.password);

    fwrite(&u, sizeof(u), 1, fp);
    fclose(fp);

    printf("Registration successful. Now login.\n");
}

int loginUser(){
    struct User u, temp;
    FILE *fp = fopen("data/user.dat", "rb");

    if(fp == NULL){
        printf("No user found. Please registration first.\n");
        return 0;
    }

    printf("\n===== Login =====\n");

    printf("Enter username: ");
    scanf("%s", u.username);

    printf("Enter password: ");
    scanf("%s", u.password);

    hashPassword(u.password);

    while(fread(&temp, sizeof(temp), 1, fp)){
        if(strcmp(temp.username, u.username) == 0 &&
           strcmp(temp.password, u.password) == 0){
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

void loginOrRegister(){
    int choice;

    while(1){
        printf("\n===== Welcome =====\n");
        printf("1. Login\n");
        printf("2. Register\n");
        printf("Select: ");
        scanf("%d", &choice);

        if(choice == 1){
            if(loginUser()){
                printf("Login Successful!\n");
                break;
            } else {
                printf("Invalid username or password!\n");
            }
        }
        else if(choice == 2){
            registerUser();
        }
        else{
            printf("Invalid choice, choose 1 or 2\n");
        }
    }
}