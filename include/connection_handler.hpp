#pragma once
#define WIN32_LEAN_AND_MEAN
#include <winsock2.h>

class Router;

void handle_client(SOCKET client, const Router& router);