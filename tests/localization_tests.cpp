#include "bianlingo/bundle.hpp"
#include "bianlingo/localization.hpp"
#include "bianlingo/prompts.hpp"
#include "bianlingo/quick_reply.hpp"
#include "bianlingo/chat_preview.hpp"
#include <algorithm>
#include <iostream>
#include <stdexcept>

using namespace bl;
namespace {
void check(bool ok, const char *message) { if (!ok) throw std::runtime_error(message); }
}
int main() {
    try {
        for (auto tag : {"tr", "tr-TR", "tr_TR", "TR-tr"})
            check(normalized_ui_language(tag) == "tr" && ui_text_for_language("Save", tag) == "Kaydet",
                  "Turkish locale tag did not resolve");
        check(normalized_ui_language("troll") == "en" && !supported_ui_language("tr-TR"),
              "Unknown locale or persisted choice was accepted");
        set_ui_language_preference("tr");
        check(ui_language() == "tr" && ui_text("Turkish") == "Türkçe", "Turkish preference is not selectable");
        const auto dictionary = bundled_json("ui-locales.json");
        for (const auto &entry : dictionary) check(entry.contains("tr") && !entry.at("tr").get<std::string>().empty(),
                                                  "Turkish UI entry missing");
        const auto prompts = default_prompt_settings("tr-TR");
        for (auto field : {"incoming_prompt", "outbound_template", "outbound_default_template"})
            check(prompts.at(field).get<std::string>().find("{language}") != std::string::npos,
                  "Turkish prompt lost the language placeholder");
        check(prompts.at("outbound_template") != prompts.at("outbound_default_template"), "Output styles collapsed");
        check(local_translation_pair(true, "Hello, friend", "", "tr") == "en-tr" &&
                  local_translation_pair(false, "Merhaba", "English", "tr") == "tr-en" &&
                  local_translation_pair(false, "Hello", "Turkish", "en-US") == "en-tr",
              "Turkish model direction is incorrect");
        bool same = false;
        try { local_translation_pair(false, "Merhaba", "Turkish", "tr"); }
        catch (const std::exception &) { same = true; }
        check(same, "Same-language translation was accepted");
        check(std::any_of(output_languages.begin(), output_languages.end(), [](const auto &p) {
            return p.second == "Turkish";
        }), "Turkish output choice is missing");
        check(local_translation_pair(true, "Hello", "", "fr") == "en-fr", "UI preference changed chat target routing");
        const auto preview = chat_preview_messages(100);
        check(preview.front().translation == "Herkese merhaba!", "Turkish preview missing");
        check(bundled_notices().find("bağımsız") != std::string::npos, "Turkish usage notice missing");
        set_ui_language_preference("en");
        check(ui_text("Save") == "Save", "Could not switch back to English");
        std::cout << "PASS Turkish catalogue, locale variants, preference, prompts, output choice, routing, preview and notices\n";
        return 0;
    } catch (const std::exception &e) { std::cerr << e.what() << '\n'; return 1; }
}
