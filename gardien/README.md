# Le gardien du bot de Parlote

Un petit programme pour Cloudflare Workers. Il garde la clé du bot Discord, pour que personne d'autre n'ait à en créer une.

[![Installer sur Cloudflare](https://deploy.workers.cloudflare.com/button)](https://deploy.workers.cloudflare.com/?url=https://github.com/RahWo2/parlote/tree/main/gardien)

## Ce qu'il fait

- Il connecte les gens avec leur compte Discord (seulement leur identifiant et leur nom).
- Quand quelqu'un prend des notes, il fait entrer le bot dans **son** salon vocal, et donne à **son** PC un accès temporaire à ce salon.
- Il affiche le message « J'accepte » et retient les réponses pendant l'appel.

**Aucun son ne passe par lui.** Le PC de la personne se branche directement sur Discord. Le gardien enregistre seulement l'identifiant Discord, le nom et une empreinte de la connexion, effacés après 180 jours sans utilisation ou avec « Se déconnecter ».

## L'installer

1. Clique sur le bouton ci-dessus. Cloudflare demande `DISCORD_CLE` : c'est la clé du bot (site de Discord, **Bot**, **Reset Token**).
2. Ouvre l'adresse du programme, qui finit par `.workers.dev`. Elle affiche la redirection à copier.
3. Sur le site de Discord, dans **OAuth2** : active **Public Client**, ajoute cette redirection, puis enregistre.
4. Mets l'adresse du programme dans `docs/gardien.json`, pour que Parlote le trouve.

L'offre gratuite de Cloudflare suffit pour un petit nombre d'utilisateurs. La liaison avec Discord n'est ouverte que quand quelqu'un prend des notes.
