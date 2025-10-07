// Source: https://book.systemsapproach.org/foundation/software.html
// sudo lsof -i :5432

#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <assert.h>
#include "server.h"

#define SERVER_PORT  5432
#define MAX_PENDING  5
#define MAX_LINE     256
#define MAX_CLIENTS  100
#define INVALID_FD   -1

int client_socks[MAX_CLIENTS] = {0};
int valid_ids[MAX_CLIENTS] = {0};
int num_clients = 0;


// msg is a string message
void send_message(char *msg, int len, int client_id, int sender) {
	assert(client_id < num_clients);
	// check valid cleint before calling this
	if (client_socks[client_id] == INVALID_FD) {
		perror("Invalid client\n");
		exit(0);
	}
	assert(valid_ids[client_id] != INVALID_ID);
	char buf[MAX_BUF_SIZE];
	if (sender == SERVER_ID) {
		len = snprintf(buf, MAX_BUF_SIZE, "server: %s", msg);
	}
	else {
		assert(sender < num_clients);
		assert(valid_ids[sender] != INVALID_ID);
		len = snprintf(buf, MAX_BUF_SIZE, "client-%d: %s", sender, msg);
	}
	if (len == MAX_BUF_SIZE) {
		len--;
	}
	buf[len] = '\0';
	if (send(client_socks[client_id], buf, len+1, 0) < 0) {
		perror("send error");
		close(client_socks[client_id]);
		client_socks[client_id] = INVALID_FD;
		valid_ids[client_id] = INVALID_ID;
	}
}

int main()
{
	struct sockaddr_in sin;
	char buf[MAX_LINE];
	socklen_t addr_len;
	int s, new_s;
	fd_set readfds;
	struct timeval tv;
	int max_fd = STDIN_FILENO;
	int i, activity;

	/* build address data structure */
	bzero((char *)&sin, sizeof(sin));
	sin.sin_family = AF_INET;
	sin.sin_addr.s_addr = INADDR_ANY;
	sin.sin_port = htons(SERVER_PORT);

	/* setup passive open */
	if ((s = socket(PF_INET, SOCK_STREAM, 0)) < 0) {
		perror("socket failed");
		exit(1);
	}
	if ((bind(s, (struct sockaddr *)&sin, sizeof(sin))) < 0) {
		perror("bind failed");
		exit(1);
	}
	if (listen(s, MAX_PENDING) < 0) {
		perror("listen failed");
		exit(1);
	}

	if (s > max_fd) {
		max_fd = s;
	}

	while(1) {
		FD_ZERO(&readfds);
		FD_SET(s, &readfds);
		FD_SET(STDIN_FILENO, &readfds);
		for (i = 0; i < num_clients; i++) {
			if (client_socks[i] != INVALID_FD) {
				FD_SET(client_socks[i], &readfds);
			}
		}
		tv.tv_sec = 30;
		tv.tv_usec = 0;

		activity = select(max_fd + 1, &readfds, NULL, NULL, &tv);

		if (activity < 0) {
			perror("select");
			break;
		} else if (activity == 0) {
			printf("No activity for 30 secs.\n");
			continue;
		}

		if (num_clients > 0) {
			for (i = 0; i < num_clients; i++) {
				if (client_socks[i] != INVALID_FD && FD_ISSET(client_socks[i], &readfds)) {
					// data is available at client[i] connection
					int bytes = recv(client_socks[i], buf, sizeof(buf), 0);
					buf[MAX_LINE-1] = '\0';
					if (bytes <= 0) {
						printf("client %d disconnected.\n", i);
						close(client_socks[i]);
						client_socks[i] = INVALID_FD;
						valid_ids[i] = INVALID_ID;
						continue;
					}
					recv_message(buf, strlen(buf)+1, i, valid_ids, num_clients);
				}
			}
		}

		if  (FD_ISSET(STDIN_FILENO, &readfds)) {
			// data is avaliable at stdin
			if (fgets(buf, sizeof(buf), stdin) != NULL) {
				buf[MAX_LINE-1] = '\0';
				// broadcast message to all clients
				for (i = 0; i < num_clients; i++) {
					if (client_socks[i] != INVALID_FD) {
						send_message(buf, strlen(buf)+1, i, SERVER_ID);
					}
				}
			}
		}

		if (FD_ISSET(s, &readfds)) {
			if ((new_s = accept(s, (struct sockaddr *)&sin, &addr_len)) < 0) {
				perror("accept failed");
				continue;
			}
			for (i = 0; i < num_clients; i++) {
				if (client_socks[i] == INVALID_FD) {
					client_socks[i] = new_s;
					valid_ids[i] = 1;
					break;
				}
			}
			if (i == num_clients) {
				if (num_clients == MAX_CLIENTS) {
					perror("max connection limit reached\n");
					close(new_s);
					continue;
				}
				client_socks[i] = new_s;
				valid_ids[i] = 1;
				num_clients++;
			}
			if (new_s > max_fd) {
				max_fd = new_s;
			}
			printf("client %d connected\n", i);
		}
	}

	for (i = 0; i < num_clients; i++) {
		if (client_socks[i] != INVALID_FD) {
			close(client_socks[i]);
		}
	}
	close(s);
	return 0;
}
