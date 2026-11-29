#include "bianlingo/bundle.hpp"
#include "bianlingo/localization.hpp"
#include <iostream>
#include <stdexcept>

using namespace bl;
namespace {
void require(bool value, const char *message) {
    if (!value) throw std::runtime_error(message);
}
}
int main() {
    try {
        const auto messages = bundled_json("message-locales.json");
        for (auto entry = messages.begin(); entry != messages.end(); ++entry) {
            require(!contains_han(entry.key()), "The default notification contains Han characters");
            const auto chinese = entry.value().at("zh").get<std::string>();
            require(!chinese.empty(), "A notification has no Chinese translation");
            require(notification_text_for_language(entry.key(), "zh") == chinese,
                    "Chinese notification translation is missing");
            const auto turkish = entry.value().at("tr").get<std::string>();
            require(!turkish.empty(), "A notification has no Turkish translation");
            for (const auto &language : ui_languages) {
                const auto expected = language.code == "zh" ? chinese : language.code == "tr" ? turkish : entry.key();
                require(notification_text_for_language(entry.key(), language.code) == expected,
                        "Notification does not follow the selected language");
                require(notification_text_for_language(turkish, language.code) == expected,
                        "Turkish notification cannot switch language");
            }
        }
        const std::string mac = "Could not identify this Mac";
        require(notification_text_for_language(mac, "ja") == mac &&
                    notification_text_for_language(mac, "zh") != mac,
                "Platform exceptions do not follow the notification language policy");
        const std::string http = "The local Ollama request failed (HTTP 503); check the model name and Ollama service";
        const auto localized_http = notification_text_for_language(http, "zh");
        require(localized_http != http && localized_http.find("503") != std::string::npos &&
                    notification_text_for_language(localized_http, "ko") == http,
                "A structured error lost its status code or cannot switch back to English");
        const auto turkish_http = notification_text_for_language(localized_http, "tr-TR");
        require(turkish_http == "Yerel Ollama isteği başarısız (HTTP 503); model adını ve Ollama hizmetini kontrol edin" &&
                    notification_text_for_language(turkish_http, "en") == http,
                "Turkish structured error lost its code or cannot switch languages");
        const std::string replay = "Replay batch 7: new 2, already received 4, incomplete 1";
        const auto chinese_replay = notification_text_for_language(replay, "zh");
        require(chinese_replay != replay && notification_text_for_language(chinese_replay, "fr") == replay,
                "Replay notification counts changed across languages");
        const std::string path = "E:/models/日本語/模型.bin";
        const std::string prefix = "Runtime replacement and rollback failed; the previous runtime is retained at ";
        const auto localized_path = notification_text_for_language(prefix + path, "zh");
        require(localized_path.ends_with(path) && notification_text_for_language(localized_path, "de") == prefix + path,
                "Notification localization changed an opaque Unicode path");
        const auto turkish_path = notification_text_for_language(localized_path, "tr");
        require(turkish_path.ends_with(path) && notification_text_for_language(turkish_path, "en") == prefix + path,
                "Turkish notification changed an opaque Unicode path");
        const auto turkish_replay = notification_text_for_language(chinese_replay, "tr");
        require(turkish_replay == "Tekrar partisi 7: yeni 2, zaten alınmış 4, eksik 1" &&
                    notification_text_for_language(turkish_replay, "zh") == chinese_replay,
                "Turkish replay counts changed across languages");
        require(notification_text_for_language(http + "\n" + replay + "\n", "tr") ==
                    turkish_http + "\n" + turkish_replay + "\n",
                "Turkish multiline notifications lost lines");
        const std::string compatible = "Compatible: desktop 0.2.12, addon 0.2.11.";
        const auto turkish_compatible = notification_text_for_language(compatible, "tr");
        require(turkish_compatible == "Uyumlu: masaüstü 0.2.12, eklenti 0.2.11." &&
                    notification_text_for_language(turkish_compatible, "en") == compatible &&
                    notification_text_for_language("Compatible: desktop Alice, addon Bob.", "tr") ==
                        "Compatible: desktop Alice, addon Bob.",
                "Version notification changed components or matched arbitrary text");
        require(ui_text_for_language("Save", "ja") != "Save" &&
                    ui_text_for_language(mac, "ja") == mac,
                "Interface localization was replaced by notification localization");
        require(notification_text_for_language("HTTP_ERROR_403", "zh") == "HTTP_ERROR_403",
                "An unknown machine error code was altered");
        require(ui_text_for_language("Save", "tr_TR") == "Kaydet" &&
                    notification_text_for_language("HTTP_ERROR_403", "tr") == "HTTP_ERROR_403",
                "Turkish UI tag normalization or verbatim fallback failed");
        std::cout << "PASS English-default, Chinese and Turkish notifications, codes, counts, language switching and opaque paths\n";
        return 0;
    } catch (const std::exception &error) { std::cerr << error.what() << '\n'; return 1; }
}
