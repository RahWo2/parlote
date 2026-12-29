![Parlote: just talk, it's noted.](docs/guide/banner.png)

# Parlote

**Toss ideas around on Discord, leave with a prompt for Claude Code.**

Parlote is a Windows app that takes notes of your Discord calls, groups the ideas by theme and prepares the prompts to paste into Claude Code. A Discord bot separates each person's voice, so you always know who said what.

**[Download Parlote.exe](https://github.com/RahWo2/parlote/raw/main/telecharger/Parlote.exe)** (53 MB) or [see the Parlote page](https://rahwo2.github.io/parlote/)

![The ideas from a call, grouped by theme, with the prompt on the right](docs/guide/ideas.png)

*The screenshots show an example call, with made-up names.*

## Before you start

| You need | Details |
|---|---|
| A PC | Windows 10 or 11, 64-bit. A recent graphics card is recommended: without one, the text arrives late. |
| Discord | A server with a voice channel. For a private call or a group, see [Without the bot](#without-the-bot). |
| A Claude account | Paid or free, see just below. |

> **With a paid Claude subscription** (Pro or Max, for example), sorting is automatic: it goes through Claude Code, which is for subscribers only.
>
> **With a free Claude account**, sorting takes two copy-pastes with claude.ai, for about one hour of conversation.

Your friends don't have to install anything. Parlote speaks [37 languages](#languages) and understands about 100 when you talk.

## Guide

The short version, with screenshots, is on the website: [English](https://rahwo2.github.io/parlote/guide.html), [Français](https://rahwo2.github.io/parlote/fr/guide.html), [Español](https://rahwo2.github.io/parlote/es/guide.html), [Deutsch](https://rahwo2.github.io/parlote/de/guide.html). Here is the detailed one.

1. [Install Parlote](#1-install-parlote)
2. [Connect the Discord bot](#2-connect-the-discord-bot)
3. [Take notes of a call](#3-take-notes-of-a-call)
4. [Sort the ideas](#4-sort-the-ideas)
5. [Copy the prompts](#5-copy-the-prompts)
6. [Follow your projects](#6-follow-your-projects)

### 1. Install Parlote

1. Download [Parlote.exe](https://github.com/RahWo2/parlote/raw/main/telecharger/Parlote.exe) and put it wherever you like. There is no installer, it's a single file.
2. Open it. The file isn't signed, so your browser or Windows may warn you that it isn't well known. If Windows shows a blue window, click **More info**, then **Run anyway**.
3. Click **Download (574 MB)**. This is Whisper, the model that turns voices into text on your PC. You only download it once.

![On first launch, Parlote offers to download the speech model](docs/guide/first-launch.png)

When it's done, you land on the home screen.

![The Parlote home screen](docs/guide/home.png)

### 2. Connect the Discord bot

You only do this once.

1. Click **Settings**, at the bottom left.
2. Under **My friends' voices**, choose **Discord bot (separates each voice)**. The bot window opens.
3. Click **Sign in with Discord**. Your browser opens and Discord asks for your permission. Parlote only sees your name, never your password or your messages.

<p><img src="docs/guide/bot-sign-in.png" width="520" alt="The bot window, with the Sign in with Discord button"></p>

4. Go back to Parlote: your name appears. Click **Add to a server**, choose the server in your browser, then **Authorize**.

<p><img src="docs/guide/bot-server.png" width="520" alt="The account is connected, the bot can now be added to a server"></p>

To add the bot, you need permission to manage the server. If you don't have it, ask the person who does. It only has to be added once: after that, every member who has Parlote can use it.

### 3. Take notes of a call

1. Join a voice channel on the server.
2. In Parlote, click **Start taking notes**. The bot joins you in the channel.
3. The bot posts a message in the voice channel's text chat. Each friend clicks **I agree** or **Leave me out**.

> **Parlote is taking notes of this call for Hugo.**<br>
> Your voice becomes text on their PC. The audio is never recorded. The text is then sorted by Claude, an AI.<br>
> Only people who click “I agree” are written down. You can change your mind at any time.

Until a friend agrees, their voice isn't written down, and Parlote tells you so. You don't have to click anything yourself. Parlote remembers who agreed for the next calls.

![Parlote shows that Léa and Tom haven't agreed yet](docs/guide/bot-consent.png)

4. Talk normally. The text appears at the end of each sentence, with the name of the person speaking.

![A call in progress, with each person's name next to their sentences](docs/guide/call.png)

5. A good idea in the middle of a game? Press `Ctrl + Alt + G`: Parlote remembers that the last minute is important.
6. When you're done, click **Stop**. The bot leaves the channel.

**On your own?** Click **I'm alone** on the home screen: Parlote only listens to your microphone, without the bot.

### 4. Sort the ideas

#### With a paid Claude subscription

Sorting starts on its own at the end of the call. If Claude Code isn't on your PC, Parlote offers to install it. Once Claude Code is connected to your account, there is nothing left to do.

![Parlote asks whether you have a subscription or a free account](docs/guide/sort-choice.png)

#### With a free Claude account

Choose **Use my free account**, then follow the three steps on screen:

1. Click **Copy and open Claude**. Parlote copies the conversation with the sorting instructions and opens claude.ai.
2. In Claude, press `Ctrl + V`, then send. If the text turns into an attachment, type “Sort this” next to it.
3. When Claude is done, click the copy icon under its answer. Go back to Parlote and click **Paste the answer**.

![The three steps to sort with a free account](docs/guide/sort-free.png)

Count on one hour of conversation at most. This is an estimate: Anthropic doesn't publish a fixed limit for free accounts, and it varies.

You can switch methods at any time in **Settings**, **Sorting the ideas**.

### 5. Copy the prompts

Ideas are grouped by project, then by theme. Click a theme to open it. Jokes are left out, and rejected ideas are set aside.

- **See the passage** shows the moment of the call the idea comes from.
- **Change theme** moves an idea that is in the wrong place.
- **Rename** changes the name of a theme.

The prompt is written on the right:

1. Tick the themes you want, or **Everything**.
2. Choose **One prompt** to put everything together, or **One per theme** to move forward piece by piece. The arrows go from one theme to the next.
3. Click the **Copy** button, then paste the prompt into Claude Code. With a free account, paste it into claude.ai.

<p><img src="docs/guide/prompt.png" width="360" alt="The prompt panel, with one prompt per theme"></p>

### 6. Follow your projects

The menu on the left has two pages: **Projects** and **Conversations**.

**Projects** gathers the ideas from all your calls, project by project, with your progress. Click a project to see its ideas.

![The list of projects, with the progress of each one](docs/guide/projects-list.png)

- **Cross off an idea** once it's built: click the circle on its left. It leaves the prompt. Click again to bring it back. When everything is crossed off, the project moves to **Finished**.
- **Delete an idea** with the cross on its right. For 8 seconds, **Undo** brings it back.
- **Delete a project** or a conversation with **Delete**, in the list or at the top of the page. Parlote asks you to confirm, because this can't be undone. Deleting a project erases its ideas and keeps the text of the conversations. Deleting a conversation erases its text, its notes file and its ideas.
- **Merge two projects** that are the same one under two names: open one, click its name at the top and type the other name.

![A project with two ideas crossed off](docs/guide/projects.png)

## Without the bot

The bot can't enter private calls or groups. For those, keep **Discord only** in **Settings**, **My friends' voices**. Parlote then listens to Discord's sound on your PC: your voice is separate from your friends', but their voices are mixed together under the name “Friends”.

If you use Discord in your browser, choose **All sound on this PC**, and turn off music and videos.

In both cases, it's up to you to ask your friends for their consent. Parlote gives you a ready-made message to send them.

<p><img src="docs/guide/without-bot.png" width="520" alt="The message to send your friends before starting"></p>

## Settings

<p><img src="docs/guide/settings.png" width="400" alt="The settings window"></p>

| Setting | What it's for |
|---|---|
| My microphone | The microphone to listen to, if it isn't the Windows default |
| My friends' voices | Discord bot, Discord only, or all the sound on the PC |
| We speak | The languages of your calls, among about 100. Keep only the ones you speak: Parlote makes fewer mistakes |
| Words to get right | The names of your projects, tools or games, separated by commas |
| Sorting the ideas | Automatic with a subscription, or with a free account |
| Prompt language | Parlote's language, English or French |
| Parlote's language | 37 languages. By default, the language of your PC |
| My name in the notes | What appears next to your sentences |

## Languages

<p><img src="docs/guide/languages.png" width="760" alt="Parlote in Spanish, German, Portuguese, Japanese, Russian and Arabic"></p>

**The app and the bot's messages** follow the language of your PC, and you can change it in the settings: English, Arabic, Bulgarian, Chinese (simplified and traditional), Croatian, Czech, Danish, Dutch, Estonian, Finnish, French, German, Greek, Hebrew, Hindi, Hungarian, Indonesian, Italian, Japanese, Korean, Latvian, Lithuanian, Norwegian, Polish, Portuguese (Brazil), Romanian, Russian, Serbian, Slovak, Slovenian, Spanish, Swedish, Thai, Turkish, Ukrainian and Vietnamese. On a PC in another language, Parlote is usually in English.

**When you talk**, Parlote understands the 100 languages of the Whisper model. It starts with the language of your PC and English. Add or remove languages in the settings. The most widely spoken languages are recognized best.

The translations were made with AI. If a sentence sounds wrong in your language, correct it in [`langues/`](langues) or [open an issue](https://github.com/RahWo2/parlote/issues).

## Updates

<p><img src="docs/guide/update.png" width="212" alt="In the menu, Parlote says that a new version is available, with an Update button"></p>

When a new version is out, Parlote tells you in the menu. Click **Update**: it downloads the new version, restarts and keeps your conversations and settings. It never updates by itself or during a call. [See what's new](CHANGELOG.md).

If your settings don't show a version number, your Parlote is older than 1.1.0 and can't update itself: download it again and replace the file.

## Something isn't working?

The shared bot is brand new. If you run into a problem that isn't listed here, please [open an issue](https://github.com/RahWo2/parlote/issues).

| Problem | Solution |
|---|---|
| The bot doesn't join the channel | Check that it's on this server, and that it's allowed to see the channel and connect to it. Then leave the channel and come back. |
| “The bot is already listening on this server” | The bot can only take notes for one person at a time per server. It will join you when the other person is done. |
| A friend's voice isn't written down | They need to click **I agree** in the voice channel's text chat. |
| The message with the buttons doesn't appear | Allow the bot to write in the channel's text chat. |
| Parlote asks for a bot token | Click **Use the Parlote bot**, at the bottom of the bot window. |
| Your account is no longer connected | Go to **Settings** and sign in with Discord again. |
| The text arrives late | The graphics card is struggling. Parlote catches up at the end of the call. |
| Some words are wrong | Add them to **Words to get right**. |

## Privacy

- The audio is turned into text on the PC of the person taking notes. It is never recorded, and it doesn't go through Parlote's server.
- The text of the call is sent to Claude when it's sorted, with your own account.
- The notes are saved on your PC, in `Documents\Parlote`.
- To make the bot work, a small server keeps your Discord ID and name. They are erased when you click **Sign out**, or otherwise after at least six months without using the bot.
- Parlote asks its website whether a newer version exists, when it opens and then every six hours. Apart from your IP address, this request only contains Parlote's version number.

Everything is explained in the [privacy policy](https://rahwo2.github.io/parlote/privacy.html). The shared bot also has [terms of service](https://rahwo2.github.io/parlote/terms.html).

**Ask your friends for their consent before listening to a call.** Many countries, including France, forbid capturing someone's private words without it.

## Code

The code is in C++ and Rust, with an HTML interface. Everything is explained in [BUILDING.md](BUILDING.md). The bot's small server is in [gardien](gardien).

## Support Parlote

Parlote is free. If it's useful to you, here is how to help:

- Put a star on this page and show Parlote to your friends.
- [Report a problem](https://github.com/RahWo2/parlote/issues), or fix a translation in [`langues/`](langues).

## License

Copyright (C) 2026 RahWo2

Parlote is free software under the [GNU General Public License](LICENSE), version 3 or later. You can use it, study it, change it and share it. If you share a modified version, you must also share its source code under the same license. Parlote comes with no warranty.

The components inside Parlote keep their own licenses, listed in [THIRD-PARTY-LICENSES.md](THIRD-PARTY-LICENSES.md). The modified copy of songbird in `bot/songbird` stays under the ISC license.

Personal project, not affiliated with Discord, Anthropic or OpenAI.
