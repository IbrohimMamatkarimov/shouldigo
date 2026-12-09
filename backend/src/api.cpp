// api.cpp — turns HTTP requests into scoring/history calls and JSON answers.
//
//   POST   /api/decide    body: attendance=85&importance=5&...  → one verdict
//   GET    /api/history                                         → all verdicts
//   DELETE /api/history                                         → wipe history
#include "api.h"
#include "history.h"
#include "scoring.h"
#include <map>
#include <sstream>

namespace {

// "a=1&b=2" → { a: "1", b: "2" }
std::map<std::string, std::string> parseForm(const std::string& body) {
    std::map<std::string, std::string> out;
    std::stringstream ss(body);
    std::string pair;
    while (std::getline(ss, pair, '&')) {
        size_t eq = pair.find('=');
        if (eq != std::string::npos) out[pair.substr(0, eq)] = pair.substr(eq + 1);
    }
    return out;
}

// Same idea as askNumber() in the original: must be a number inside [lo, hi].
bool readNumber(std::map<std::string, std::string>& form, const std::string& key,
                double lo, double hi, double& out) {
    std::stringstream ss(form[key]);
    char extra;
    if (!(ss >> out) || (ss >> extra)) return false;
    return out >= lo && out <= hi;
}

std::string escapeJson(const std::string& s) {
    std::string out;
    for (char c : s) {
        if (c == '"' || c == '\\') out += '\\';
        out += c;
    }
    return out;
}

std::string toJson(const Record& r) {
    return "{\"score\":" + std::to_string(r.score) +
           ",\"type\":\"" + escapeJson(r.type) +
           "\",\"verdict\":\"" + escapeJson(r.verdict) +
           "\",\"reason\":\"" + escapeJson(r.reason) + "\"}";
}

Response badInput(const std::string& field) {
    return { 400, "application/json",
             "{\"error\":\"Bro, '" + field + "' is not valid. Try again.\"}" };
}

Response decideHandler(const Request& req) {
    auto form = parseForm(req.body);
    double attendance, importance, distance, sleep, strictness, weather;

    if (!readNumber(form, "attendance", 0, 100, attendance)) return badInput("attendance");
    if (!readNumber(form, "importance", 1, 10,  importance)) return badInput("importance");
    if (!readNumber(form, "distanceKm", 0, 200, distance))   return badInput("distance");
    if (!readNumber(form, "sleepHours", 0, 24,  sleep))      return badInput("sleep");
    if (!readNumber(form, "strictness", 1, 10,  strictness)) return badInput("strictness");
    if (!readNumber(form, "weather",    1, 5,   weather))    return badInput("weather");

    Situation s{ attendance, (int)importance, distance, sleep, (int)strictness, (int)weather };
    Record r = decide(s);
    history::add(r);
    return { 200, "application/json", toJson(r) };
}

Response historyHandler(const Request&) {
    std::string json = "[";
    const auto& list = history::all();
    for (size_t i = 0; i < list.size(); i++) {
        if (i > 0) json += ",";
        json += toJson(list[i]);
    }
    return { 200, "application/json", json + "]" };
}

Response clearHandler(const Request&) {
    history::clear();
    return { 200, "application/json", "{\"ok\":true}" };
}

}

void registerApiRoutes(HttpServer& server) {
    server.route("POST",   "/api/decide",  decideHandler);
    server.route("GET",    "/api/history", historyHandler);
    server.route("DELETE", "/api/history", clearHandler);
}
