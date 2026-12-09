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
    server.run();
    return 0;
}
