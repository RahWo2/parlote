# Politique de confidentialité et conditions d'utilisation, dans chaque langue. @@MAIL@@ = l'adresse de contact
P={}; C={}
P['en']='''
<div class="court">
<p><b>In short</b></p>
<ul>
<li>Your voice is turned into text on the PC of the person taking notes. The audio is never recorded, and it never goes through Parlote's server.</li>
<li>With the Discord bot, only people who click “I agree” are written down.</li>
<li>Parlote's server only keeps the Discord ID and display name of the people who sign in.</li>
<li>There are no ads and no tracking, and no data is sold.</li>
</ul>
</div>

<h2>Who this policy covers</h2>
<p>Parlote is a free Windows app with a Discord bot. It takes notes of voice calls, sorts the ideas and prepares prompts for Claude Code. It is made by RahWo2, an individual developer based in France, who is responsible for the data kept on Parlote's server.</p>
<p>In this policy, the <b>note-taker</b> is the person who runs Parlote on their PC. The <b>participants</b> are the other people in the call.</p>
<p>The app also lets people use their own Discord bot instead of the shared one. In that case, Parlote's server isn't used at all.</p>

<h2>What Parlote's server keeps</h2>
<p>The server only exists to run the shared Discord bot.</p>
<div class="tab"><table>
<tr><th>Data</th><th>Why</th><th>How long</th></tr>
<tr><td>The note-taker's Discord ID and display name, the date of last use, and a fingerprint of their sign-in key</td><td>To recognize the note-taker and bring the bot into their own voice channel</td><td>Until they click “Sign out” in Parlote. Otherwise, accounts unused for 180 days are erased the next time someone signs in</td></tr>
<tr><td>Temporary sign-in codes</td><td>To finish signing in with Discord</td><td>They stop working after 10 minutes at most, and are erased the next time someone signs in</td></tr>
<tr><td>The servers and voice channels where the bot is, the people in those voice channels, and who agreed</td><td>To show the “I agree” message and only write down the people who agreed</td><td>In memory only, while the bot is in use</td></tr>
</table></div>
<p>When you sign in, Discord also gives the server a temporary access key. It is used once, to read your ID and name, and isn't kept. Parlote never sees your Discord password, and the bot doesn't read your messages.</p>

<h2>What stays on the note-taker's PC</h2>
<ul>
<li><b>The text of the calls,</b> with the names of the people who agreed, the sorted ideas and the prompts. The note-taker can delete each conversation in the app.</li>
<li><b>The list of people who agreed,</b> with their Discord ID and name. It means they don't have to agree again for every call with the same note-taker. Clicking the refusal button in the bot's message removes you from it.</li>
<li><b>The settings,</b> and the sign-in key, protected by Windows.</li>
</ul>
<p>RahWo2 has no access to any of this. The voice of someone who hasn't agreed is thrown away as it arrives, without being decoded or turned into text.</p>
<p>Parlote can also be used without the bot. It then listens to the sound of Discord on the note-taker's PC, and the note-taker has to ask everyone for their consent.</p>

<h2>Who else receives data</h2>
<ul>
<li><b>Claude, by Anthropic.</b> To sort the ideas, the text of the call, the names, and the names of the note-taker's earlier projects and themes are sent to Claude, with the note-taker's own account. This happens at the end of the call, or when the note-taker asks for it. The bot's message says so before you agree. <a href="https://www.anthropic.com/legal/privacy">Anthropic's privacy policy</a> applies.</li>
<li><b>Discord</b> carries the call and shows the bot's message, which lists the names of the people in the voice channel. When the notes stop, a short sentence replaces this list. <a href="https://discord.com/privacy">Discord's privacy policy</a> applies.</li>
<li><b>Cloudflare</b> hosts Parlote's server. It is asked to keep the data in Western Europe. Like any web host, Cloudflare processes the IP addresses of the people who connect. <a href="https://www.cloudflare.com/privacypolicy/">Cloudflare's privacy policy</a> applies.</li>
<li><b>GitHub</b> hosts this site and the download, and <b>Hugging Face</b> hosts the speech recognition model downloaded on first launch. They see the IP address of the person downloading. When it opens, then every six hours, Parlote also asks this site whether a newer version exists. Apart from the IP address and Parlote's version number, this request says nothing about you.</li>
</ul>
<p>Some of these companies are based in the United States. Parlote doesn't share data with anyone else, doesn't use it for advertising and doesn't use it to train AI models.</p>

<h2>Why this is allowed</h2>
<p>For the note-taker, the data is needed to provide the service they asked for. For participants, taking notes relies on their consent, which they can withdraw at any time. The bot also needs to see who is in the channel to ask for that consent: this relies on a legitimate interest, respecting everyone's choice.</p>

<h2>Your choices and your rights</h2>
<ul>
<li><b>You signed in with Discord:</b> click “Sign out” in Parlote, in the bot settings. Your ID and name are erased from the server right away. If you signed in on several PCs, sign out on each of them.</li>
<li><b>You are in a call:</b> click the refusal button in the bot's message at any time. Your voice stops being written down immediately.</li>
<li><b>Your words are in someone's notes:</b> ask that person to delete them. Parlote's server doesn't have them.</li>
</ul>
<p>You can ask to see, correct or erase the data kept on Parlote's server, or object to its use. Write to @@MAIL@@. If you live in the European Union, you can also complain to your data protection authority. In France, it's the <a href="https://www.cnil.fr/">CNIL</a>.</p>

<h2>Age</h2>
<p>The Discord bot isn't meant for people under 13, or under the minimum age for using Discord in their country.</p>

<h2>Security</h2>
<p>Connections are encrypted. The server only keeps a fingerprint of the sign-in key, never the key itself. If someone gained access to the data without permission, the people concerned and Discord would be told.</p>

<h2>Changes</h2>
<p>If this policy changes, the new version is published here with its date. Earlier versions stay visible in the <a href="https://github.com/RahWo2/parlote/commits/main/docs/privacy.html">history of this page</a>. This text exists in English, French, Spanish and German. If the versions differ, the French one applies.</p>

<h2>Contact</h2>
<p>RahWo2: @@MAIL@@.</p>'''
C['en']='''
<div class="court">
<p><b>In short</b></p>
<ul>
<li>Parlote is free and comes with no guarantee.</li>
<li>Ask everyone for their consent before taking notes of a call.</li>
<li>You are responsible for how you use it and for your notes.</li>
</ul>
</div>

<h2>What these terms cover</h2>
<p>These terms apply to the Parlote Discord bot and to the small server that runs it. They are an agreement between you and RahWo2, the individual developer who makes Parlote. Discord is not part of it and has no responsibility for Parlote.</p>
<p>By using the bot, you accept these terms. If you don't agree, don't use it.</p>
<p>The app itself and its source code are under the <a href="https://github.com/RahWo2/parlote/blob/main/LICENSE">GNU General Public License, version 3 or later</a>. Nothing here limits the rights this license gives you.</p>

<h2>What the bot does</h2>
<p>When you take notes with Parlote, the bot joins your voice channel, asks everyone for their agreement in the channel's chat, and passes the voices of the people who agreed to your PC, where they become text. The <a href="privacy.html">privacy policy</a> explains what happens to the data.</p>

<h2>Consent comes first</h2>
<p>Many countries, including France, forbid capturing someone's private words without their consent. If you take notes of a call:</p>
<ul>
<li>make sure everyone in the call knows about it and agrees;</li>
<li>don't try to get around the bot's agreement message, and don't click for someone else;</li>
<li>if you use Parlote without the bot, ask everyone yourself before you start;</li>
<li>delete someone's words if they ask you to.</li>
</ul>

<h2>Rules of use</h2>
<p>You must follow the law and <a href="https://discord.com/terms">Discord's Terms of Service</a>, including its Community Guidelines. You must not:</p>
<ul>
<li>use Parlote to spy on, harass or harm anyone;</li>
<li>overload the bot or its server, or try to get into it or to use someone else's account;</li>
<li>sell the data obtained through the bot, use it to profile people or use it to train AI models.</li>
</ul>
<p>You must be at least 13, or the minimum age for using Discord in your country.</p>
<p>Only add the bot to a server if you are allowed to. Server managers can remove it at any time.</p>

<h2>Your content and your accounts</h2>
<p>Your notes belong to you and to the people who spoke. They stay on your PC, and you are responsible for keeping, sharing or deleting them.</p>
<p>Ideas are sorted by Claude, with your own account and under Anthropic's terms. Speech recognition and AI make mistakes: check your notes before relying on them.</p>

<h2>Availability</h2>
<p>The shared bot is a free service. It can be slow, limited, changed or stopped at any time. Your access can be cut off if you break these terms. You can stop whenever you want: click “Sign out” in Parlote, and remove the bot from your server.</p>

<h2>No guarantee</h2>
<p>Parlote is provided as is, without any guarantee that it will work without errors or suit your needs. As far as the law allows, RahWo2 isn't responsible for losses caused by using Parlote or by it being unavailable. These terms don't take away any right the law gives you that can't be waived, for example as a consumer.</p>

<h2>Changes and applicable law</h2>
<p>If these terms change, the new version is published here with its date. Earlier versions stay visible in the <a href="https://github.com/RahWo2/parlote/commits/main/docs/terms.html">history of this page</a>. If you keep using the bot after a change, you accept the new version.</p>
<p>French law applies. If you are a consumer, you also keep the protection of the law of the country where you live. This text exists in English, French, Spanish and German. If the versions differ, the French one applies.</p>

<h2>Contact</h2>
<p>RahWo2: @@MAIL@@.</p>'''
P['fr']='''
<div class="court">
<p><b>En bref</b></p>
<ul>
<li>Ta voix devient du texte sur le PC de la personne qui prend les notes. Le son n’est jamais enregistré et ne passe jamais par le serveur de Parlote.</li>
<li>Avec le bot Discord, seuls ceux qui cliquent sur « J’accepte » sont notés.</li>
<li>Le serveur de Parlote garde seulement l’identifiant Discord et le nom affiché des personnes qui se connectent.</li>
<li>Il n’y a ni publicité ni pistage, et aucune donnée n’est vendue.</li>
</ul>
</div>

<h2>Qui est concerné</h2>
<p>Parlote est une appli Windows gratuite avec un bot Discord. Elle prend des notes d’appels vocaux, trie les idées et prépare des prompts pour Claude Code. Elle est faite par RahWo2, un développeur particulier basé en France, responsable des données gardées sur le serveur de Parlote.</p>
<p>Ici, le <b>preneur de notes</b> est la personne qui lance Parlote sur son PC. Les <b>participants</b> sont les autres personnes de l’appel.</p>
<p>L’appli permet aussi d’utiliser son propre bot Discord à la place du bot commun. Dans ce cas, le serveur de Parlote n’est pas du tout utilisé.</p>

<h2>Ce que garde le serveur de Parlote</h2>
<p>Ce serveur sert uniquement à faire marcher le bot commun.</p>
<div class="tab"><table>
<tr><th>Donnée</th><th>Pourquoi</th><th>Combien de temps</th></tr>
<tr><td>L’identifiant Discord et le nom affiché du preneur de notes, la date de dernière utilisation et une empreinte de sa clé de connexion</td><td>Pour le reconnaître et amener le bot dans son propre salon vocal</td><td>Jusqu’à ce qu’il clique sur « Se déconnecter » dans Parlote. Sinon, les comptes inutilisés depuis 180 jours sont effacés à la connexion suivante de n’importe qui</td></tr>
<tr><td>Des codes de connexion temporaires</td><td>Pour terminer la connexion avec Discord</td><td>Ils ne marchent plus après 10 minutes au maximum, et sont effacés à la connexion suivante de n’importe qui</td></tr>
<tr><td>Les serveurs et salons vocaux où se trouve le bot, les personnes présentes dans ces salons et qui a accepté</td><td>Pour afficher le message « J’accepte » et ne noter que les personnes d’accord</td><td>En mémoire seulement, pendant que le bot est utilisé</td></tr>
</table></div>
<p>À la connexion, Discord donne aussi au serveur une clé d’accès temporaire. Elle sert une fois, pour lire ton identifiant et ton nom, et n’est pas gardée. Parlote ne voit jamais ton mot de passe Discord, et le bot ne lit pas tes messages.</p>

<h2>Ce qui reste sur le PC du preneur de notes</h2>
<ul>
<li><b>Le texte des appels,</b> avec le nom des personnes qui ont accepté, les idées triées et les prompts. Le preneur de notes peut supprimer chaque conversation dans l’appli.</li>
<li><b>La liste des personnes qui ont accepté,</b> avec leur identifiant et leur nom Discord. Elle leur évite d’accepter à chaque appel avec le même preneur de notes. Cliquer sur le bouton de refus dans le message du bot te retire de cette liste.</li>
<li><b>Les réglages,</b> et la clé de connexion, protégée par Windows.</li>
</ul>
<p>RahWo2 n’a accès à rien de tout cela. La voix d’une personne qui n’a pas accepté est jetée dès son arrivée, sans être décodée ni transformée en texte.</p>
<p>Parlote peut aussi s’utiliser sans le bot. L’appli écoute alors le son de Discord sur le PC du preneur de notes, qui doit demander l’accord de tout le monde.</p>

<h2>Qui d’autre reçoit des données</h2>
<ul>
<li><b>Claude, d’Anthropic.</b> Pour trier les idées, le texte de l’appel, les noms, et le nom des projets et thèmes déjà notés sont envoyés à Claude, avec le compte du preneur de notes. Cela se fait à la fin de l’appel, ou quand il le demande. Le message du bot le dit avant que tu acceptes. La <a href="https://www.anthropic.com/legal/privacy">politique de confidentialité d’Anthropic</a> s’applique.</li>
<li><b>Discord</b> transporte l’appel et affiche le message du bot, qui liste le nom des personnes présentes dans le salon vocal. Quand la prise de notes s’arrête, une courte phrase remplace cette liste. La <a href="https://discord.com/privacy">politique de confidentialité de Discord</a> s’applique.</li>
<li><b>Cloudflare</b> héberge le serveur de Parlote. Il lui est demandé de garder les données en Europe de l’Ouest. Comme tout hébergeur, Cloudflare traite l’adresse IP des personnes qui se connectent. La <a href="https://www.cloudflare.com/privacypolicy/">politique de confidentialité de Cloudflare</a> s’applique.</li>
<li><b>GitHub</b> héberge ce site et le téléchargement, et <b>Hugging Face</b> héberge le modèle de reconnaissance vocale téléchargé au premier lancement. Ils voient l’adresse IP de la personne qui télécharge. À son ouverture, puis toutes les six heures, Parlote demande aussi à ce site s’il existe une version plus récente. À part l’adresse IP et le numéro de version de Parlote, cette demande ne dit rien sur toi.</li>
</ul>
<p>Certaines de ces entreprises sont aux États-Unis. Parlote ne partage les données avec personne d’autre, ne s’en sert pas pour la publicité et ne s’en sert pas pour entraîner des IA.</p>

<h2>Ce qui autorise tout cela</h2>
<p>Pour le preneur de notes, les données sont nécessaires au service qu’il a demandé. Pour les participants, la prise de notes repose sur leur accord, qu’ils peuvent retirer à tout moment. Le bot a aussi besoin de voir qui est dans le salon pour demander cet accord : cela repose sur un intérêt légitime, respecter le choix de chacun.</p>

<h2>Tes choix et tes droits</h2>
<ul>
<li><b>Tu t’es connecté avec Discord :</b> clique sur « Se déconnecter » dans Parlote, dans les réglages du bot. Ton identifiant et ton nom sont effacés du serveur tout de suite. Si tu t’es connecté sur plusieurs PC, déconnecte-toi sur chacun.</li>
<li><b>Tu es dans un appel :</b> clique à tout moment sur le bouton de refus dans le message du bot. Ta voix n’est plus notée, tout de suite.</li>
<li><b>Tes paroles sont dans les notes de quelqu’un :</b> demande-lui de les supprimer. Le serveur de Parlote ne les a pas.</li>
</ul>
<p>Tu peux demander à voir, corriger ou effacer les données gardées sur le serveur de Parlote, ou t’opposer à leur utilisation. Écris à @@MAIL@@. Si tu vis dans l’Union européenne, tu peux aussi te plaindre à ton autorité de protection des données. En France, c’est la <a href="https://www.cnil.fr/">CNIL</a>.</p>

<h2>Âge</h2>
<p>Le bot Discord n’est pas destiné aux moins de 13 ans, ni aux personnes qui n’ont pas l’âge minimum pour utiliser Discord dans leur pays.</p>

<h2>Sécurité</h2>
<p>Les connexions sont chiffrées. Le serveur garde seulement une empreinte de la clé de connexion, jamais la clé elle-même. Si quelqu’un accédait aux données sans autorisation, les personnes concernées et Discord seraient prévenus.</p>

<h2>Changements</h2>
<p>Si cette politique change, la nouvelle version est publiée ici avec sa date. Les anciennes versions restent visibles dans l’<a href="https://github.com/RahWo2/parlote/commits/main/docs/fr/privacy.html">historique de cette page</a>. Ce texte existe en anglais, français, espagnol et allemand. Si les versions diffèrent, c’est la française qui s’applique.</p>

<h2>Contact</h2>
<p>RahWo2 : @@MAIL@@.</p>'''
C['fr']='''
<div class="court">
<p><b>En bref</b></p>
<ul>
<li>Parlote est gratuit et fourni sans garantie.</li>
<li>Demande l’accord de tout le monde avant de prendre des notes d’un appel.</li>
<li>Tu es responsable de l’usage que tu en fais et de tes notes.</li>
</ul>
</div>

<h2>Ce que couvrent ces conditions</h2>
<p>Ces conditions concernent le bot Discord de Parlote et le petit serveur qui le fait marcher. C’est un accord entre toi et RahWo2, le développeur particulier qui fait Parlote. Discord n’en fait pas partie et n’est pas responsable de Parlote.</p>
<p>En utilisant le bot, tu acceptes ces conditions. Si tu n’es pas d’accord, ne l’utilise pas.</p>
<p>L’appli elle-même et son code source sont sous la <a href="https://github.com/RahWo2/parlote/blob/main/LICENSE">licence publique générale GNU, version 3 ou ultérieure</a>. Rien ici ne limite les droits que cette licence te donne.</p>

<h2>Ce que fait le bot</h2>
<p>Quand tu prends des notes avec Parlote, le bot rejoint ton salon vocal, demande l’accord de chacun dans la discussion du salon et transmet la voix des personnes d’accord à ton PC, où elle devient du texte. La <a href="privacy.html">politique de confidentialité</a> explique ce que deviennent les données.</p>

<h2>L’accord d’abord</h2>
<p>Beaucoup de pays, dont la France, interdisent de capter les paroles privées de quelqu’un sans son accord. Si tu prends des notes d’un appel :</p>
<ul>
<li>assure-toi que tout le monde est au courant et d’accord ;</li>
<li>n’essaie pas de contourner le message d’accord du bot, et ne clique pas à la place de quelqu’un ;</li>
<li>si tu utilises Parlote sans le bot, demande toi-même l’accord de tout le monde avant de commencer ;</li>
<li>supprime les paroles de quelqu’un s’il te le demande.</li>
</ul>

<h2>Règles d’utilisation</h2>
<p>Tu dois respecter la loi et les <a href="https://discord.com/terms">conditions d’utilisation de Discord</a>, y compris sa charte d’utilisation de la communauté. Il est interdit :</p>
<ul>
<li>d’utiliser Parlote pour espionner, harceler ou nuire à quelqu’un ;</li>
<li>de surcharger le bot ou son serveur, d’essayer d’y entrer ou d’utiliser le compte de quelqu’un d’autre ;</li>
<li>de vendre les données obtenues avec le bot, de s’en servir pour établir le profil de personnes ou pour entraîner des IA.</li>
</ul>
<p>Tu dois avoir au moins 13 ans, ou l’âge minimum pour utiliser Discord dans ton pays.</p>
<p>N’ajoute le bot à un serveur que si tu en as le droit. Les personnes qui gèrent un serveur peuvent le retirer à tout moment.</p>

<h2>Ton contenu et tes comptes</h2>
<p>Tes notes appartiennent à toi et aux personnes qui ont parlé. Elles restent sur ton PC, et c’est à toi de les garder, de les partager ou de les supprimer.</p>
<p>Les idées sont triées par Claude, avec ton propre compte et selon les conditions d’Anthropic. La reconnaissance vocale et l’IA font des erreurs : vérifie tes notes avant de t’y fier.</p>

<h2>Disponibilité</h2>
<p>Le bot commun est un service gratuit. Il peut être lent, limité, modifié ou arrêté à tout moment. Ton accès peut être coupé si tu ne respectes pas ces conditions. Tu peux arrêter quand tu veux : clique sur « Se déconnecter » dans Parlote et retire le bot de ton serveur.</p>

<h2>Aucune garantie</h2>
<p>Parlote est fourni tel quel, sans garantie qu’il marche sans erreur ni qu’il réponde à tes besoins. Dans les limites de la loi, RahWo2 n’est pas responsable des pertes causées par l’utilisation de Parlote ou par son indisponibilité. Ces conditions n’enlèvent aucun droit auquel la loi ne permet pas de renoncer, par exemple en tant que consommateur.</p>

<h2>Changements et droit applicable</h2>
<p>Si ces conditions changent, la nouvelle version est publiée ici avec sa date. Les anciennes versions restent visibles dans l’<a href="https://github.com/RahWo2/parlote/commits/main/docs/fr/terms.html">historique de cette page</a>. Si tu continues à utiliser le bot après un changement, tu acceptes la nouvelle version.</p>
<p>Le droit français s’applique. Si tu es consommateur, tu gardes aussi la protection de la loi du pays où tu vis. Ce texte existe en anglais, français, espagnol et allemand. Si les versions diffèrent, c’est la française qui s’applique.</p>

<h2>Contact</h2>
<p>RahWo2 : @@MAIL@@.</p>'''
P['es']='''
<div class="court">
<p><b>En resumen</b></p>
<ul>
<li>Tu voz se convierte en texto en el PC de la persona que toma las notas. El sonido nunca se graba y nunca pasa por el servidor de Parlote.</li>
<li>Con el bot de Discord, solo se anota a quienes hacen clic en «Acepto».</li>
<li>El servidor de Parlote solo guarda el ID de Discord y el nombre visible de las personas que inician sesión.</li>
<li>No hay publicidad ni seguimiento, y no se vende ningún dato.</li>
</ul>
</div>

<h2>A quién se aplica</h2>
<p>Parlote es una aplicación gratuita para Windows con un bot de Discord. Toma notas de llamadas de voz, ordena las ideas y prepara prompts para Claude Code. La hace RahWo2, un desarrollador particular que vive en Francia y es responsable de los datos guardados en el servidor de Parlote.</p>
<p>En esta política, <b>quien toma las notas</b> es la persona que usa Parlote en su PC. Los <b>participantes</b> son las demás personas de la llamada.</p>
<p>La aplicación también permite usar un bot de Discord propio en lugar del compartido. En ese caso, el servidor de Parlote no se usa en absoluto.</p>

<h2>Qué guarda el servidor de Parlote</h2>
<p>Este servidor solo existe para que funcione el bot compartido.</p>
<div class="tab"><table>
<tr><th>Dato</th><th>Para qué</th><th>Cuánto tiempo</th></tr>
<tr><td>El ID de Discord y el nombre visible de quien toma las notas, la fecha del último uso y una huella de su clave de inicio de sesión</td><td>Para reconocer a esa persona y llevar el bot a su propio canal de voz</td><td>Hasta que haga clic en «@@SORTIR@@» en Parlote. Si no, las cuentas sin usar durante 180 días se borran la próxima vez que alguien inicia sesión</td></tr>
<tr><td>Códigos temporales de inicio de sesión</td><td>Para terminar de iniciar sesión con Discord</td><td>Dejan de funcionar como máximo a los 10 minutos y se borran la próxima vez que alguien inicia sesión</td></tr>
<tr><td>Los servidores y canales de voz donde está el bot, las personas que hay en esos canales y quién ha aceptado</td><td>Para mostrar el mensaje «Acepto» y anotar solo a quienes están de acuerdo</td><td>Solo en memoria, mientras se usa el bot</td></tr>
</table></div>
<p>Al iniciar sesión, Discord también da al servidor una clave de acceso temporal. Se usa una vez, para leer tu ID y tu nombre, y no se guarda. Parlote nunca ve tu contraseña de Discord, y el bot no lee tus mensajes.</p>

<h2>Qué se queda en el PC de quien toma las notas</h2>
<ul>
<li><b>El texto de las llamadas,</b> con los nombres de quienes han aceptado, las ideas ordenadas y los prompts. Quien toma las notas puede eliminar cada conversación en la aplicación.</li>
<li><b>La lista de personas que han aceptado,</b> con su ID y su nombre de Discord. Así no tienen que aceptar en cada llamada con la misma persona. Si haces clic en el botón de rechazo del mensaje del bot, sales de esa lista.</li>
<li><b>Los ajustes,</b> y la clave de inicio de sesión, protegida por Windows.</li>
</ul>
<p>RahWo2 no tiene acceso a nada de esto. La voz de alguien que no ha aceptado se descarta en cuanto llega, sin descodificarla ni convertirla en texto.</p>
<p>Parlote también se puede usar sin el bot. Entonces escucha el sonido de Discord en el PC de quien toma las notas, que debe pedir el consentimiento de todos.</p>

<h2>Quién más recibe datos</h2>
<ul>
<li><b>Claude, de Anthropic.</b> Para ordenar las ideas, el texto de la llamada, los nombres y los nombres de los proyectos y temas ya anotados se envían a Claude con la cuenta de quien toma las notas. Ocurre al final de la llamada o cuando esa persona lo pide. El mensaje del bot lo dice antes de que aceptes. Se aplica la <a href="https://www.anthropic.com/legal/privacy">política de privacidad de Anthropic</a>.</li>
<li><b>Discord</b> transmite la llamada y muestra el mensaje del bot, con los nombres de las personas que hay en el canal de voz. Cuando terminan las notas, una frase corta sustituye esa lista. Se aplica la <a href="https://discord.com/privacy">política de privacidad de Discord</a>.</li>
<li><b>Cloudflare</b> aloja el servidor de Parlote. Se le pide que guarde los datos en Europa Occidental. Como cualquier proveedor de alojamiento, trata la dirección IP de quienes se conectan. Se aplica la <a href="https://www.cloudflare.com/privacypolicy/">política de privacidad de Cloudflare</a>.</li>
<li><b>GitHub</b> aloja este sitio y la descarga, y <b>Hugging Face</b> aloja el modelo de reconocimiento de voz que se descarga la primera vez. Ven la dirección IP de quien descarga. Al abrirse, y luego cada seis horas, Parlote también pregunta a este sitio si hay una versión más reciente. Aparte de la dirección IP y del número de versión de Parlote, esta consulta no dice nada sobre ti.</li>
</ul>
<p>Algunas de estas empresas están en Estados Unidos. Parlote no comparte datos con nadie más, no los usa para publicidad y no los usa para entrenar modelos de IA.</p>

<h2>Por qué está permitido</h2>
<p>Para quien toma las notas, los datos son necesarios para prestar el servicio que ha pedido. Para los participantes, tomar notas se basa en su consentimiento, que pueden retirar en cualquier momento. El bot también necesita ver quién está en el canal para pedir ese consentimiento: esto se basa en un interés legítimo, respetar la decisión de cada uno.</p>

<h2>Tus opciones y tus derechos</h2>
<ul>
<li><b>Has iniciado sesión con Discord:</b> haz clic en «@@SORTIR@@» en Parlote, en los ajustes del bot. Tu ID y tu nombre se borran del servidor al momento. Si has iniciado sesión en varios PC, ciérrala en cada uno.</li>
<li><b>Estás en una llamada:</b> haz clic cuando quieras en el botón de rechazo del mensaje del bot. Tu voz deja de anotarse al momento.</li>
<li><b>Tus palabras están en las notas de alguien:</b> pide a esa persona que las elimine. El servidor de Parlote no las tiene.</li>
</ul>
<p>Puedes pedir ver, corregir o borrar los datos guardados en el servidor de Parlote, u oponerte a su uso. Escribe a @@MAIL@@. Si vives en la Unión Europea, también puedes reclamar ante tu autoridad de protección de datos. En España es la <a href="https://www.aepd.es/">AEPD</a>, y en Francia, la <a href="https://www.cnil.fr/">CNIL</a>.</p>

<h2>Edad</h2>
<p>El bot de Discord no está destinado a menores de 13 años ni a quienes no tengan la edad mínima para usar Discord en su país.</p>

<h2>Seguridad</h2>
<p>Las conexiones están cifradas. El servidor solo guarda una huella de la clave de inicio de sesión, nunca la clave. Si alguien accediera a los datos sin permiso, se avisaría a las personas afectadas y a Discord.</p>

<h2>Cambios</h2>
<p>Si esta política cambia, la nueva versión se publica aquí con su fecha. Las versiones anteriores siguen visibles en el <a href="https://github.com/RahWo2/parlote/commits/main/docs/es/privacy.html">historial de esta página</a>. Este texto existe en inglés, francés, español y alemán. Si las versiones difieren, se aplica la francesa.</p>

<h2>Contacto</h2>
<p>RahWo2: @@MAIL@@.</p>'''
C['es']='''
<div class="court">
<p><b>En resumen</b></p>
<ul>
<li>Parlote es gratuito y se ofrece sin garantía.</li>
<li>Pide el consentimiento de todos antes de tomar notas de una llamada.</li>
<li>Eres responsable del uso que haces de él y de tus notas.</li>
</ul>
</div>

<h2>Qué cubren estas condiciones</h2>
<p>Estas condiciones se aplican al bot de Discord de Parlote y al pequeño servidor que lo hace funcionar. Son un acuerdo entre tú y RahWo2, el desarrollador particular que hace Parlote. Discord no forma parte de él y no es responsable de Parlote.</p>
<p>Al usar el bot, aceptas estas condiciones. Si no estás de acuerdo, no lo uses.</p>
<p>La aplicación y su código fuente están bajo la <a href="https://github.com/RahWo2/parlote/blob/main/LICENSE">Licencia Pública General de GNU, versión 3 o posterior</a>. Nada de lo que hay aquí limita los derechos que te da esa licencia.</p>

<h2>Qué hace el bot</h2>
<p>Cuando tomas notas con Parlote, el bot entra en tu canal de voz, pide el consentimiento de cada uno en el chat del canal y transmite las voces de quienes aceptan a tu PC, donde se convierten en texto. La <a href="privacy.html">política de privacidad</a> explica qué pasa con los datos.</p>

<h2>Primero, el consentimiento</h2>
<p>Muchos países, como Francia, prohíben captar las palabras privadas de alguien sin su consentimiento. Si tomas notas de una llamada:</p>
<ul>
<li>asegúrate de que todos lo saben y están de acuerdo;</li>
<li>no intentes saltarte el mensaje de consentimiento del bot ni hagas clic por otra persona;</li>
<li>si usas Parlote sin el bot, pide tú mismo el consentimiento de todos antes de empezar;</li>
<li>elimina las palabras de alguien si te lo pide.</li>
</ul>

<h2>Normas de uso</h2>
<p>Debes respetar la ley y las <a href="https://discord.com/terms">condiciones del servicio de Discord</a>, incluidas sus directivas de la comunidad. Está prohibido:</p>
<ul>
<li>usar Parlote para espiar, acosar o perjudicar a alguien;</li>
<li>sobrecargar el bot o su servidor, intentar entrar en él o usar la cuenta de otra persona;</li>
<li>vender los datos obtenidos con el bot, usarlos para elaborar perfiles de personas o para entrenar modelos de IA.</li>
</ul>
<p>Debes tener al menos 13 años, o la edad mínima para usar Discord en tu país.</p>
<p>Añade el bot a un servidor solo si tienes permiso. Quienes gestionan un servidor pueden quitarlo en cualquier momento.</p>

<h2>Tu contenido y tus cuentas</h2>
<p>Tus notas os pertenecen a ti y a las personas que han hablado. Se quedan en tu PC, y eres responsable de guardarlas, compartirlas o eliminarlas.</p>
<p>Claude ordena las ideas con tu propia cuenta y según las condiciones de Anthropic. El reconocimiento de voz y la IA se equivocan: revisa tus notas antes de fiarte de ellas.</p>

<h2>Disponibilidad</h2>
<p>El bot compartido es un servicio gratuito. Puede ir lento, tener límites, cambiar o cerrarse en cualquier momento. Tu acceso puede cortarse si no respetas estas condiciones. Puedes dejarlo cuando quieras: haz clic en «@@SORTIR@@» en Parlote y quita el bot de tu servidor.</p>

<h2>Sin garantía</h2>
<p>Parlote se ofrece tal cual, sin garantía de que funcione sin errores ni de que se adapte a tus necesidades. En la medida en que la ley lo permite, RahWo2 no es responsable de las pérdidas causadas por usar Parlote o por que no esté disponible. Estas condiciones no te quitan ningún derecho al que la ley no permite renunciar, por ejemplo como consumidor.</p>

<h2>Cambios y ley aplicable</h2>
<p>Si estas condiciones cambian, la nueva versión se publica aquí con su fecha. Las versiones anteriores siguen visibles en el <a href="https://github.com/RahWo2/parlote/commits/main/docs/es/terms.html">historial de esta página</a>. Si sigues usando el bot después de un cambio, aceptas la nueva versión.</p>
<p>Se aplica la ley francesa. Si eres consumidor, conservas también la protección de la ley del país donde vives. Este texto existe en inglés, francés, español y alemán. Si las versiones difieren, se aplica la francesa.</p>

<h2>Contacto</h2>
<p>RahWo2: @@MAIL@@.</p>'''
P['de']='''
<div class="court">
<p><b>Kurz gesagt</b></p>
<ul>
<li>Deine Stimme wird auf dem PC der Person zu Text, die die Notizen macht. Der Ton wird nie aufgezeichnet und läuft nie über den Server von Parlote.</li>
<li>Mit dem Discord-Bot werden nur Personen notiert, die auf „Ich stimme zu“ klicken.</li>
<li>Der Server von Parlote speichert nur die Discord-ID und den Anzeigenamen der Personen, die sich anmelden.</li>
<li>Es gibt keine Werbung und kein Tracking, und es werden keine Daten verkauft.</li>
</ul>
</div>

<h2>Für wen das gilt</h2>
<p>Parlote ist eine kostenlose Windows-App mit einem Discord-Bot. Sie macht Notizen zu Sprachanrufen, sortiert die Ideen und bereitet Prompts für Claude Code vor. Gemacht wird sie von RahWo2, einem privaten Entwickler aus Frankreich, der für die Daten auf dem Server von Parlote verantwortlich ist.</p>
<p>Die <b>notierende Person</b> ist hier die Person, die Parlote auf ihrem PC startet. Die <b>Teilnehmer</b> sind die anderen im Anruf.</p>
<p>Man kann in der App auch einen eigenen Discord-Bot statt des gemeinsamen verwenden. Dann wird der Server von Parlote gar nicht benutzt.</p>

<h2>Was der Server von Parlote speichert</h2>
<p>Dieser Server ist nur dafür da, dass der gemeinsame Bot funktioniert.</p>
<div class="tab"><table>
<tr><th>Daten</th><th>Wozu</th><th>Wie lange</th></tr>
<tr><td>Discord-ID und Anzeigename der notierenden Person, das Datum der letzten Nutzung und ein Fingerabdruck ihres Anmeldeschlüssels</td><td>Um sie zu erkennen und den Bot in ihren eigenen Sprachkanal zu bringen</td><td>Bis sie in Parlote auf „@@SORTIR@@“ klickt. Sonst werden Konten, die 180 Tage nicht benutzt wurden, gelöscht, sobald sich das nächste Mal jemand anmeldet</td></tr>
<tr><td>Vorübergehende Anmeldecodes</td><td>Um die Anmeldung mit Discord abzuschließen</td><td>Sie gelten höchstens 10 Minuten und werden gelöscht, sobald sich das nächste Mal jemand anmeldet</td></tr>
<tr><td>Die Server und Sprachkanäle, in denen der Bot ist, die Personen in diesen Kanälen und wer zugestimmt hat</td><td>Um die Nachricht „Ich stimme zu“ zu zeigen und nur Personen zu notieren, die einverstanden sind</td><td>Nur im Arbeitsspeicher, solange der Bot benutzt wird</td></tr>
</table></div>
<p>Bei der Anmeldung gibt Discord dem Server auch einen vorübergehenden Zugriffsschlüssel. Er wird einmal benutzt, um deine ID und deinen Namen zu lesen, und nicht gespeichert. Parlote sieht nie dein Discord-Passwort, und der Bot liest deine Nachrichten nicht.</p>

<h2>Was auf dem PC der notierenden Person bleibt</h2>
<ul>
<li><b>Der Text der Anrufe,</b> mit den Namen der Personen, die zugestimmt haben, den sortierten Ideen und den Prompts. Die notierende Person kann jedes Gespräch in der App löschen.</li>
<li><b>Die Liste der Personen, die zugestimmt haben,</b> mit Discord-ID und Name. So müssen sie bei derselben notierenden Person nicht bei jedem Anruf neu zustimmen. Ein Klick auf den Ablehnen-Knopf in der Nachricht des Bots entfernt dich aus der Liste.</li>
<li><b>Die Einstellungen</b> und der Anmeldeschlüssel, geschützt durch Windows.</li>
</ul>
<p>RahWo2 hat auf nichts davon Zugriff. Die Stimme einer Person, die nicht zugestimmt hat, wird beim Eintreffen verworfen, ohne entschlüsselt oder in Text umgewandelt zu werden.</p>
<p>Man kann Parlote auch ohne den Bot benutzen. Dann hört die App den Ton von Discord auf dem PC der notierenden Person, und diese muss alle um ihre Einwilligung bitten.</p>

<h2>Wer sonst noch Daten erhält</h2>
<ul>
<li><b>Claude von Anthropic.</b> Zum Sortieren der Ideen werden der Text des Anrufs, die Namen und die Namen früherer Projekte und Themen an Claude geschickt, mit dem Konto der notierenden Person. Das passiert am Ende des Anrufs oder wenn sie es verlangt. Die Nachricht des Bots sagt das, bevor du zustimmst. Es gilt die <a href="https://www.anthropic.com/legal/privacy">Datenschutzerklärung von Anthropic</a>.</li>
<li><b>Discord</b> überträgt den Anruf und zeigt die Nachricht des Bots mit den Namen der Personen im Sprachkanal. Wenn die Notizen enden, ersetzt ein kurzer Satz diese Liste. Es gilt die <a href="https://discord.com/privacy">Datenschutzerklärung von Discord</a>.</li>
<li><b>Cloudflare</b> hostet den Server von Parlote. Cloudflare wird gebeten, die Daten in Westeuropa zu speichern. Wie jeder Hoster verarbeitet Cloudflare die IP-Adressen der Personen, die sich verbinden. Es gilt die <a href="https://www.cloudflare.com/privacypolicy/">Datenschutzerklärung von Cloudflare</a>.</li>
<li><b>GitHub</b> hostet diese Website und den Download, und <b>Hugging Face</b> hostet das Modell für die Spracherkennung, das beim ersten Start geladen wird. Sie sehen die IP-Adresse der Person, die etwas herunterlädt. Beim Öffnen und danach alle sechs Stunden fragt Parlote außerdem diese Website, ob es eine neuere Version gibt. Außer der IP-Adresse und der Versionsnummer von Parlote verrät diese Anfrage nichts über dich.</li>
</ul>
<p>Einige dieser Unternehmen sitzen in den USA. Parlote gibt Daten an niemand anderen weiter, nutzt sie nicht für Werbung und trainiert damit keine KI-Modelle.</p>

<h2>Warum das erlaubt ist</h2>
<p>Bei der notierenden Person sind die Daten nötig, um den gewünschten Dienst zu erbringen. Bei den Teilnehmern beruhen die Notizen auf ihrer Einwilligung, die sie jederzeit widerrufen können. Der Bot muss außerdem sehen, wer im Kanal ist, um nach dieser Einwilligung zu fragen: Das beruht auf einem berechtigten Interesse, nämlich die Entscheidung jeder Person zu achten.</p>

<h2>Deine Möglichkeiten und Rechte</h2>
<ul>
<li><b>Du hast dich mit Discord angemeldet:</b> Klick in Parlote in den Einstellungen des Bots auf „@@SORTIR@@“. Deine ID und dein Name werden sofort vom Server gelöscht. Wenn du dich auf mehreren PCs angemeldet hast, melde dich auf jedem ab.</li>
<li><b>Du bist in einem Anruf:</b> Klick jederzeit auf den Ablehnen-Knopf in der Nachricht des Bots. Deine Stimme wird sofort nicht mehr notiert.</li>
<li><b>Deine Worte stehen in den Notizen von jemandem:</b> Bitte diese Person, sie zu löschen. Der Server von Parlote hat sie nicht.</li>
</ul>
<p>Du kannst verlangen, die Daten auf dem Server von Parlote zu sehen, zu berichtigen oder zu löschen, oder ihrer Nutzung widersprechen. Schreib an @@MAIL@@. Wenn du in der Europäischen Union lebst, kannst du dich auch bei deiner Datenschutzbehörde beschweren. In Frankreich ist das die <a href="https://www.cnil.fr/">CNIL</a>.</p>

<h2>Alter</h2>
<p>Der Discord-Bot ist nicht für Personen unter 13 Jahren gedacht, und auch nicht für Personen, die das Mindestalter für Discord in ihrem Land noch nicht erreicht haben.</p>

<h2>Sicherheit</h2>
<p>Die Verbindungen sind verschlüsselt. Der Server speichert nur einen Fingerabdruck des Anmeldeschlüssels, nie den Schlüssel selbst. Sollte jemand unbefugt auf die Daten zugreifen, würden die Betroffenen und Discord informiert.</p>

<h2>Änderungen</h2>
<p>Wenn sich diese Erklärung ändert, wird die neue Fassung hier mit ihrem Datum veröffentlicht. Frühere Fassungen bleiben im <a href="https://github.com/RahWo2/parlote/commits/main/docs/de/privacy.html">Verlauf dieser Seite</a> sichtbar. Diesen Text gibt es auf Englisch, Französisch, Spanisch und Deutsch. Wenn sich die Fassungen unterscheiden, gilt die französische.</p>

<h2>Kontakt</h2>
<p>RahWo2: @@MAIL@@.</p>'''
C['de']='''
<div class="court">
<p><b>Kurz gesagt</b></p>
<ul>
<li>Parlote ist kostenlos und kommt ohne Garantie.</li>
<li>Hol dir die Einwilligung aller, bevor du Notizen zu einem Anruf machst.</li>
<li>Du bist dafür verantwortlich, wie du Parlote nutzt, und für deine Notizen.</li>
</ul>
</div>

<h2>Wofür diese Bedingungen gelten</h2>
<p>Diese Bedingungen gelten für den Discord-Bot von Parlote und den kleinen Server, der ihn betreibt. Sie sind eine Vereinbarung zwischen dir und RahWo2, dem privaten Entwickler von Parlote. Discord ist nicht daran beteiligt und nicht für Parlote verantwortlich.</p>
<p>Wenn du den Bot benutzt, akzeptierst du diese Bedingungen. Wenn du nicht einverstanden bist, benutze ihn nicht.</p>
<p>Die App selbst und ihr Quellcode stehen unter der <a href="https://github.com/RahWo2/parlote/blob/main/LICENSE">GNU General Public License, Version 3 oder neuer</a>. Nichts hier schränkt die Rechte ein, die dir diese Lizenz gibt.</p>

<h2>Was der Bot macht</h2>
<p>Wenn du mit Parlote Notizen machst, kommt der Bot in deinen Sprachkanal, bittet alle im Chat des Kanals um ihre Zustimmung und gibt die Stimmen der Personen, die zugestimmt haben, an deinen PC weiter, wo sie zu Text werden. Die <a href="privacy.html">Datenschutzerklärung</a> erklärt, was mit den Daten passiert.</p>

<h2>Zuerst die Einwilligung</h2>
<p>Viele Länder, darunter Frankreich, verbieten es, private Worte ohne Einwilligung festzuhalten. Wenn du Notizen zu einem Anruf machst:</p>
<ul>
<li>sorg dafür, dass alle im Anruf Bescheid wissen und einverstanden sind;</li>
<li>versuch nicht, die Zustimmungsnachricht des Bots zu umgehen, und klick nicht für jemand anderen;</li>
<li>wenn du Parlote ohne den Bot benutzt, frag alle selbst, bevor du anfängst;</li>
<li>lösch die Worte einer Person, wenn sie dich darum bittet.</li>
</ul>

<h2>Regeln</h2>
<p>Du musst das Gesetz und die <a href="https://discord.com/terms">Nutzungsbedingungen von Discord</a> einhalten, einschließlich der Community-Richtlinien. Verboten ist:</p>
<ul>
<li>Parlote zu benutzen, um jemanden auszuspionieren, zu belästigen oder ihm zu schaden;</li>
<li>den Bot oder seinen Server zu überlasten, dort einzudringen oder das Konto einer anderen Person zu benutzen;</li>
<li>die über den Bot erhaltenen Daten zu verkaufen, damit Profile von Personen zu erstellen oder KI-Modelle zu trainieren.</li>
</ul>
<p>Du musst mindestens 13 Jahre alt sein oder das Mindestalter für Discord in deinem Land erreicht haben.</p>
<p>Füg den Bot nur zu einem Server hinzu, wenn du das darfst. Wer den Server verwaltet, kann ihn jederzeit entfernen.</p>

<h2>Deine Inhalte und deine Konten</h2>
<p>Deine Notizen gehören dir und den Personen, die gesprochen haben. Sie bleiben auf deinem PC, und du bist dafür verantwortlich, sie aufzubewahren, zu teilen oder zu löschen.</p>
<p>Claude sortiert die Ideen mit deinem eigenen Konto und nach den Bedingungen von Anthropic. Spracherkennung und KI machen Fehler: Prüf deine Notizen, bevor du dich darauf verlässt.</p>

<h2>Verfügbarkeit</h2>
<p>Der gemeinsame Bot ist ein kostenloser Dienst. Er kann jederzeit langsam sein, eingeschränkt, geändert oder eingestellt werden. Dein Zugang kann gesperrt werden, wenn du gegen diese Bedingungen verstößt. Du kannst jederzeit aufhören: Klick in Parlote auf „@@SORTIR@@“ und entferne den Bot von deinem Server.</p>

<h2>Keine Garantie</h2>
<p>Parlote wird so bereitgestellt, wie es ist, ohne Garantie, dass es fehlerfrei läuft oder zu deinen Bedürfnissen passt. Soweit das Gesetz es erlaubt, haftet RahWo2 nicht für Verluste, die durch die Nutzung von Parlote oder durch einen Ausfall entstehen. Diese Bedingungen nehmen dir kein Recht, auf das du laut Gesetz nicht verzichten kannst, zum Beispiel als Verbraucher.</p>

<h2>Änderungen und geltendes Recht</h2>
<p>Wenn sich diese Bedingungen ändern, wird die neue Fassung hier mit ihrem Datum veröffentlicht. Frühere Fassungen bleiben im <a href="https://github.com/RahWo2/parlote/commits/main/docs/de/terms.html">Verlauf dieser Seite</a> sichtbar. Wenn du den Bot nach einer Änderung weiter benutzt, akzeptierst du die neue Fassung.</p>
<p>Es gilt französisches Recht. Als Verbraucher behältst du außerdem den Schutz durch das Recht des Landes, in dem du lebst. Diesen Text gibt es auf Englisch, Französisch, Spanisch und Deutsch. Wenn sich die Fassungen unterscheiden, gilt die französische.</p>

<h2>Kontakt</h2>
<p>RahWo2: @@MAIL@@.</p>'''
