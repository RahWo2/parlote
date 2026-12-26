# Parlote

**Lancez des idées sur Discord, repars avec un prompt pour Claude Code.**

Parlote est une appli Windows qui écoute tes appels Discord, range les idées par thème et prépare les prompts à coller dans Claude Code.

> **Il faut un abonnement Claude payant** (Pro ou Max, par exemple). C'est lui qui donne accès à Claude Code, qui trie les idées. Le compte Claude gratuit ne suffit pas.

[Voir la page de Parlote](https://rahwo2.github.io/parlote/) ou [télécharger Parlote.exe](https://github.com/RahWo2/parlote/raw/main/telecharger/Parlote.exe) (38 Mo)

![Parlote avec une conversation d'exemple](docs/capture.png)

## Ce que fait l'appli

- Elle écrit ce que vous dites, en français et en anglais, et sépare ta voix de celle de tes amis.
- À la fin de l'appel, Claude range les idées par projet et par thème, et laisse les blagues de côté.
- Tu copies un prompt pour un thème, pour plusieurs, ou pour tout.
- Le mode « Je suis seul » n'écoute que ton micro.
- `Ctrl + Alt + G` signale que la dernière minute est importante, même en plein jeu.

## Installer

1. Télécharge `Parlote.exe` et ouvre-le. Il n'est pas signé : ton navigateur et Windows peuvent t'avertir que le fichier est peu connu.
2. Au premier lancement, l'appli télécharge le modèle vocal Whisper (574 Mo) depuis Hugging Face.
3. Le tri utilise [Claude Code](https://code.claude.com/docs/en/overview) et consomme ton [abonnement Claude payant](https://claude.com/pricing). Si Claude Code manque, Parlote propose de l'installer.

Il faut Windows 10 ou 11 en 64 bits. Une carte graphique récente est conseillée : sans elle, le texte arrive avec du retard.

## Vie privée

- Le son est transcrit sur ton PC et n'est jamais enregistré.
- Le texte de l'appel est envoyé à Claude au moment du tri, avec ton propre compte.
- Les notes sont enregistrées dans `Documents\Parlote`.

**Demande l'accord de tes amis avant d'écouter un appel.** En France, capter les paroles privées de quelqu'un sans son accord est interdit.

## Code

Le code est en C++, avec une interface HTML. Tout est expliqué dans [COMPILER.md](COMPILER.md). Les composants utilisés et leurs licences sont dans [LICENCES-TIERS.md](LICENCES-TIERS.md).

Projet personnel, sans lien avec Discord, Anthropic ou OpenAI.
