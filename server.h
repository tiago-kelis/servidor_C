#ifndef SERVER_H
#define SERVER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
// #include <pthread.h>
// #include <sys/socket.h>
// #include <netinet/in.h>
// #include <arpa/inet.h>
#include <errno.h>
#include <time.h>
#include <signal.h>
#include <stdbool.h>

// Constantes do servidor
#define DEFAULT_PORT 8080
#define MAX_CONNECTIONS 100
#define BUFFER_SIZE 4096
#define MAX_REQUEST_SIZE 8192
#define THREAD_POOL_SIZE 10

// Códigos de status HTTP
#define HTTP_OK 200
#define HTTP_BAD_REQUEST 400
#define HTTP_NOT_FOUND 404
#define HTTP_METHOD_NOT_ALLOWED 405
#define HTTP_INTERNAL_ERROR 500

// Cores para logging
#define COLOR_RESET   "\x1b[0m"
#define COLOR_RED     "\x1b[31m"
#define COLOR_GREEN   "\x1b[32m"
#define COLOR_YELLOW  "\x1b[33m"
#define COLOR_BLUE    "\x1b[34m"
#define COLOR_MAGENTA "\x1b[35m"
#define COLOR_CYAN    "\x1b[36m"

// Estrutura para dados do cliente
typedef struct {
    int socket_fd;
    struct sockaddr_in address;
    char ip[INET_ADDRSTRLEN];
    int port;
} client_info_t;

// Estrutura para requisição HTTP
typedef struct {
    char method[16];
    char path[256];
    char version[16];
    char headers[2048];
    char body[4096];
} http_request_t;

// Estrutura para resposta HTTP
typedef struct {
    int status_code;
    char status_message[64];
    char content_type[64];
    char body[8192];
    size_t body_length;
} http_response_t;

// Estrutura para estatísticas do servidor
typedef struct {
    unsigned long total_requests;
    unsigned long active_connections;
    time_t start_time;
    pthread_mutex_t stats_mutex;
} server_stats_t;

// Funções de logging
void log_message(const char *level, const char *format, ...);
void log_info(const char *format, ...);
void log_warning(const char *format, ...);
void log_error(const char *format, ...);
void log_success(const char *format, ...);

// Funções do servidor
int create_server_socket(int port);
void *handle_client(void *arg);
void parse_http_request(const char *raw_request, http_request_t *request);
void build_http_response(http_response_t *response, int status_code, const char *content_type, const char *body);
void send_http_response(int client_fd, http_response_t *response);
void handle_get_request(http_request_t *request, http_response_t *response);
void handle_post_request(http_request_t *request, http_response_t *response);
void route_request(http_request_t *request, http_response_t *response);
const char *get_status_message(int status_code);

// Funções de utilidade
void signal_handler(int signal);
void cleanup_server(void);
void print_server_stats(void);
char *url_decode(const char *str);

// Variáveis globais
extern int server_socket_fd;
extern volatile sig_atomic_t keep_running;
extern server_stats_t server_stats;

#endif // SERVER_H