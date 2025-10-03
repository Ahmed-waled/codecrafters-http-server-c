#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include "HTTPResponse.h"

int task1_htmlResponse(int client_fd, int response_code);
int task2_extractUrlPath(int client_fd);

int main() {
	// Disable output buffering
	setbuf(stdout, NULL);
 	setbuf(stderr, NULL);

	// You can use print statements as follows for debugging, they'll be visible when running tests.
	printf("Logs from your program will appear here!\n");

	// Uncomment this block to pass the first stage
	int server_fd, client_addr_len;
	struct sockaddr_in client_addr;
	
	server_fd = socket(AF_INET, SOCK_STREAM, 0);
	if (server_fd == -1) {
		printf("Socket creation failed: %s...\n", strerror(errno));
		return 1;
	}
	
	// Since the tester restarts your program quite often, setting SO_REUSEADDR
	// ensures that we don't run into 'Address already in use' errors
	int reuse = 1;
	if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse)) < 0) {
		printf("SO_REUSEADDR failed: %s \n", strerror(errno));
		return 1;
	}
	
	struct sockaddr_in serv_addr = { .sin_family = AF_INET ,
									 .sin_port = htons(4221),
									 .sin_addr = { htonl(INADDR_ANY) },
									};
	
	if (bind(server_fd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) != 0) {
		printf("Bind failed: %s \n", strerror(errno));
		return 1;
	}
	
	int connection_backlog = 5;
	if (listen(server_fd, connection_backlog) != 0) {
		printf("Listen failed: %s \n", strerror(errno));
		return 1;
	}
	
	printf("Waiting for a client to connect...\n");
	client_addr_len = sizeof(client_addr);
	
	int client_fd = accept(server_fd, (struct sockaddr *) &client_addr, &client_addr_len);
	if(client_fd == -1){
		printf("Connection Failed: %s \n", strerror(errno));
		return 1;
	}
	printf("Client connected\n");
	
	int check = send_response(client_fd);
	if(check == -1){
		printf("An error Occured while sending response with error: %s\n", strerror(errno));
		return 1;
	}

	close(client_fd);
	close(server_fd);

	return 0;
}

// int task1_htmlResponse(int client_fd, int response_code){
// 	printf("Sending HTTP response with %d code...\n", response_code);

// 	char *response;
// 	switch (response_code)
// 	{
// 	case 200:
// 		response = "HTTP/1.1 200 OK\r\n\r\n";
// 		break;
// 	case 404:
// 		response = "HTTP/1.1 404 Not Found\r\n\r\n";
// 		break;
// 	default:
// 		printf("No such response code exists: %d\n", response_code);
// 		return -1;
// 	}

// 	printf("Respons before sent: %s\n, size sent: %d", response, strlen(response));
// 	int sent = send(client_fd, response, strlen(response), 0);

// 	if(sent == -1){
// 		printf("Response failed to send: %s\n", strerror(errno));
// 		return -1;
// 	}
// 	printf("Response sent successfully\n");
// 	return 0;
// }

// int task2_extractUrlPath(int client_fd){
// 	printf("Starting task 2, fetching URL...");

// 	char response[1024];
// 	int response_length = recv(client_fd, &response, 1024, 0);

// 	printf("Response back: %s with length: %d\n", response, response_length);
	
// 	// char 
// 	char *url_p = strchr(response, '/');
// 	url_p++;
// 	printf("url_p: %p\n", url_p);
	
// 	char *url_p2 = strchr(url_p, ' ');
// 	printf("url_p2: %p\n", url_p2);

// 	int length = url_p2 - url_p;
// 	printf("Length: %d\n", url_p2 - url_p);

// 	char URL[length + 1];  // +1 for null terminator
// 	strncpy(URL, url_p, length);
// 	URL[length] = '\0';    // Manually null-terminate
	
// 	printf("URL fetched is: %s, with length: %d\n", URL, strlen(URL));

// 	if(strlen(URL) > 1){
// 		// printf("The URL fetched doesn't exist: %s\n", strerror(errno));
// 		return task1_htmlResponse(client_fd, 404);
// 		// return -1;
// 	}
// 	return task1_htmlResponse(client_fd, 200);

// }
