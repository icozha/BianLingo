# Turkish support and validation scope

This change adds `tr` as an independent interface preference. `tr`, `tr-TR`, `tr_TR` and case variants normalize to Turkish; unsupported system locales retain English fallback. UI language does not select a model or change a saved chat/output target.

## Included

- Turkish coverage for every existing UI and notification entry, built-in prompts, usage counters, usage/privacy summaries and preview translations.
- Notification switching between English, Chinese and Turkish, including numeric templates, opaque Unicode paths, aliases and multiline messages. Other interface languages retain English notifications.
- Turkish in the manual output-language picker and local `en-tr` / `tr-en` routing.
- Addon Turkish strings with persisted `/bl language tr`; `/reload` refreshes existing windows. `/bl language system|en|zh|tr` does not change the game or desktop locale. Unknown choices leave the preference unchanged.
- A pinned English-to-Turkish CTranslate2 catalog entry, original/conversion model cards, attribution and measured file hashes. No model weights are added to the repository.
- A credential-free OpenAI Responses starter, versioned migration, saved-deletion behavior and protocol tests. See [Providers](PROVIDERS.md).
- [Turkish README](../README.tr.md) and source-export inclusion.

## Model evidence

The six `en-tr` files were downloaded from the pinned converter revision and hashed from actual bytes. Sizes and available LFS SHA-256 metadata were compared against the publisher API; all matched. The six existing `tr-en` files were also downloaded and compared to their committed catalog sizes/hashes. Values were not inferred from model names or filled with placeholders.

The original English-to-Turkish model declares CC-BY-4.0, despite the converter's claim of inherited Apache-2.0. Both notices are retained; the original terms remain applicable. The original checkpoint actually used by the converter is unrecorded. A current upstream license-evidence revision is not represented as the conversion-input checkpoint.

`resources/model-evidence/ctranslate2/en-tr/native-smoke.json` records actual synthetic inputs/outputs from the v0.2.12 native BLCT3 worker. The downloaded v0.2.12 Windows archive matched its published SHA-256, `bed5e56c6da05b81ea67c1a254d3a1fc068a38c8427ab40b83289f7e739e3c1b`; the worker matched its included hash. The worker source is unchanged by this change.

Both directions returned translations, preserved link placeholders and retained whitespace around link-only input. These checks establish functional inference, not translation accuracy: one English sample dropped “Meet at” and one Turkish sample omitted the greeting. Review output before sending it. No new quality or performance benchmark is claimed.

## Automated checks

Normal CMake/CTest includes `localization`, `notifications`, `localization_catalog`, `openai`, the existing provider/prompt/settings/account tests and a Turkish Windows UI smoke configuration. The Lua 5.1 sender regression additionally exercises Turkish characters, saved addon language overrides and full Forever identities with interface `16001`.

For a configured Windows development build:

```powershell
cmake --build build --config Release --parallel 3
ctest --test-dir build -C Release --output-on-failure
python tests/localization_catalog_tests.py
python tests/bridge_lua_tests.py --fixtures build/lua-packets.json
python tools/compliance.py
python tests/compliance_tests.py
```

See [Building](BUILDING.md) for the full prerequisites. Resource-only and focused native tests do not replace the complete MSVC application build, packaged startup checks or interactive layout review.

## Forever boundary

The inspected installed client was Forever `1.60.1.71139`, product flavor `wowf`. The repository's main, Forever and Camelot TOCs include/declare `16001`. The existing sender regression enforces protected-chat refusal and covers replay, layout synchronization, names and alternate client APIs; the Turkish case adds UTF-8 payload and persisted-language coverage.

No files in the installed game were changed. No live-game capture, overlay layout, reply paste or message transmission was claimed as validated by these simulations. A live end-to-end test still needs a matching desktop build and addon, `/reload`, `/bl language tr`, `/bl version`, a visible game window and a manual check of incoming English and outgoing Turkish text.

This branch is a review candidate. The upstream release approval/fingerprint is not an approval of these changes, and the patch does not modify that record to claim otherwise. No upstream pull request or release is sent automatically.
