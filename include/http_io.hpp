#pragma once
#define WIN32_LEAN_AND_MEAN
#include <winsock2.h>

#include <optional>
#include <string>

std::optional<std::string> recv_http_message(
    SOCKET client,
    size_t max_header_bytes = 32 * 1024,
    size_t max_body_bytes   = 1024 * 1024
);

bool send_all(SOCKET s, const char* data, size_t len);
