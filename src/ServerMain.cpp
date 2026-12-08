#define WIN32_LEAN_AND_MEAN
#include "SearchEngine.h"

#include <httplib.h>
#include <nlohmann/json.hpp>

#include <cstdlib>
#include <exception>
#include <iostream>
#include <string>

namespace {
using nlohmann::json;

json errorBody(const std::string& message) {
    return json{{"error", message}};
}

void sendJson(httplib::Response& response, const json& body, int status = 200) {
    response.status = status;
    response.set_content(body.dump(), "application/json; charset=utf-8");
    response.set_header("Cache-Control", "no-store");
}
} // namespace

int main(int argc, char* argv[]) {
    std::string dataFolder = "data";
    std::string webFolder = "web";
    int port = 8080;

    for (int i = 1; i < argc; ++i) {
        const std::string argument = argv[i];
        if (argument == "--data" && i + 1 < argc) {
            dataFolder = argv[++i];
        } else if (argument == "--web" && i + 1 < argc) {
            webFolder = argv[++i];
        } else if (argument == "--port" && i + 1 < argc) {
            try {
                port = std::stoi(argv[++i]);
            } catch (const std::exception&) {
                std::cerr << "Invalid port number.\n";
                return 2;
            }
            if (port < 1 || port > 65535) {
                std::cerr << "Port must be between 1 and 65535.\n";
                return 2;
            }
        } else {
            std::cerr << "Usage: server.exe [--data folder] [--web folder] [--port number]\n";
            return 2;
        }
    }

    SearchEngine engine(dataFolder);
    if (!engine.isReady()) {
        std::cerr << "Could not load searchable documents from: " << dataFolder << '\n'
                  << "Run the server from the project root or pass --data.\n";
        return 1;
    }

    httplib::Server server;
    if (!server.set_mount_point("/", webFolder)) {
        std::cerr << "Could not serve frontend directory: " << webFolder << '\n'
                  << "Run the server from the project root or pass --web.\n";
        return 1;
    }

    server.Get("/api/search", [&engine](const httplib::Request& request,
                                        httplib::Response& response) {
        try {
            const std::string query = request.has_param("q") ? request.get_param_value("q") : "";
            const std::vector<SearchResult> results = engine.search(query);
            json items = json::array();
            for (const SearchResult& result : results) {
                items.push_back({
                    {"documentId", result.documentId},
                    {"filename", result.filename},
                    {"score", result.relevanceScore},
                    {"snippet", result.snippet}
                });
            }
            sendJson(response, json{{"query", query}, {"results", std::move(items)}});
        } catch (const std::exception& exception) {
            sendJson(response, errorBody(exception.what()), 500);
        }
    });

    server.Get("/api/suggest", [&engine](const httplib::Request& request,
                                         httplib::Response& response) {
        const std::string prefix = request.has_param("q") ? request.get_param_value("q") : "";
        const std::vector<std::string> suggestions = engine.suggest(prefix);
        sendJson(response, json{{"suggestions", suggestions}});
    });

    std::cout << "Loaded " << engine.documentCount() << " legal documents.\n"
              << "Open http://127.0.0.1:" << port << "/ in your browser.\n"
              << "Press Ctrl+C to stop the server.\n";
    if (!server.listen("127.0.0.1", port)) {
        std::cerr << "Could not start server on 127.0.0.1:" << port
                  << " (the port may already be in use).\n";
        return 1;
    }
    return 0;
}
