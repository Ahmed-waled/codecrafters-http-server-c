#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include "HTTPResponse.h"

#define OK 0
#define NOT_FOUND 1

/*
    // Status line
    HTTP/1.1 200 OK
    \r\n                          // CRLF that marks the end of the status line

    // Headers
    Content-Type: text/plain\r\n  // Header that specifies the format of the response body
    Content-Length: 3\r\n         // Header that specifies the size of the response body, in bytes
    \r\n                          // CRLF that marks the end of the headers

    // Response body
    abc                           // The string from the request
*/

int send_response(int client_fd){
    char *request = (char *)malloc(1024);
	int request_length = recv(client_fd, request, 1024, 0);

    char *response = preparing_response(request);

    int n = send(client_fd, response, strlen(response), 0);
    if(n == -1){
        printf("An error occurred while sending the response: %s\n", response);
        return -1;
    }
    return 0;
}

char* preparing_response(char *request){
    
    char *response = (char*) malloc(1024);
    char *url = extract_url_path(request);
    
    int response_code = check_url_exists(url);
    
    if(response_code == NOT_FOUND){
        strcat(response, get_status_line(response_code));
        strcat(response, "\r\n\r\n");
        printf("response: %s\n", response);
        return response;
    }

    char *response_body = extract_response_body_from_url(url);

    // prepare response
    char *status_line = get_status_line(response_code);
    char *content_type = get_content_type(response_body);
    
    // Build response using strcat
    strcat(response, status_line);
    strcat(response, "\r\n");
    strcat(response, "Content-Type: ");
    strcat(response, content_type);
    strcat(response, "\r\n");
    strcat(response, "Content-Length: ");
    
    // Convert content length to string
    char content_length_str[32];
    sprintf(content_length_str, "%d", (int)strlen(response_body));
    strcat(response, content_length_str);
    strcat(response, "\r\n\r\n");
    strcat(response, response_body);
    
    printf("Complete response:\n %s\n", response);
    return response;

}


char* extract_url_path(char* request){
	printf("Starting fetching URL...\n");
    printf("Request Recieved:\n %s\n", request);
	// printf("Response back: %s with length: %d\n", response, response_length);
	
	// char 
	char *url_p = strchr(request, '/');
	url_p++;
	// printf("url_p: %p\n", url_p);
	
	char *url_p2 = strchr(url_p, ' ');
	// printf("url_p2: %p\n", url_p2);

	int length = url_p2 - url_p;
	// printf("Length: %d\n", url_p2 - url_p);

	char *URL = (char *)malloc(length + 1);  // +1 for null terminator
    memset(URL, 0, length + 1);
	strncpy(URL, url_p, length);
	URL[length] = '\0';    // Manually null-terminate
	
	printf("URL fetched is: %s, with length: %d\n", URL, (int)strlen(URL));

    return URL;
}

char* extract_response_body_from_url(char* url){
    printf("Extracting Response Body from url: %s\n", url);
    if(memchr(url, '/', strlen(url)) != NULL){
        char *p = strrchr(url, '/');
        p++;
        printf("Response Fetched: %s\n", p);

        return p;
    }
    return "";
}

int check_url_exists(char* url){
    // examples
    // (empty)
    // echo/str
    // example
    printf("Checking URL existing: %s ...\n", url);
    
    if(strlen(url) == 0)
        return OK;

    char *first_url;
    char* next_slash = strchr(url, '/');
    if(next_slash){
        printf("A slash exists\n");

        int len = next_slash - url;
        first_url = (char *)malloc(len + 1);
        memset(first_url, 0, len + 1);

        strncpy(first_url, url, len);
        *(first_url + len) = '\0';

    }else{
        printf("No slash exists\n");
        first_url = (char*)malloc(strlen(url));
        first_url = url;
    }

    printf("First URL detected: %s\n", first_url);
    if(strcmp(first_url, "echo") == 0){
        return OK;
    }
    return NOT_FOUND;
    
}

char* get_status_line(int response_code){

    printf("Getting Status line from reponse_code: %d\n", response_code);
    char *status_line;
    switch (response_code)
	{
	case OK:
		status_line = "HTTP/1.1 200 OK";
		break;
	case NOT_FOUND:
		status_line = "HTTP/1.1 404 Not Found";
		break;
	default:
		printf("No such response code exists: %d\n", response_code);
		return "";
	}
    printf("Status line recieved: %s\n", status_line);
    return status_line;
}

char* get_content_type(char* response_body){
    printf("Getting Content Type...\n");
    if(strlen(response_body) == 0){
        return "";
    }
    return "text/plain";
}