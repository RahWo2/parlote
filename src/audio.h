// Parlote, Copyright (C) 2026 RahWo2. SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include <functional>
#include <string>
#include <vector>
#include <atomic>
#include <thread>
#include <mutex>
struct Micro { std::string id, nom; };
std::vector<Micro> lister_micros();
unsigned long trouver_discord();   // pid racine de Discord, 0 si absent
// Une source audio. Livre du 16 kHz mono par `sortie`, dans son propre fil.
struct Capture {
  enum Genre { MICRO, DISCORD, TOUT };
  std::function<void(const int16_t*,size_t)> sortie;
  std::function<void(const std::string&)> etat; // "ok","attente_discord","repli","erreur"
  void lancer(Genre g,const std::string& micro);
  void arreter();
  ~Capture(){ arreter(); }
private:
  void boucle(Genre g,std::string micro);
  std::thread fil; std::atomic<bool> stop{false};
};
