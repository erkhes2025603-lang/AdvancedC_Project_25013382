#include <string.h>
#include <stdio.h>
#include "menu.h"

int menu(){
    int choice;
    printf("\n Quest for the Segfault Sword\n");
    printf("Long ago, in a land of bugs and memory leaks,the Great Segmentation Overlord rose from the depths of Pointer Valley, corrupting the heap and causing programs to crash at will. Only a brave coder armed with Semicolon Bombs and Debugger Magic can stop it\n");
    while(1){
        printf("1. Start Game\n");
        printf("2. Load Game\n");
        printf("3. Settings\n");
        printf("4. Quit\n");
        scanf("%d", &choice);
        switch(choice){
            case 1: 
            return 1;
            case 2: 
            return 2;
            case 3: 
            printf("No settings");
            break;
            case 4: 
            return 4;
            default: 
            printf("Your choice is invalid\n");
        }
    }
}