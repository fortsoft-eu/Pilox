# Pilox

[Čeština](README.cs-CZ.md) · [English (US)](../README.md) · [English (UK)](README.en-GB.md) · [English
(Australia)](README.en-AU.md) · [Deutsch](README.de-DE.md) · **Français** · [Español](README.es-ES.md) ·
[Italiano](README.it-IT.md) · [Português](README.pt-PT.md) · [Polski](README.pl-PL.md) ·
[Slovenčina](README.sk-SK.md) · [Dansk](README.da-DK.md) · [Suomi](README.fi-FI.md) ·
[Íslenska](README.is-IS.md) · [Norsk (bokmål)](README.nb-NO.md) · [Svenska](README.sv-SE.md) ·
[Türkçe](README.tr-TR.md) · [Eesti](README.et-EE.md) · [Gaeilge](README.ga-IE.md) ·
[Lietuvių](README.lt-LT.md) · [Latviešu](README.lv-LV.md) · [Magyar](README.hu-HU.md) ·
[Malti](README.mt-MT.md) · [Nederlands](README.nl-NL.md) · [Română](README.ro-RO.md) ·
[Ελληνικά](README.el-GR.md) · [Bosanski](README.bs-Latn-BA.md) · [Hrvatski](README.hr-HR.md) ·
[Slovenščina](README.sl-SI.md) · [Crnogorski](README.cnr-Latn-ME.md) · [Беларуская](README.be-BY.md) ·
[Български](README.bg-BG.md) · [Македонски](README.mk-MK.md) · [Српски](README.sr-Cyrl-RS.md) ·
[Українська](README.uk-UA.md) · [Русский](README.ru-RU.md)

Personnalisation native de Windows.

## Utilisation

Lancez Pilox.exe. Pilox s’exécute dans la zone de notification. Un clic droit sur son icône ouvre le menu.

Paramètres · Aide · À propos · Quitter

Options activées par défaut sous Windows 11: Alt+Tab dans le style de Windows 10; Coins de fenêtre carrés;
Barre des tâches compacte; Menu Démarrer compact; Menus contextuels immersifs de Windows 10; Masquer les
fichiers et dossiers commençant par un point. Apparence des fenêtres: Système.

## Paramètres

- **Fenêtres:** Alt+Tab dans le style de Windows 10; Coins de fenêtre carrés; Apparence des fenêtres.
- **Barre des tâches:** Barre des tâches compacte; Utiliser le réglage de volume rétro; Animer la flèche des
  icônes masquées.
- **Menu Démarrer:** Menu Démarrer compact; Désactiver le défilement fluide; Toujours afficher les barres de
  défilement; Toujours proposer l’ouverture de l’emplacement du fichier; Icône Paramètres.
- **Explorateur:** Menus contextuels immersifs de Windows 10; Masquer les fichiers et dossiers commençant par
  un point; Masquer le titre et l’icône de l’Explorateur.
- **Général:** Langue de l’application; Enregistrer les paramètres au format XML; Démarrer avec Windows;
  Avertir en cas de modifications non enregistrées; Importer XML…; Exporter XML…

**Enregistrer :** » enregistre les choix et ferme la fenêtre avant leur activation.

**Annuler :** Abandonne les modifications qui n’ont pas encore été appliquées.

**Appliquer :** » enregistre les choix sans fermer la fenêtre.

Un échec d’activation n’efface pas les choix enregistrés.

L’onglet sélectionné et l’état des fenêtres sont enregistrés dans le stockage choisi. La molette sur les
en-têtes d’onglets qui débordent les fait défiler sans changer l’onglet sélectionné.

## Fenêtres

### Alt+Tab dans le style de Windows 10

Sélecteur Alt+Tab indépendant avec aperçus des fenêtres. La première activation importe les réglages du
sélecteur ExplorerPatcher. La désactivation rétablit le sélecteur précédent.

### Coins de fenêtre carrés

Pilox utilise l’API publique DWM et un hook d’événements de fenêtre. Une préférence réinitialisée par une
application est corrigée lors du prochain contrôle, effectué chaque seconde. Les changements restent en
mémoire ; aucun fichier Windows n’est modifié. La désactivation rétablit les préférences précédentes. Après un
arrêt forcé, rouvrez les applications concernées.

### Apparence des fenêtres

1. Système
2. Barres de titre sans thème
3. Barres de titre Windows Basic
4. Barres de titre Windows Standard
5. Barres de titre Windows Classic

« Système » rétablit le cadre du système. « Barres de titre Windows Basic », « Barres de titre Windows
Standard » et « Barres de titre Windows Classic » modifient uniquement les barres de titre et les cadres, sans
modifier les contrôles internes.

### Barres de titre Windows Basic

Windows Basic exclut les consoles (PowerShell et Invite de commandes), Windows Terminal, les fenêtres
UWP/WinUI et celles sans barre de titre standard. Les fenêtres de dossiers de l’Explorateur restent exclues.
Les coins carrés continuent de s’appliquer à ces fenêtres.

Cette option désactive le rendu des cadres par DWM et impose le cadre de base du système. Le style des
contrôles et le contenu dessiné par les applications restent inchangés. Désactiver cette option ou quitter
Pilox rétablit le rendu précédent.

### Barres de titre sans thème

Modifie uniquement les barres de titre et les cadres des fenêtres. Les contrôles internes restent inchangés.

## Barre des tâches

Barre des tâches Windows 11 avec boutons de 30 DIP et icônes de 16 DIP. La première activation télécharge
les symboles correspondants depuis Microsoft. La désactivation ou la fermeture rétablit la disposition
initiale. Nécessite Windows 11 x64.

