// main.cpp — starts everything.
#include "api.h"
#include "history.h"
#include "http_server.h"
#include <cstdlib>
#include <ctime>

int main(int argc, char* argv[]) {
    srand((unsigned)time(0));
    history::load();

    // Website files live in ../frontend (you can pass another folder as the first argument)
    const char* frontendDir = argc > 1 ? argv[1] : "../frontend";

    HttpServer server(8080, frontendDir);
    registerApiRoutes(server);
    server.route("GET", "/js/runtime.js", [](const Request&) -> Response {
        return {200, "text/javascript; charset=utf-8", "window.ClassActNative = true;"};
    });
    server.run();
    return 0;
}
