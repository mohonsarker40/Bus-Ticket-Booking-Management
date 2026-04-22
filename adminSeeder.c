#include <stdio.h>
#include <string.h>
#include "auth.h"

void seedAdmin(){
    FILE *fp = fopen("data/user.dat", "rb+");

    if(fp == NULL){
        fp = fopen("data/user.dat", "ab+");
        if(fp == NULL){
            printf("File error\n");
            return;
        }
    }

    struct User temp;

    // check if admin already exists
    rewind(fp);
    while(fread(&temp, sizeof(temp), 1, fp)){
        if(strcmp(temp.username, "admin") == 0){
            fclose(fp);
            return; // already seeded
        }
    }

    struct User admin;

    strcpy(admin.fullname, "System Admin");
    strcpy(admin.phone, "0000000000");
    strcpy(admin.email, "admin@system.com");
    strcpy(admin.nid, "0000000000000");
    strcpy(admin.address, "Server Room");

    strcpy(admin.username, "admin");

    // IMPORTANT: plain password then hash
    strcpy(admin.password, "123456");
    hashPassword(admin.password);

    strcpy(admin.role, "admin");

    fwrite(&admin, sizeof(admin), 1, fp);
    fclose(fp);

    printf("Admin seeded successfully!\n");
}