**Utiliser le réglage de volume rétro** (Barre des tâches compacte): `[x] Windows 7`; `[ ] Windows 10`.

Une fenêtre de progression apparaît uniquement lors du téléchargement des fichiers nécessaires après un
lancement manuel. Elle reste masquée lorsque le Planificateur de tâches lance Pilox avec /startup ou -startup.
La réutilisation des fichiers enregistrés ne l’affiche pas.

La fenêtre affiche la progression globale du téléchargement et une estimation du temps restant. La barre
pleine reste brièvement affichée une fois la préparation terminée.

### Animer la flèche des icônes masquées

La désactivation laisse immobile la flèche des icônes masquées.

## Menu Démarrer

Affiche le menu Démarrer original de Windows 10 indépendamment de la barre des tâches. La désactivation ou la
fermeture restaure le mode précédent. Nécessite Windows 11 x64.

Dans le menu Démarrer compact, « Désactiver le défilement fluide » désactive le défilement fluide à la molette
; laissez cette case décochée pour conserver le défilement d’origine.

### Toujours afficher les barres de défilement

Activé par défaut. Dans le menu Démarrer compact, les barres de défilement nécessaires restent visibles sans
survol. Désactivez cette option pour suivre le réglage de Windows. Son application recharge Démarrer.

### Toujours proposer l’ouverture de l’emplacement du fichier

Ajoute au menu d’une application une commande permettant d’ouvrir l’emplacement de son fichier.

### Icône Paramètres

Activé par défaut. Affiche le bouton Paramètres d’origine dans la colonne gauche du menu Démarrer compact. Il
ouvre les mêmes paramètres Windows que Win+I.

## Explorateur

Menus contextuels immersifs de Windows 10 et le masquage du titre et de l’icône des fenêtres de dossiers sont
deux options distinctes dans les paramètres. Elles sont mémorisées ; le masquage est désactivé par défaut.
Leur modification ne change pas le mode de la barre des tâches.

### Masquer les fichiers et dossiers commençant par un point

Les noms commençant par un point (comme .git) sont signalés comme masqués dans les listes. Les attributs sur
le disque restent inchangés. Le choix est enregistré et activé initialement. Actualisez le dossier après
modification ; afficher les fichiers masqués révèle toujours ces éléments.

Concerne les applications graphiques qui acceptent le hook, dont l’Explorateur. Les consoles et processus
protégés peuvent être exclus.

## Général

### Langue de l’application

Pilox propose 36 variantes linguistiques. Choisissez la langue dans les paramètres ; votre choix sera
conservé. La langue initiale suit l’interface Windows, avec l’anglais américain en secours. L’aide
intégrée fonctionne hors connexion.

### Enregistrer les paramètres au format XML

Si cette option est activée, les paramètres et la position des fenêtres sont enregistrés dans
%AppData%\FortSoft\Pilox\settings.xml. Sinon, ils sont enregistrés dans le registre Windows.

son écriture retire HKCU\SOFTWARE\FortSoft\Pilox, tandis que le registre retire ce XML.

L’enregistrement et l’exportation utilisent UTF-8 avec BOM. L’importation accepte le XML avec ou sans BOM.

L’exportation enregistre une copie des paramètres dans un fichier XML choisi. L’importation charge et
enregistre les paramètres d’un fichier XML.

### Démarrer avec Windows

Lance Pilox automatiquement à l’ouverture de session Windows.

### Avertir en cas de modifications non enregistrées

La fermeture des paramètres avec des modifications non enregistrées demande de les enregistrer. Cet
avertissement est activé par défaut et peut être désactivé dans l’onglet Général.

## Aide

F1 — Aide.

Dans Aide et À propos, Ctrl+F ouvre la recherche, F3 et Maj+F3 recherchent les occurrences suivante et
précédente, et Ctrl+P ouvre l’impression. Windows 11 utilise la nouvelle boîte de dialogue d’impression du
système. Fermer ces fenêtres laisse Pilox en cours d’exécution.

La recherche mémorise jusqu’à 30 expressions et leurs options pour la session en cours.

## Compatibilité

Pilox est conçu pour Windows 8, Windows Server 2012 et les versions ultérieures. Certaines fonctions
nécessitent Windows 11 x64. Les options inapplicables au système sont grisées et indisponibles.

Windows 8 / 8.1 / 10; Windows Server 2012 / 2012 R2 — options indisponibles : Coins de fenêtre carrés; Barre
des tâches; Menu Démarrer; Alt+Tab dans le style de Windows 10; Menus contextuels immersifs de Windows 10.
Options disponibles : Masquer les fichiers et dossiers commençant par un point; Système; Barres de titre sans
thème; Barres de titre Windows Basic; Barres de titre Windows Standard; Barres de titre Windows Classic;
Masquer le titre et l’icône de l’Explorateur.

## Ligne de commande

```text
Pilox.exe /startup
Pilox.exe -startup
```

## Compilation

Ouvrez Pilox.slnx dans Visual Studio avec les outils MSVC v145 x86/x64 et Windows SDK 10.0.26100.0, ou
utilisez
les commandes ci-dessous. Le runtime lié statiquement ne nécessite aucune installation supplémentaire. Sortie
: Release\Pilox.exe.

```powershell
msbuild Pilox.slnx /p:Configuration=Release /p:Platform=x86
msbuild Pilox.slnx /p:Configuration=Debug /p:Platform=x86
```

## Licence

[license.txt](../license.txt)
