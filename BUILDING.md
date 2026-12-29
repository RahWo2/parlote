# Building Parlote

A Windows app in C++ and Rust (a single .exe). The window is an HTML page opened in Edge in app mode, served on 127.0.0.1. The comments in the code are in French.

- `src/audio.cpp`: microphone and Discord sound (WASAPI, per-process loopback)
- `src/appli.cpp`: speech splitting, conversations, model download, local server, Ctrl+Alt+G shortcut
- `src/robot.h`: starts the Discord bot (`Parlote.exe --bot`) and receives each person's voice
- `src/maj.h`: updates. Parlote reads `https://rahwo2.github.io/parlote/version.json`, downloads the file, checks its size and SHA-256, and puts the old version back if the new one doesn't start
- `src/moteur.cpp`: transcription with whisper.cpp, in a separate process
- `src/tri.js`: the sorting request, in French and in English, sent to Claude Code (`claude -p`, with no tools) or copied for claude.ai with a free account
- `src/page.src.html`: the whole interface and the prompt texts, in French
- `langues/`: one file per language, one text per line, in the same order as `langues/fr.txt`. `python3 outils/langues.py` checks them: same number of lines, `{0}` and `{1}` kept, no `"`, `\`, `<`, `>` or `&`. To add a language, add a file and its code in `langue_appli()` (`src/appli.cpp`)
- `outils/page.py`: builds the page, the list of texts included in the app and `gardien/src/langues.js`
- `bot/`: the Discord bot, in Rust. It receives the audio directly from Discord. `bot/songbird` is a modified copy of songbird 0.6.1
- `gardien/`: the small server that keeps the token of the shared bot (Cloudflare Workers). No audio goes through it
- `site/`: the website, in four languages. `python3 site/construire.py` writes the pages into `docs/`: change `site/textes.py`, `site/legal.py` or `site/site.css`, not the pages. `python3 site/og.py` redraws the picture shown when a link is shared (Playwright)

## Building

On Linux (or WSL) with `g++-mingw-w64-x86-64-posix`, `cmake`, `ninja`, `glslc`, `libvulkan-dev` and Rust.
The paths are written for `/home/claude`: change them in `construire.sh`, `mingw.cmake`, `outils/page.py` and `outils/langues.py`. `outils/page.py` reads the fonts from `polices/`.

1. Clone whisper.cpp v1.9.6 into `wcpp/`, copy the `vulkan`, `vk_video` and `spirv` headers into `vkwin/include/`.
2. Configure with `mingw.cmake`, `-DGGML_VULKAN=ON -DGGML_OPENMP=OFF -DBUILD_SHARED_LIBS=OFF -DGGML_NATIVE=OFF -DGGML_AVX2=ON -DGGML_FMA=ON -DGGML_F16C=ON` and the C/C++ options `-include compat.h -D_WIN32_WINNT=0x0A00 -Wa,-muse-unaligned-vector-move -fno-ipa-ra`, then `ninja whisper` in `b_vk/`.
   `-fno-ipa-ra` is essential: without it, the engine crashes on the first computation.
3. Build the bot: in `bot/`, `cargo build --release --lib --target x86_64-pc-windows-gnu`, with the `x86_64-w64-mingw32-*-posix` compilers (the released .exe was built with `-Zbuild-std=std,panic_abort` on top).
4. `python3 outils/page.py`, then `./construire.sh`.

## Releasing a version

1. `python3 outils/version.py 1.2.0`, then describe the changes in `CHANGELOG.md`.
2. Build, copy `Parlote.exe` into `telecharger/`, commit and push.
3. `python3 outils/version.py` writes `docs/version.json` with the address of the file in that commit, its size and its SHA-256. Commit and push: once the site is online, Parlote offers the new version when it opens, or at its next check, every six hours.

`python3 outils/licences.py` rebuilds `THIRD-PARTY-LICENSES.md`.
