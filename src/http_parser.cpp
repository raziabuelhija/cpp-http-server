#include "../include/http_parser.hpp"
#include <algorithm>
#include <cctype>
#include <sstream>



static inline std::string trim(std::string s) {
    auto not_space = [](unsigned char c){ return !std::isspace(c); };
    s.erase(s.begin(), std::find_if(s.begin(), s.end(), not_space));
    s.erase(std::find_if(s.rbegin(), s.rend(), not_space).base(), s.end());
    return s;
}

static inline std::string to_lower(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(),
                   [](unsigned char c){ return (char)std::tolower(c); });
    return s;
}

std::optional<HttpRequest> parse_http_request(const std::string& raw) {
    // Split head and body
    const std::string sep = "\r\n\r\n";
    auto pos = raw.find(sep);
    if (pos == std::string::npos) return std::nullopt;

    std::string head = raw.substr(0, pos);
    std::string body = raw.substr(pos + sep.size());

    std::istringstream in(head);
    std::string request_line;
    if (!std::getline(in, request_line)) return std::nullopt;
    if (!request_line.empty() && request_line.back() == '\r') request_line.pop_back();

    std::istringstream rl(request_line);
    HttpRequest req;
    if (!(rl >> req.method >> req.target >> req.version)) return std::nullopt;

    // Split target into path + query
    auto qpos = req.target.find('?');
    req.path = (qpos == std::string::npos) ? req.target : req.target.substr(0, qpos);
    req.query = (qpos == std::string::npos) ? "" : req.target.substr(qpos + 1);

    // Headers
    std::string line;
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) break;

        auto colon = line.find(':');
        if (colon == std::string::npos) continue;

        std::string key = to_lower(trim(line.substr(0, colon)));
        std::string val = trim(line.substr(colon + 1));
        req.headers[key] = val;
    }

    req.body = body;
    return req;
}
