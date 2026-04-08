#include "http_io.hpp"
#include "http_parser.hpp"

#include <cctype>
#include <cerrno>
#include <cstdlib>
#include <limits>

static bool parse_content_length(const HttpRequest& req, size_t& out_len) {
    out_len = 0;
    auto it = req.headers.find("content-length");
    if (it == req.headers.end()) return true; // no body (or chunked; not supported yet)

    // trim spaces
    std::string s = it->second;
    while (!s.empty() && std::isspace((unsigned char)s.front())) s.erase(s.begin());
    while (!s.empty() && std::isspace((unsigned char)s.back())) s.pop_back();
    if (s.empty()) return false;

    char* end = nullptr;
    errno = 0;
    unsigned long long v = std::strtoull(s.c_str(), &end, 10);
    if (errno != 0 || end == s.c_str() || *end != '\0') return false;
    if (v > std::numeric_limits<size_t>::max()) return false;

    out_len = (size_t)v;
    return true;
}

std::optional<std::string> recv_http_message(
    SOCKET client,
    size_t max_header_bytes,
    size_t max_body_bytes
) {
    const std::string sep = "\r\n\r\n";
    std::string data;
    data.reserve(8192);

    char buf[4096];

    //here we read until end of headers
    while (true) {
        auto pos = data.find(sep);
        if (pos != std::string::npos) break;

        int n = recv(client, buf, (int)sizeof(buf), 0);
        if (n <= 0) return std::nullopt;
        data.append(buf, n);

        if (data.size() > max_header_bytes) return std::nullopt; // header too large
    }

    //now we need to determine how many body bytes we need (Content-Length)

    auto header_end = data.find(sep) + sep.size();
    auto reqOpt = parse_http_request(data.substr(0, header_end));
    if (!reqOpt) return std::nullopt;

    size_t content_len = 0;
    if (!parse_content_length(*reqOpt, content_len)) return std::nullopt;
    if (content_len > max_body_bytes) return std::nullopt;

    //Read body until we have exactly Content-Length bytes
    size_t have_body = data.size() - header_end;
    while (have_body < content_len) {
        size_t need = content_len - have_body;
        int to_read = (int)std::min<size_t>(sizeof(buf), need);
        int n = recv(client, buf, to_read, 0);
        if (n <= 0) return std::nullopt;

        data.append(buf, n);
        have_body += (size_t)n;
    }

    //If we received extra bytes (pipelining), ignore for now
    if (have_body > content_len) {
        data.resize(header_end + content_len);
    }

    return data;
}

bool send_all(SOCKET s, const char* data, size_t len) {
    size_t sent = 0;
    while (sent < len) {
        int n = send(s, data + sent, (int)(len - sent), 0);
        if (n <= 0) return false;
        sent += (size_t)n;
    }
    return true;
}
