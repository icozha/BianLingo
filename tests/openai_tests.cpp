#include "bianlingo/provider.hpp"
#include <iostream>
#include <stdexcept>
using namespace bl;
namespace {
void check(bool ok, const char *message) { if (!ok) throw std::runtime_error(message); }
}
int main() {
    try {
        auto profile = new_openai_connection("preset-openai");
        validate_connections(Json::array({profile}), "preset-openai");
        check(!provider_key_ready(profile) && profile["key"] == "" && profile["headers"].empty() &&
                  profile["balance"]["type"] == "none", "OpenAI starter inherited credentials or balance settings");
        bool missing_key = false;
        try { provider_request(profile, "translate", "hello"); }
        catch (const std::exception &) { missing_key = true; }
        check(missing_key, "OpenAI sent a request without a key");
        profile["key"] = "synthetic-openai-key";
        const auto request = provider_request(profile, "Türkçeye çevir", "Hello, Alice!");
        check(request.url == "https://api.openai.com/v1/responses" &&
                  request.headers.at("Authorization") == "Bearer synthetic-openai-key" &&
                  request.body.at("model") == "gpt-6.1-terra" && request.body.at("instructions") == "Türkçeye çevir" &&
                  request.body.at("input") == "Hello, Alice!" && request.body.at("store") == false &&
                  request.body.at("reasoning").at("effort") == "none" && !request.body.contains("thinking"),
              "OpenAI URL, auth, prompt, model or parameters are incorrect");
        const auto result = provider_result(profile, Json{
            {"status", "completed"},
            {"output", Json::array({{{"type", "message"}, {"content", Json::array({
                {{"type", "output_text"}, {"text", "Merhaba, Alice!"}}})}}})},
            {"usage", {{"input_tokens", 12}, {"output_tokens", 4}, {"total_tokens", 16}}}});
        check(result.error.empty() && result.text == "Merhaba, Alice!" && result.usage.at("total_tokens") == 16,
              "OpenAI response text or usage was lost");
        auto seeded = add_default_api_connections(Json::array({profile}), 1);
        check(seeded == Json::array({profile}), "OpenAI upgrade resurrected a deleted Gemini starter");
        profile["id"] = "custom-openai";
        profile["base_url"] = "https://api.openai.com:443/v1";
        check(add_default_api_connections(Json::array({profile}), 1) == Json::array({profile}),
              "Existing official OpenAI connection was duplicated or modified");
        profile["base_url"] = "https://api.openai.com.evil.invalid/v1";
        seeded = add_default_api_connections(Json::array({profile}), 1);
        check(seeded.size() == 2 && seeded[0] == profile && seeded[1]["key"] == "", "OpenAI detection used an unsafe prefix");
        check(add_default_api_connections(Json::array({profile}), 2) == Json::array({profile}),
              "Saved OpenAI deletion was ignored");
        auto full = Json::array();
        for (int i = 0; i < 32; ++i) full.push_back(new_connection("full-" + std::to_string(i)));
        check(add_default_api_connections(full, 1) == full, "OpenAI starter exceeded connection capacity");
        std::cout << "PASS OpenAI preset, auth, Unicode request/response, usage, migration, saved deletion and capacity\n";
        return 0;
    } catch (const std::exception &e) { std::cerr << e.what() << '\n'; return 1; }
}
