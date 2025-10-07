

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <assert.h>
#include "server.h"


// server received a string message from client_id
// string message is in msg
// len is the length of the message
// num_clients is maximum number of clients
// valid_ids is an integer array of size num_clients
// all integers between 0 to num_clients-1 are potential clients
// a client X is valid if valid_ids[i] != -1

//example message from client for inter client communication:
// DATA 3 5 7 8: Hello World
void recv_message(char *msg, int len, int client_id, int *valid_ids, int num_clients) {
// Hint: use sscanf to parse string (depending on your protocol)
// %n gives the offset of partially parsed string using sscanf
// use send_message API, see server.h
	// char msg_str[] = msg;
	char action[MAX_BUF_SIZE] = { 0 };
	char tosend[MAX_BUF_SIZE] = { 0 }; //bec with space the char array can be 202, MAX_cLIENTS given to be 100
	int clist[MAX_BUF_SIZE] = { 0 };
	char data[MAX_BUF_SIZE] = { 0 };
	char remaining[MAX_BUF_SIZE] = { 0 };

	sscanf(msg, "%s %[^\n]", action, remaining);
	// printf("action- %s, remaining: %s\n", action, remaining);
	if(strcmp(action,"LIST")==0){
		char buf[MAX_BUF_SIZE];
		strcpy(buf, "available clients:\n");
		for(int j=0;j<num_clients;j++){
			if(valid_ids[j]!=-1 && j!=client_id){
				char str[100];
				sprintf(str, "%d\n", j);
				strcat(buf, str);
			}
		}
		send_message(buf, strlen(buf), client_id, SERVER_ID);
	}
	else if (strcmp(action,"DATA")==0){
			sscanf(remaining, "%[0-9 ]:%[^\n]", tosend, data);
			printf("tosend: %s\n", tosend);
			int num=0;
			char* token = strtok(tosend, " ");
			while(token!= NULL){
				clist[num++]=atoi(token);
				token = strtok(NULL, " ");
			}

			for(int i=0;i<num;i++){
				int id = clist[i];
				if(id>=num_clients || valid_ids[id]==-1){
					printf("client id %d does not exist, cant send message", id);
				}
				else{
					send_message(data, strlen(data), id, client_id);
				}
			}
			printf("client %d: %s\n", client_id, msg);
	}

}
