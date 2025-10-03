#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>

int send_response(int client_fd);
char* extract_url_path(char*);
char* extract_response_body_from_url(char*);
char* preparing_response(char*);
int check_url_exists(char*);
char* get_status_line(int);
char* get_content_type(char*);
