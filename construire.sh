#!/bin/bash
set -e; cd /home/claude/src; O=../obj; mkdir -p $O; X=x86_64-w64-mingw32
F="-fno-ipa-ra -Wa,-muse-unaligned-vector-move -std=gnu++20 -O2 -D_WIN32_WINNT=0x0A00 -DWINVER=0x0A00 -DUNICODE -D_UNICODE -DNOMINMAX -DWIN32_LEAN_AND_MEAN -include ../compat.h -I../wcpp/include -I../wcpp/ggml/include -I../wcpp/examples -I../wcpp/examples/server -I../vkwin/include"
for f in moteur audio appli vk_shim; do if [ $f.cpp -nt $O/$f.o ] || [ audio.h -nt $O/$f.o ] || [ robot.h -nt $O/$f.o ] || [ maj.h -nt $O/$f.o ] || [ version.h -nt $O/$f.o ]; then $X-g++-posix $F -c $f.cpp -o $O/$f.o & P="$P $!"; fi; done; for i in $P; do wait $i; done
$X-gcc-posix -c donnees.S -o $O/donnees.o; $X-windres -c 65001 parlote.rc $O/rc.o
B=../b_vk; $X-g++-posix -municode -mwindows -static ${STRIP--s} -o ../Parlote.exe $O/{moteur,audio,appli,vk_shim,donnees,rc}.o $B/src/libwhisper.a $B/ggml/src/ggml.a $B/ggml/src/ggml-vulkan/ggml-vulkan.a $B/ggml/src/ggml-cpu.a $B/ggml/src/ggml-base.a ../bot/target/x86_64-pc-windows-gnu/release/libparlote_bot.a -lole32 -loleaut32 -luuid -lpropsys -lwinhttp -lbcrypt -lws2_32 -lcrypt32 -lshell32 -lshlwapi -ladvapi32 -luser32 -lnormaliz -lksuser -luserenv -lntdll -lsynchronization -lsecur32 -lncrypt
ls -la ../Parlote.exe
