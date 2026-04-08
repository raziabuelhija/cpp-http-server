#include "connection_handler.hpp"

#include "http_io.hpp"
#include "http_parser.hpp"
#include "router.hpp"
#include "http_response.hpp"

#include <string>

void handle_client(SOCKET client, const Router& router) {
    // Make sure we always close the socket
    auto close_guard = [&]() {
        if (client != INVALID_SOCKET) {
            closesocket(client);
            client = INVALID_SOCKET;
        }
    };

    try {
        auto rawOpt = recv_http_message(client);
        if (!rawOpt) {
            const std::string bad =
                "HTTP/1.1 400 Bad Request\r\nContent-Length: 0\r\nConnection: close\r\n\r\n";
            send_all(client, bad.c_str(), bad.size());
            close_guard();
            return;
        }

        auto reqOpt = parse_http_request(*rawOpt);
        if (!reqOpt) {
            const std::string bad =
                "HTTP/1.1 400 Bad Request\r\nContent-Length: 0\r\nConnection: close\r\n\r\n";
            send_all(client, bad.c_str(), bad.size());
            close_guard();
            return;
        }

        HttpResponse respObj = router.route(*reqOpt);
        std::string resp = respObj.to_string();
        send_all(client, resp.c_str(), resp.size());
        close_guard();
    } catch (...) {
        // If something unexpected happens, just close the connection.
        close_guard();
    }
}