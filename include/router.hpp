#pragma once
#include "http_request.hpp"
#include "http_response.hpp"
#include <functional>
#include <string>
#include <vector>

using Handler = std::function<HttpResponse(const HttpRequest&)>;

class Router {
public:
    void get(const std::string& path, Handler h);
    void post(const std::string& path, Handler h);

    // supports exact matches + very simple "/users/:id" style
    HttpResponse route(const HttpRequest& req) const;

private:
    struct Route {
        std::string method;
        std::string path_pattern;
        Handler handler;
    };

    std::vector<Route> routes_;

    static bool match(const std::string& pattern, const std::string& path, std::string& out_param);
};
