#include "router.hpp"

static HttpResponse not_found() {
    HttpResponse r;
    r.status_code = 404;
    r.status_text = "Not Found";
    r.body = "Not Found\n";
    return r;
}

void Router::get(const std::string& path, Handler h) {
    routes_.push_back(Route{"GET", path, std::move(h)});
}

void Router::post(const std::string& path, Handler h) {
    routes_.push_back(Route{"POST", path, std::move(h)});
}

bool Router::match(const std::string& pattern, const std::string& path, std::string& out_param) {
    out_param.clear();

    // Exact match
    if (pattern == path) return true;

    // Very simple param match: "/users/:id"
    const std::string prefix = "/users/:";
    if (pattern.rfind(prefix, 0) == 0) {
        const std::string want = "/users/";
        if (path.rfind(want, 0) == 0 && path.size() > want.size()) {
            out_param = path.substr(want.size());
            return true;
        }
    }

    return false;
}

HttpResponse Router::route(const HttpRequest& req) const {
    for (const auto& r : routes_) {
        if (r.method != req.method) continue;

        std::string param;
        if (match(r.path_pattern, req.path, param)) {
            // (Later we’ll store path params properly; for now we keep it simple)
            return r.handler(req);
        }
    }
    return not_found();
}
