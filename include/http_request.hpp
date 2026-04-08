#pragma once
#include <string>
#include <unordered_map>

struct HttpRequest {
    std::string method;   // "GET", "POST"
    std::string target;   // "/health?x=1"
    std::string path;     // "/health"
    std::string query;    // "x=1"
    std::string version;  // "HTTP/1.1"
    std::unordered_map<std::string, std::string> headers;
    std::string body;
};
