#pragma once
#include "http_request.hpp"
#include <optional>
#include <string>

std::optional<HttpRequest> parse_http_request(const std::string& raw);
