# esp32-led-web

Contrôle d'une LED depuis un iPhone via une page web servie par un ESP32.

La page (HTML, CSS, JS) est stockée dans la mémoire flash de l'ESP32 avec **LittleFS**. Les boutons envoient des requêtes **AJAX** (`fetch`) : la LED s'allume ou s'éteint sans recharger la page.

## Matériel

- Carte uPesy ESP32 Wroom DevKit
- Une LED + une résistance (220 Ω environ) sur la **GPIO 23**

## Logiciel

- VS Code + PlatformIO
- Framework Arduino
- Bibliothèques intégrées : `WiFi`, `ESPmDNS`, `WebServer`, `LittleFS`

## Structure

```
data/
  index.html     page web
  style.css      mise en page (thème sombre)
  script.js      requêtes AJAX et mise à jour de l'affichage
include/
  secrets.h      identifiants Wi-Fi (non versionné)
src/
  main.cpp       connexion Wi-Fi, mDNS, serveur web
platformio.ini
```

## Routes du serveur

| Route     | Méthode | Rôle                                  |
|-----------|---------|---------------------------------------|
| `/`       | GET     | Sert `index.html` (et le CSS, le JS)  |
| `/ledon`  | POST    | Allume la LED                         |
| `/ledoff` | POST    | Éteint la LED                         |
| `/state`  | GET     | Renvoie l'état de la LED : `ON`/`OFF` |

## Installation

1. Créer `include/secrets.h` :

   ```cpp
   #pragma once
   const char* wifi_ssid = "NomDuReseau";
   const char* wifi_password = "MotDePasse";
   ```

2. Vérifier `platformio.ini` :

   ```ini
   monitor_speed = 115200
   board_build.filesystem = littlefs
   ```

3. Dans PlatformIO :
   - **Upload Filesystem Image** pour envoyer le dossier `data/`
   - **Upload** pour téléverser le programme

4. Ouvrir **http://esp32.local** depuis un appareil connecté au même réseau.

## Sécurité

`include/secrets.h` est listé dans `.gitignore` : le mot de passe Wi-Fi n'est jamais publié. La page n'a pas d'authentification : à utiliser uniquement sur un réseau local.


