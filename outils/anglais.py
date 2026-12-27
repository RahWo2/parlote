# Version anglaise de l'interface : chaque texte de page.src.html, remplacé au moment de la construction.
# Une ligne « français ⇒ anglais » par texte. J : dans le script, entre guillemets. H : dans la page.
import re
J=r'''
Aujourd’hui ⇒ Today
Hier ⇒ Yesterday
 à  ⇒  at 
Idées ⇒ Ideas
Ami ⇒ Friend
 (ami) ⇒  (friend)
\nTri précédent, à compléter. Garde les mêmes thèmes, et les mêmes titres pour les idées qui n'ont pas changé. Ajoute les nouvelles idées dans ces thèmes quand elles y ont leur place, et crée un thème seulement pour un sujet nouveau :\n ⇒ \nPrevious sorting, to complete. Keep the same themes, and the same titles for ideas that have not changed. Add new ideas to these themes when they belong there, and create a theme only for a new subject:\n
« Amis » regroupe toutes les autres personnes ; ⇒ \"Friends\" stands for everyone else;
anglais ⇒ English
français ⇒ French
aucun ⇒ none
Claude a répondu dans un format inattendu. ⇒ Claude answered in an unexpected format.
Parlote n’a pas pu parler à Claude Code. ⇒ Parlote couldn’t reach Claude Code.
Réponds uniquement avec ce JSON, sans rien autour : ⇒ Answer only with this JSON, with nothing around it:
Réponds uniquement avec ce JSON, directement dans ta réponse, dans un seul bloc de code. N’écris rien d’autre et ne crée ni fichier ni artéfact : ⇒ Answer only with this JSON, directly in your reply, in a single code block. Don’t write anything else, and don’t create a file or an artifact:
Le texte copié est encore celui de Parlote. Copie la réponse de Claude, avec l’icône de copie sous son message. ⇒ The copied text is still the one from Parlote. Copy Claude’s answer with the copy icon under its message.
Il manque la fin de la réponse. Attends que Claude ait fini d’écrire, puis copie-la en entier. ⇒ The end of the answer is missing. Wait until Claude has finished writing, then copy all of it.
Le texte copié n’est pas la réponse de Claude. Copie-la avec l’icône de copie sous son message, puis réessaie. ⇒ The copied text isn’t Claude’s answer. Copy it with the copy icon under its message, then try again.
Copie la conversation ⇒ Copy the conversation
Parlote la copie avec les consignes de tri, puis ouvre claude.ai dans ton navigateur. ⇒ Parlote copies it with the sorting instructions, then opens claude.ai in your browser.
Copier à nouveau ⇒ Copy again
Copier et ouvrir Claude ⇒ Copy and open Claude
Colle-la dans Claude ⇒ Paste it into Claude
Fais Ctrl + V dans la case de message, puis envoie. Si le texte se range en pièce jointe, écris « Fais le tri » à côté. ⇒ Press Ctrl + V in the message box, then send. If the text turns into an attachment, type “Sort this” next to it.
Rapporte la réponse ⇒ Bring back the answer
Quand Claude a fini, clique sur l’icône de copie sous sa réponse. Reviens ici et colle-la. ⇒ When Claude is done, click the copy icon under its answer. Come back here and paste it.
Coller la réponse ⇒ Paste the answer
Claude trie vos idées ⇒ Claude is sorting your ideas
Il range vos idées par thème et laisse les blagues de côté. Ça prend en général moins d’une minute. ⇒ It groups your ideas by theme and leaves the jokes out. This usually takes less than a minute.
Comment veux-tu trier les idées ? ⇒ How do you want to sort the ideas?
Avec un abonnement Claude ⇒ With a Claude subscription
Le tri se fait tout seul, sans rien copier. Il faut installer Claude Code : une fenêtre noire s’ouvre, et quand elle a fini, reviens ici. ⇒ Sorting is automatic, nothing to copy. You need to install Claude Code: a black window opens, and when it’s done, come back here.
Installer Claude Code ⇒ Install Claude Code
Réessayer ⇒ Try again
Avec un compte Claude gratuit ⇒ With a free Claude account
Tu copies la conversation dans claude.ai, puis tu rapportes la réponse dans Parlote. Compte une heure de conversation au maximum. ⇒ You copy the conversation into claude.ai, then bring the answer back to Parlote. Count on one hour of conversation at most.
Utiliser mon compte gratuit ⇒ Use my free account
Connecte Claude Code à ton compte ⇒ Connect Claude Code to your account
Il faut un abonnement Claude. Une fenêtre noire va s’ouvrir et te guider jusqu’à la page de connexion. Une fois connecté, ferme-la et reviens ici. ⇒ You need a Claude subscription. A black window will open and guide you to the sign-in page. Once you’re signed in, close it and come back here.
Me connecter ⇒ Sign in
Réessayer le tri ⇒ Try sorting again
J’ai un compte gratuit ⇒ I have a free account
Le tri n’a pas abouti ⇒ The sorting didn’t work
Un autre tri est déjà en cours. Attends qu’il se termine. ⇒ Another sorting is already running. Wait for it to finish.
Claude Code a répondu : ⇒ Claude Code answered:
Passer par claude.ai ⇒ Use claude.ai instead
Rien du tout. ⇒ Nothing at all.
Trie avec ton compte Claude ⇒ Sort with your Claude account
Un compte gratuit suffit. Parlote range ensuite les idées par thème. ⇒ A free account is enough. Parlote then groups the ideas by theme.
Cette conversation dépasse une heure de paroles. Avec un compte gratuit, Claude peut la refuser ou s’arrêter avant la fin. ⇒ This conversation has more than an hour of speech. With a free account, Claude may refuse it or stop before the end.
J’ai un abonnement ⇒ I have a subscription
Annuler ⇒ Cancel
Les idées se trieront à la fin ⇒ Ideas will be sorted at the end
Parle normalement ⇒ Just talk
Parlez normalement ⇒ Just talk
. Vous pouvez sauter d’un sujet à l’autre : à la fin, Claude range chaque idée dans son thème. Tu peux aussi trier maintenant ce qui a déjà été dit. ⇒ . Jump from one subject to another as you like: at the end, Claude puts each idea in its theme. You can also sort what has been said so far.
Trier maintenant ⇒ Sort now
Les idées ne sont pas encore triées ⇒ The ideas aren’t sorted yet
Trier les idées ⇒ Sort the ideas
Aucune idée à construire dans cet appel ⇒ No idea to build in this call
Tout le texte est dans l’onglet Conversation. Surligne une phrase pour dire à Claude qu’elle compte, puis relance le tri. ⇒ All the text is in the Conversation tab. Highlight a sentence to tell Claude it matters, then sort again.
Retrier ⇒ Sort again
Nouvelle fonction ⇒ New feature
Autre ⇒ Other
Mettre dans le prompt, ou l’enlever ⇒ Add to the prompt, or remove
À décider :  ⇒ To decide: 
Pas encore tranché ⇒ Not settled yet
Relire le passage ⇒ See the passage
Changer de thème ⇒ Change theme
Nouveau thème… ⇒ New theme…
 idées ⇒  ideas
 idée ⇒  idea
idées écartées ⇒ rejected ideas
Renommer ⇒ Rename
Nom du thème ⇒ Theme name
Copier ce thème ⇒ Copy this theme
Copié ⇒ Copied
Copie un prompt avec ce thème seulement ⇒ Copies a prompt with this theme only
1 idée écartée ⇒ 1 rejected idea
 idées écartées ⇒  rejected ideas
Projet à préciser ⇒ Unnamed project
Nom du projet ⇒ Project name
Retrier avec la suite ⇒ Sort again with the rest
Ranger par thème ⇒ Group by theme
Sans nom ⇒ Unnamed
Tout ⇒ Everything
copié ⇒ copied
 sur  ⇒  of 
Coche un thème ou clique une idée pour la mettre dans le prompt. ⇒ Tick a theme or click an idea to add it to the prompt.
Le prompt s’écrit ici une fois les idées triées. ⇒ The prompt appears here once the ideas are sorted.
Repartir des idées ⇒ Start over from the ideas
Modifié à la main ⇒ Edited by hand
1 idée surlignée ⇒ 1 highlighted idea
 idées surlignées ⇒  highlighted ideas
Copier «  ⇒ Copy “
 » ⇒ ”
Copier le prompt ⇒ Copy the prompt
Prompt copié, colle-le dans Claude Code ⇒ Prompt copied, paste it into Claude Code
Copié, c’était le dernier ⇒ Copied, that was the last one
Copié. Ensuite :  ⇒ Copied. Next: 
Corriger ⇒ Edit
Effacer ⇒ Delete
Amis ⇒ Friends
Je termine d’écrire ⇒ Finishing up
En cours ⇒ In progress
 phrase ⇒  sentence
 phrases ⇒  sentences
● Parlote écoute ⇒ ● Parlote is listening
Je termine d’écrire… ⇒ Finishing up…
Commencer à noter ⇒ Start taking notes
Lancez des idées, repars avec un prompt. ⇒ Toss ideas around, leave with a prompt.
Parlote écoute votre appel Discord, range les idées par thème et en fait des prompts pour Claude Code. En plein jeu,  ⇒ Parlote listens to your Discord call, groups the ideas by theme and turns them into prompts for Claude Code. In the middle of a game, 
 signale que la dernière minute est importante. ⇒  marks the last minute as important.
Revenir à la conversation en cours ⇒ Back to the current conversation
Je suis seul ⇒ I’m alone
Une dernière chose à installer ⇒ One last thing to install
Pour écrire vos paroles sans envoyer le son sur Internet, Parlote a besoin d’un modèle de reconnaissance vocale : Whisper, d’OpenAI, téléchargé une seule fois depuis Hugging Face. ⇒ To write down what you say without sending the audio over the Internet, Parlote needs a speech recognition model: Whisper, by OpenAI, downloaded once from Hugging Face.
Mettre en pause ⇒ Pause
Relancer le téléchargement ⇒ Restart the download
 et  ⇒  and 
Discord n’est pas ouvert. Lance-le, Parlote le trouvera tout seul. ⇒ Discord isn’t open. Start it, and Parlote will find it on its own.
Windows ne permet pas d’isoler Discord : Parlote écoute tout le son du PC. Coupe la musique et les vidéos. ⇒ Windows can’t isolate Discord: Parlote is listening to all the sound on this PC. Turn off music and videos.
Impossible d’écouter le son du PC. Vérifie qu’un casque ou des haut-parleurs sont branchés. ⇒ Can’t listen to this PC’s sound. Check that a headset or speakers are plugged in.
Ton micro ne répond pas. Vérifie-le dans les réglages, ou autorise-le dans Windows : Confidentialité, puis Microphone. ⇒ Your microphone isn’t responding. Check it in the settings, or allow it in Windows: Privacy, then Microphone.
La reconnaissance vocale n’a pas démarré. Arrête, puis recommence. Si ça continue, redémarre Parlote. ⇒ Speech recognition didn’t start. Stop, then start again. If it keeps happening, restart Parlote.
La carte graphique ne répond pas : le texte arrivera avec du retard. ⇒ The graphics card isn’t responding: the text will arrive late.
Le bot rejoint le salon «\u00a0 ⇒ The bot is joining the “
\u00a0»… ⇒ ” channel…
Le bot se connecte à Discord… ⇒ The bot is connecting to Discord…
Le bot n’a pas pu entrer dans le salon. Donne-lui le droit de s’y connecter, puis sors du salon et reviens. ⇒ The bot couldn’t enter the channel. Give it permission to connect, then leave the channel and come back.
Entre dans un salon vocal de ton serveur : le bot t’y rejoindra tout seul. ⇒ Join a voice channel on your server: the bot will join you on its own.
Entre dans un salon vocal : le bot t’y rejoindra tout seul. S’il ne vient pas, il n’est pas encore sur ce serveur.  ⇒ Join a voice channel: the bot will join you on its own. If it doesn’t come, it isn’t on that server yet. 
Ajouter le bot ⇒ Add the bot
Le bot écoute déjà sur ce serveur, pour  ⇒ The bot is already listening on this server, for 
. Il te rejoindra quand  ⇒ . It will join you when 
 aura fini. ⇒  is done.
Le bot n’est sur aucun serveur. Ajoute-le depuis Réglages, « Mon bot ». ⇒ The bot isn’t on any server. Add it from Settings, “My bot”.
Quelqu’un a sorti le bot du salon. Pour qu’il revienne, sors du salon et reviens. ⇒ Someone removed the bot from the channel. To bring it back, leave the channel and come back.
La liaison avec Discord est coupée. Le bot réessaie tout seul. ⇒ The connection to Discord dropped. The bot is trying again on its own.
Discord refuse la clé du bot. Remets-la depuis Réglages, « Mon bot ». ⇒ Discord rejects the bot token. Enter it again from Settings, “My bot”.
Ton compte Discord n’est plus connecté à Parlote. Arrête, puis reconnecte-le depuis Réglages, « Installer le bot ». ⇒ Your Discord account is no longer connected to Parlote. Stop, then reconnect it from Settings, “Set up the bot”.
Parlote prend déjà des notes sur un autre PC avec ton compte Discord. ⇒ Parlote is already taking notes on another PC with your Discord account.
Trop de personnes utilisent le bot en ce moment. Réessaie un peu plus tard. ⇒ Too many people are using the bot right now. Try again a bit later.
Le bot de Parlote est en panne. Préviens son propriétaire, ou choisis « Discord seulement » dans les réglages. ⇒ The Parlote bot is out of order. Tell its owner, or choose “Discord only” in the settings.
Le bot de Parlote est injoignable. Réessaie plus tard, ou choisis « Discord seulement » dans les réglages. ⇒ The Parlote bot can’t be reached. Try again later, or choose “Discord only” in the settings.
Le bot s’est arrêté. Arrête, puis recommence à noter. ⇒ The bot has stopped. Stop, then start taking notes again.
Le bot n’a pas le droit d’écrire dans la discussion du salon : tes amis ne peuvent pas donner leur accord. Donne-lui ce droit dans Discord. ⇒ The bot isn’t allowed to write in the channel’s text chat, so your friends can’t give their consent. Give it that permission in Discord.
 n’ont pas encore cliqué ⇒  haven’t clicked
 n’a pas encore cliqué ⇒  hasn’t clicked
 sur « J’accepte » dans la discussion du salon «\u00a0 ⇒  “I agree” yet in the text chat of the “
\u00a0».  ⇒ ” channel. 
Leurs voix ne sont pas notées. ⇒ Their voices aren’t written down.
Sa voix n’est pas notée. ⇒ Their voice isn’t written down.
Je termine d’écrire les dernières phrases… ⇒ Writing down the last sentences…
La reconnaissance se prépare, vous pouvez déjà parler. ⇒ Speech recognition is getting ready, you can already talk.
 parlent… ⇒  are talking…
Vous parlez en même temps… ⇒ You’re talking at the same time…
 : je t’écoute… ⇒ : I’m listening…
 parle… ⇒  is talking…
Un ami parle… ⇒ A friend is talking…
Parle, le texte arrive à la fin de chaque phrase. ⇒ Talk, the text appears at the end of each sentence.
Arrêter ⇒ Stop
En anglais ⇒ In English
En français ⇒ In French
Copier le message ⇒ Copy the message
Message copié ⇒ Message copied
Celui de Windows par défaut ⇒ Windows default
Installer le bot ⇒ Set up the bot
Mon bot :  ⇒ My bot: 
Compte Discord :  ⇒ Discord account: 
Ce n’est pas une clé de bot. Copie celle qui apparaît après « Reset Token ». ⇒ That isn’t a bot token. Copy the one shown after “Reset Token”.
Discord refuse cette clé. Refais « Reset Token », puis copie la nouvelle. ⇒ Discord rejects this token. Do “Reset Token” again, then copy the new one.
Pas de réponse. Vérifie ta connexion Internet, puis réessaie. ⇒ No answer. Check your Internet connection, then try again.
Windows n’a pas pu protéger la clé. Redémarre le PC, puis réessaie. ⇒ Windows couldn’t protect the token. Restart the PC, then try again.
Le bot n’a pas pu démarrer. Ton antivirus l’a peut-être bloqué. ⇒ The bot couldn’t start. Your antivirus may have blocked it.
Le bot de Parlote n’est pas encore ouvert à tous. En attendant, tu peux utiliser ton propre bot. ⇒ The Parlote bot isn’t open to everyone yet. In the meantime, you can use your own bot.
J’ouvre Discord… ⇒ Opening Discord…
Recommencer ⇒ Start over
Se connecter avec Discord ⇒ Sign in with Discord
Connecte ton compte Discord ⇒ Connect your Discord account
Connecté :  ⇒ Connected: 
Termine dans ton navigateur, puis reviens ici. ⇒ Finish in your browser, then come back here.
Ton navigateur s’ouvre et Discord te demande ton accord. Parlote voit seulement ton nom, jamais ton mot de passe ni tes messages. ⇒ Your browser opens and Discord asks for your permission. Parlote only sees your name, never your password or your messages.
Ajoute le bot à ton serveur ⇒ Add the bot to your server
À faire une fois par serveur, par quelqu’un qui le gère. Choisis le serveur, puis clique sur « Autoriser ». ⇒ To do once per server, by someone who manages it. Choose the server, then click “Authorize”.
Ajouter à un serveur ⇒ Add to a server
Terminer ⇒ Done
Fermer ⇒ Close
Se déconnecter ⇒ Sign out
Utiliser mon propre bot ⇒ Use my own bot
Clé du bot ⇒ Bot token
Je vérifie… ⇒ Checking…
Vérifier la clé ⇒ Check the token
Crée le bot ⇒ Create the bot
Il s’appelle «  ⇒ Its name is “
 ». ⇒ ”.
Discord s’ouvre dans ton navigateur. Donne un nom au bot, puis clique sur « Create ». ⇒ Discord opens in your browser. Give the bot a name, then click “Create”.
Ouvrir le site de Discord ⇒ Open the Discord site
Colle sa clé ⇒ Paste its token
Elle est enregistrée sur ce PC, protégée par Windows. ⇒ It’s saved on this PC, protected by Windows.
À gauche, clique sur « Bot », puis sur « Reset Token », et copie la clé. Ne la donne à personne : elle permet de contrôler le bot. ⇒ On the left, click “Bot”, then “Reset Token”, and copy the token. Don’t give it to anyone: it controls the bot.
Ajoute-le à ton serveur ⇒ Add it to your server
Il est sur :  ⇒ It’s on: 
Choisis le serveur où vous parlez, puis clique sur « Autoriser ». ⇒ Choose the server where you talk, then click “Authorize”.
Ajouter à un autre serveur ⇒ Add to another server
Ajouter à mon serveur ⇒ Add to my server
C’est fait ⇒ Done
Oublier ce bot ⇒ Forget this bot
Utiliser le bot de Parlote ⇒ Use the Parlote bot
'''
H=r'''
Revenir à l’accueil ⇒ Back to the home screen
Tes conversations s’ajouteront ici. ⇒ Your conversations will appear here.
Réglages ⇒ Settings
Titre de la conversation ⇒ Conversation title
Supprimer ⇒ Delete
Commencer à noter ⇒ Start taking notes
Moi ⇒ Me
Amis ⇒ Friends
Idées ⇒ Ideas
Trier les idées ⇒ Sort the ideas
Prompt pour Claude Code ⇒ Prompt for Claude Code
Thèmes à mettre dans le prompt ⇒ Themes to put in the prompt
Nombre de prompts ⇒ Number of prompts
Un seul prompt ⇒ One prompt
Un par thème ⇒ One per theme
Thème précédent ⇒ Previous theme
Thème suivant ⇒ Next theme
Texte du prompt ⇒ Prompt text
Copier le prompt ⇒ Copy the prompt
Tes amis sont au courant ? ⇒ Do your friends know?
En France, capter les paroles privées de quelqu’un sans son accord est interdit. Demande-leur avant, avec ce message par exemple : ⇒ Many countries, including France, forbid capturing someone’s private words without their consent. Ask them first, with this message for example:
Copier le message ⇒ Copy the message
En anglais ⇒ In French
Séparer chaque voix avec un bot ⇒ Separate each voice with a bot
Ils sont d’accord, commencer ⇒ They agree, start
Je suis seul ⇒ I’m alone
Annuler ⇒ Cancel
Mon micro ⇒ My microphone
Voix de mes amis ⇒ My friends’ voices
Discord seulement ⇒ Discord only
Tout le son du PC (Discord dans le navigateur) ⇒ All sound on this PC (Discord in the browser)
Bot Discord (sépare chaque voix) ⇒ Discord bot (separates each voice)
On parle ⇒ We speak
Français et anglais ⇒ French and English
Anglais ⇒ English
Français ⇒ French
Mots à bien reconnaître ⇒ Words to get right
Noms de projets, d’outils, de jeux, séparés par des virgules. ⇒ Names of projects, tools or games, separated by commas.
Tri des idées ⇒ Sorting the ideas
Automatique, avec un abonnement Claude ⇒ Automatic, with a Claude subscription
Avec un compte Claude gratuit ⇒ With a free Claude account
Langue du prompt ⇒ Prompt language
Langue de Parlote ⇒ Parlote’s language
Mon nom dans les notes ⇒ My name in the notes
Fermer ⇒ Close
Ouvrir le dossier des notes ⇒ Open the notes folder
Le bot Discord ⇒ The Discord bot
Il rejoint ton salon vocal et reçoit la voix de chacun séparément. Il ne peut pas entrer dans les appels privés. ⇒ It joins your voice channel and receives each person’s voice separately. It can’t enter private calls.
Terminer ⇒ Done
Supprimer cette conversation ? ⇒ Delete this conversation?
Le texte et le fichier de notes seront effacés pour de bon. ⇒ The text and the notes file will be erased for good.
'''
G=[('const LOC="fr-FR", MOI="Moi", UI="fr";','const LOC="en-US", MOI="Me", UI="en";'),
('<html lang="fr">','<html lang="en">'),
('`« ${pseudo(n)} »`','`"${pseudo(n)}"`'),
("`Les autres personnes sont ${g.join(\", \")} : sers-toi des noms pour savoir qui propose une idée, qui l'accepte et qui s'y oppose.`",'`The other people are ${g.join(", ")}: use the names to know who suggests an idea, who accepts it and who objects.`'),
('"Amis"} : ${x.texte','"Friends"}: ${x.texte'),
('`${mo(m.recu)} Mo sur ${mo(m.total)}`','`${mo(m.recu)} MB of ${mo(m.total)}`'),('`Télécharger (${mo(m.total)} Mo)`','`Download (${mo(m.total)} MB)`'),
('<option value="fr">Français</option><option value="en">English</option>','<option value="fr">Fran\u200bçais</option><option value="en">English</option>')]
def paires(t): return [tuple(l.split(' ⇒ ',1)) if ' ⇒ ' in l else (_ for _ in ()).throw(ValueError(l)) for l in t.strip('\n').split('\n')]
def anglais(s):
    i=s.index('<script>'); h,j=s[:i],s[i:]
    for a,b in G: assert a in h or a in j,a; h=h.replace(a,b); j=j.replace(a,b)
    for a,b in paires(J): assert f'"{a}"' in j,a; j=j.replace(f'"{a}"',f'"{b}"')
    for a,b in paires(H):
        n=0
        for u,v in ((f'>{a}<',f'>{b}<'),(f'"{a}"',f'"{b}"')): n+=h.count(u); h=h.replace(u,v)
        assert n,a
    return (h+j).replace('\u200b','')
def reste(s): # ce qui ressemble encore à du français
    j=re.sub(r'/\*.*?\*/|(?<=[ ;])// .*','',s[s.index('<script>'):]); h=re.sub(r'<style>.*?</style>','',s[:s.index('<script>')],flags=re.S)
    m=re.findall(r'"((?:[^"\\\n]|\\.)*)"|`([^`]*)`',j)+[(x,'') for x in re.findall(r'>([^<>]+)<|(?:title|aria-label|placeholder)="([^"]+)"',h) for x in x]
    return [x for a,b in m for x in (a or b,) if re.search(r'[éèàêçùîôœ’«»]| (le|la|les|un|une|du|des|de|et|est|ton|pas|sur) ',x) and not re.search(r"’(s|t|re|m|ll|ve)\b",x)]
