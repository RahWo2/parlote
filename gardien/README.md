# The guardian of the Parlote bot

A small program for Cloudflare Workers. It keeps the Discord bot token, so that nobody else has to create one.

[![Deploy to Cloudflare](https://deploy.workers.cloudflare.com/button)](https://deploy.workers.cloudflare.com/?url=https://github.com/RahWo2/parlote/tree/main/gardien)

## What it does

- It signs people in with their Discord account (only their ID and name).
- When someone takes notes, it brings the bot into **their** voice channel and gives **their** PC temporary access to that channel.
- It posts the “I agree” message and keeps the answers during the call.

**No audio goes through it.** The person's PC connects directly to Discord. The guardian only stores the Discord ID, the name and a fingerprint of the sign-in, erased with “Sign out”, or after at least 180 days without use.

## Installing your own

1. Click the button above. Cloudflare asks for `DISCORD_CLE`: this is the bot token (on the Discord site, **Bot**, **Reset Token**).
2. Open the program's address, which ends in `.workers.dev`. It shows the redirect to copy.
3. On the Discord site, in **OAuth2**: turn on **Public Client**, add this redirect, then save.
4. Put the program's address in `docs/gardien.json`, so that Parlote can find it.

Cloudflare's free plan is enough for a small number of users. The connection to Discord is only open while someone is taking notes.
