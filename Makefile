
default: client server

server: server.c server_helper.c
	gcc -Wall -Werror -O3 -o $@ $^

client: client.c
	gcc -Wall -Werror -O3 -o $@ $^

clean:
	rm -f server client
