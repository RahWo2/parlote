# Compiler Parlote

Appli Windows en C++ (un seul .exe). La fenêtre est une page HTML ouverte dans Edge en mode appli, servie sur 127.0.0.1.

- `src/audio.cpp` : micro et son de Discord (WASAPI, boucle audio par processus)
- `src/appli.cpp` : découpage de la parole, conversations, téléchargement du modèle, serveur local, raccourci Ctrl+Alt+G
- `src/moteur.cpp` : transcription avec whisper.cpp, dans un processus séparé
- `src/tri.js` : la demande de tri, envoyée à Claude Code (`claude -p`, sans aucun outil) ou copiée pour claude.ai avec un compte gratuit
- `src/page.src.html` : toute l'interface et les textes des prompts

## Compiler

Sous Linux (ou WSL) avec `g++-mingw-w64-x86-64-posix`, `cmake`, `ninja`, `glslc`, `libvulkan-dev`.
Les chemins sont écrits pour `/home/claude` : à adapter dans `construire.sh`, `mingw.cmake` et `outils/page.py`.

1. Cloner whisper.cpp v1.9.6 dans `wcpp/`, copier les en-têtes `vulkan`, `vk_video` et `spirv` dans `vkwin/include/`.
2. Configurer avec `mingw.cmake`, `-DGGML_VULKAN=ON -DGGML_OPENMP=OFF -DBUILD_SHARED_LIBS=OFF -DGGML_NATIVE=OFF -DGGML_AVX2=ON -DGGML_FMA=ON -DGGML_F16C=ON` et les options C/C++ `-include compat.h -D_WIN32_WINNT=0x0A00 -Wa,-muse-unaligned-vector-move -fno-ipa-ra`, puis `ninja whisper` dans `b_vk/`.
   `-fno-ipa-ra` est indispensable : sans lui, le moteur plante au premier calcul.
3. `python3 outils/page.py`, puis `./construire.sh`.

## Composants

whisper.cpp et ggml (MIT), modèle Whisper d'OpenAI (MIT), Silero VAD (MIT), cpp-httplib et nlohmann/json (MIT), polices Bricolage Grotesque et Literata (OFL).
