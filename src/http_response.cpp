#include "http_response.hpp"
#include <sstream> 

std::string HttpResponse::to_string() const {
    std::ostringstream out;
    out << "HTTP/1.1 " << status_code << " " << status_text << "\r\n";
    out << "Content-Length: " << body.size() << "\r\n";
    if (!headers.contains("Content-Type")) {
        out << "Content-Type: text/plain; charset=utf-8\r\n";
    }
    for (const auto& [key, value] : headers) {
        out << key << ": " << value << "\r\n";
    }
    out << "Connection: close\r\n\r\n";
    out << body;
    return out.str();
}