#ifndef SERVER_H
#define SERVER_H

#define MAX_BUF_SIZE   4096
#define INVALID_ID     -1
#define SERVER_ID      -1

void recv_message(char *msg, int len, int client_id, int *clients, int num_clients);
// dst_id is the id of the target client
// src_id is the id of the source client
// is src is server, the src_id must be SERVER_ID
void send_message(char *msg, int len, int dst_id, int src_id);

#endif
