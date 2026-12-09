// http_server.cpp — reads requests, sends API answers or website files.
#include "http_server.h"
#include <arpa/inet.h>
#include <csignal>
#include <fstream>
#include <iostream>
#include <sstream>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

namespace {

std::string contentTypeFor(const std::string& path) {
    auto ends = [&](const std::string& ext) {
        return path.size() >= ext.size() && path.compare(path.size() - ext.size(), ext.size(), ext) == 0;
    };
    if (ends(".html")) return "text/html; charset=utf-8";
    if (ends(".css"))  return "text/css; charset=utf-8";
    if (ends(".wasm")) return "application/wasm";
    if (ends(".webp")) return "image/webp";
    if (ends(".js"))   return "application/javascript; charset=utf-8";
    return "text/plain; charset=utf-8";
}

const char* statusText(int code) {
    switch (code) {
        case 200: return "OK";
        case 400: return "Bad Request";
        case 404: return "Not Found";
        default:  return "Error";
    }
}

// Read one full request: headers, then the body (using Content-Length).
bool readRequest(int client, Request& req) {
    std::string raw;
    char buf[4096];
    size_t headerEnd;
    while ((headerEnd = raw.find("\r\n\r\n")) == std::string::npos) {
        ssize_t n = recv(client, buf, sizeof(buf), 0);
        if (n <= 0 || raw.size() > 65536) return false;
        raw.append(buf, n);
    }

    std::istringstream head(raw.substr(0, headerEnd));
    head >> req.method >> req.path;

    size_t length = 0, pos = raw.find("Content-Length:");
    if (pos != std::string::npos && pos < headerEnd)
        length = std::stoul(raw.substr(pos + 15));

    req.body = raw.substr(headerEnd + 4);
    while (req.body.size() < length && length < 65536) {
        ssize_t n = recv(client, buf, sizeof(buf), 0);
        if (n <= 0) break;
        req.body.append(buf, n);
    }
    return true;
}

void sendResponse(int client, const Response& res) {
    std::ostringstream out;
    out << "HTTP/1.1 " << res.status << " " << statusText(res.status) << "\r\n"
        << "Content-Type: " << res.contentType << "\r\n"
        << "Content-Length: " << res.body.size() << "\r\n"
        << "Connection: close\r\n\r\n"
        << res.body;
    std::string data = out.str();
    send(client, data.data(), data.size(), 0);
}

}

HttpServer::HttpServer(int port, std::string staticDir) : port(port), staticDir(std::move(staticDir)) {}

void HttpServer::route(const std::string& method, const std::string& path, Handler h) {
    routes[method + " " + path] = std::move(h);
}

Response HttpServer::handle(const Request& req) {
    auto it = routes.find(req.method + " " + req.path);
    if (it != routes.end()) return it->second(req);
    if (req.method == "GET") return serveFile(req.path);
    return { 404, "application/json", "{\"error\":\"Not found\"}" };
}

Response HttpServer::serveFile(const std::string& path) {
    std::string clean = path.substr(0, path.find('?'));
    if (clean == "/") clean = "/index.html";
    if (clean.find("..") != std::string::npos) return { 404, "text/plain", "Not found" };

    std::ifstream file(staticDir + clean, std::ios::binary);
    if (!file) return { 404, "text/plain", "Not found" };
    std::stringstream content;
    content << file.rdbuf();
    return { 200, contentTypeFor(clean), content.str() };
}

void HttpServer::run() {
    signal(SIGPIPE, SIG_IGN);   // don't crash if the browser hangs up early

    int server = socket(AF_INET, SOCK_STREAM, 0);
    int yes = 1;
    setsockopt(server, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes));

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);   // only this computer

    if (bind(server, (sockaddr*)&addr, sizeof(addr)) < 0 || listen(server, 16) < 0) {
        std::cerr << "Could not start on port " << port << " (is it already in use?)\n";
        return;
    }
    std::cout << "Open http://localhost:" << port << " in your browser (Ctrl+C to stop)\n";

    while (true) {
        int client = accept(server, nullptr, nullptr);
        if (client < 0) continue;
        Request req;
        if (readRequest(client, req)) sendResponse(client, handle(req));
        close(client);
    }
}
