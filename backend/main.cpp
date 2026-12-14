#include "crow.h"
#include <array>
#include <random>
#include <string>

int main() {
    crow::SimpleApp app;
    const std::array<std::string, 3> choices{"rock", "paper", "scissors"};

    CROW_ROUTE(app, "/")([] {
        return crow::response{R"({"message":"Rock Paper Scissors C++ API","endpoint":"POST /api/play"})"};
    });

    CROW_ROUTE(app, "/api/play").methods(crow::HTTPMethod::Post)
    ([choices](const crow::request& req) {
        auto body = crow::json::load(req.body);
        if (!body || !body.has("choice") || !body["choice"].is_string())
            return crow::response(400, R"({"error":"choice must be rock, paper, or scissors"})");

        const std::string player = body["choice"].s();
        if (player != "rock" && player != "paper" && player != "scissors")
            return crow::response(400, R"({"error":"invalid choice"})");

        static thread_local std::mt19937 rng(std::random_device{}());
        std::uniform_int_distribution<int> dist(0, 2);
        const std::string computer = choices[dist(rng)];

        std::string result = "draw";
        if (player != computer) {
            const bool won =
                (player == "rock" && computer == "scissors") ||
                (player == "paper" && computer == "rock") ||
                (player == "scissors" && computer == "paper");
            result = won ? "win" : "lose";
        }

        crow::json::wvalue response;
        response["yourChoice"] = player;
        response["computerChoice"] = computer;
        response["result"] = result;
        return crow::response(response);
    });

    app.port(8080).multithreaded().run();
}
