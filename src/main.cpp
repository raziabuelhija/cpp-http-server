#include "http_request.hpp"
#include "http_response.hpp"
#include "router.hpp"
#include "thread_pool.hpp"
#include "../include/http_response.hpp"
#include "../include/router.hpp"
#include "../include/thread_pool.hpp"
#include "../include/connection_handler.hpp"
#include "../include/router.hpp"
#define WIN32_LEAN_AND_MEAN
#include <winsock2.h>
#include <ws2tcpip.h>
#include <cstdlib>
#include <iostream>
#include <string>


static void die(const char* msg) {
    std::cerr << msg << " (WSAError=" << WSAGetLastError() << ")\n";
    std::exit(1);
}


int main() {
    constexpr int PORT = 8080;

    //Init WinSock
    WSADATA wsa{};
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        std::cerr << "WSAStartup failed\n";
        return 1;
    }

    //Create listening socket
    int server = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (server == INVALID_SOCKET) die("socket");

    //Allow quick restart
    BOOL reuse = TRUE;
    setsockopt(server, SOL_SOCKET, SO_REUSEADDR, (const char*)&reuse, sizeof(reuse));

    //This struct describes: what IP + port should this server bind to
    sockaddr_in addr{};
    addr.sin_family = AF_INET;//IPv4
    addr.sin_port = htons(PORT);
    addr.sin_addr.s_addr = htonl(INADDR_ANY);//listen to all local addresses 

    //This attaches our socket to an address
    if (bind(server, (sockaddr*)&addr, sizeof(addr)) == SOCKET_ERROR) die("bind");
    //this line make our socket as a server socket and ready to accept client connection.
    if (listen(server, SOMAXCONN) == SOCKET_ERROR) die("listen");

    std::cout << "Listening on http://localhost:" << PORT << "/\n";
    std::cout << 5555 << "\n";
    Router router;

    router.get("/health", [](const HttpRequest&) {
        HttpResponse r;
        r.body = "OK\n";
        return r;
    });

    router.get("/", [](const HttpRequest&) {
        HttpResponse r;
        r.body = "Welcome! Try /health or POST /echo\n";
        return r;
    });

    router.post("/echo", [](const HttpRequest& req) {
        HttpResponse r;
        r.body = req.body;
        return r;
    });

    router.get("/users/:id", [](const HttpRequest&) {
        HttpResponse r;
        r.body = "User endpoint (coming soon)\n";
        return r;
    });

    size_t nthreads = std::thread::hardware_concurrency();
    if (nthreads == 0) nthreads = 4;
    ThreadPool pool(nthreads);
    //Accept loop
    while (true) {
        SOCKET client = accept(server, nullptr, nullptr);
        if (client == INVALID_SOCKET) {
            continue;
        }

        // Push work to the pool.
        pool.submit([client, &router]() mutable {
            handle_client(client, router);
        });
    }

    // Not reached normally
    closesocket(server);
    WSACleanup();
    return 0;
}
