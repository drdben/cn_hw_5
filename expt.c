#include<stdio.h>
#include<string.h>
#include<stdlib.h> 

int main(int argc, char* argv[]){
    char str[] ="DATA 1 2 3: hello";
    char action[50] = { 0 };
    char tosend[50] = { 0 };
    int clist [50] = { 0 };
    int num_clients = 5;
    char data[50] = { 0 };
    
    sscanf(str, "%s %[0-9 ]:%s", action, tosend, data);
    int i=0;
    printf("%s", tosend);
    char* token = strtok(tosend, " ");
    while(token!= NULL){
        clist[i++]=atoi(token);
        token = strtok(NULL, " ");
    }
    for(int j=0;j<i;j++){
        printf("client %d\n", clist[j]);
    }
    int len = sizeof(data);
    printf("len: %d", len);
    // int i=0;
    // int j = clist.size()
    // while(int i=0; i < j; i++){
    //     printf("%u -th client \n", clist[i]);
    // }

    return 0;
}