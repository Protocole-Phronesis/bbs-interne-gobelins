===============================================================================
                        GOBELINS BBS v0.3 - README
===============================================================================

PROTOCOLE PHRONESIS - LES GOBELINS 1987
Contact: p@hronesis.com
Date: 18 octobre 1987

NOUVEAUTES v0.0.2 - VERSION RESEAU:
*** CONNEXION DISTANTE IMPLEMENTEE ***

- Acces reseau TCP/IP sur port 1337
- Serveur central pour toute l'ecole
- Connexions multiples simultanees (max 3)
- Logs de connexions pour surveillance
- Securite renforcee avec validation des entrees

DESCRIPTION:
Systeme de BBS (Bulletin Board System) permettant l'acces
depuis n'importe quel poste connecte au reseau. Le serveur central
stocke tous les messages de facon persistante.

ARCHITECTURE:
- Serveur: Tourne sur machine dediee (port 1337)
- Client: Se connecte au serveur via TCP/IP
- Protocol: Commandes texte (LIST, POST, COUNT, QUIT)

UTILISATION CLIENT:
Windows: bbs_client.exe [adresse_serveur]
Unix:    ./bbs_client [adresse_serveur]

COMMANDES RESEAU:
LIST  - Afficher tous les messages du serveur
POST  - Poster un nouveau message
COUNT - Obtenir le nombre de messages stockes
QUIT  - Fermer la connexion

SECURITE:
- Connexions limitees par IP
- Validation stricte des entrees
- Logs de toutes les activites
- Timeout automatique des sessions

SERVEUR (USAGE INTERNE):
Le serveur doit tourner en permanence sur une machine dedicacee.
Stockage: bbs_server_data.txt
Logs:     bbs_connections.log

NOTES IMPORTANTES:
*** UTILISATION STRICTEMENT LIMITEE AUX ETUDIANTS AUTORISES ***
*** TOUTE ACTIVITE EST ENREGISTREE ET SURVEILLEE ***

La nature distribuee de cette version permet une communication
plus efficace mais augmente aussi les risques de detection.

Soyez extremement prudents dans vos communications.

Contact d'urgence: Salle 107, toquez.

===============================================================================
PROTOCOLE PHRONESIS
===============================================================================
