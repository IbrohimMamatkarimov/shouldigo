// http_server.h — a tiny HTTP server (no libraries, just sockets).
#pragma once
#include <functional>
#include <map>
#include <string>

struct Request {
    std::string method;   // "GET", "POST", ...
    std::string path;     // "/api/decide"
    std::string body;
};

struct Response {
    int         status = 200;
    std::string contentType = "application/json";
    std::string body;
};

using Handler = std::function<Response(const Request&)>;

class HttpServer {
public:
    HttpServer(int port, std::string staticDir);
    void route(const std::string& method, const std::string& path, Handler h);
    void run();   // blocks forever

private:
    int port;
    std::string staticDir;                       // folder with index.html, css, js
    std::map<std::string, Handler> routes;       // key: "POST /api/decide"

    Response handle(const Request& req);
    Response serveFile(const std::string& path);
};
