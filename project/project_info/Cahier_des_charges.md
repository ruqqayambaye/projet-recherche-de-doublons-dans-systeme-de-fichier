# Périmètre de l’application : Outil de détection de doublons de fichiers

**Groupe :** 
FC EAUTHENTIQUE 

**Membres :** 
Mame Diarra DIOP, Rokhaya MBAYE, Muriel MATHEY, Sabrin SAEED BASHIR, Vanyla MAIKOOUVA 

---
## 1. Vision du projet

### Problématique 
Le client demande un outil de détection de doublons de fichiers dans un répertoire donné, incluant ses sous-dossiers.  

### Objectif 

L’objectif principal est de fournir un outil simple, efficace et accessible à tout public, fonctionnant sous Debian (Linux). 

Bien que la demande initiale se limite à la recherche de doublons, nous envisageons également des fonctionnalités complémentaires de manipulation comme la suppression et la comparaison de contenu de fichiers, afin de répondre plus précisément à des besoins courants.

L’application doit répondre aux attentes suivantes :  

- Le client souhaite un outil de recherche de doublons simple et fonctionnel.  
- L’outil sera destiné à tout public, et devra donc rester facile d’utilisation.  
- Le projet sera conçu pour une utilisation sous Debian (Linux).  
- L’échéance fixée du projet est le 26.11.2025.
- Le repérage des doublons se fera d’abord par comparaison des noms de fichiers, puis par analyse du contenu pour une détection plus approfondie.  
- L'outil offrira la possibilité de pouvoir supprimer des doublons. 

---

## 2. Périmètre fonctionnel

L’outil aura pour objectif principal la détection et l’affichage de doublons dans un dossier et l’ensemble de ses sous-dossiers.

### Fonctionnalités principales

- **Recherche de doublons** dans un répertoire et ses sous-dossiers.  
  L’outil analysera la structure des dossiers pour repérer les fichiers ayant le même nom.  

- **Affichage des doublons trouvés**, avec leurs emplacements et le nombre d’occurrences.  
  L’utilisateur pourra ainsi visualiser précisément où se trouvent les fichiers dupliqués.

Une fois cette base mise en place, le projet intégrera des fonctionnalités secondaires destinées à améliorer l’expérience utilisateur.  
Ces ajouts permettront non seulement de détecter les doublons, mais aussi de les gérer plus efficacement.

### Fonctionnalités secondaires

- **Suppression des doublons :**
  - **Suppression globale**, pour supprimer tous les doublons d’un répertoire.  
  - **Suppression ciblée**, pour supprimer les doublons d’un fichier choisi.  
  Ces options offriront la possibilité d’éviter toute suppression accidentelle.  

- **Comparaison du contenu de fichiers de même nom (spécialisation).**  
  Cette fonctionnalité permettra de comparer les fichiers sans se limiter aux noms, en analysant leur contenu réel, afin de reconnaître des fichiers véritablement identiques.  

Ces fonctionnalités donneront la possibilité à l’utilisateur de mieux comprendre et gérer les doublons présents dans son dossier, tout en gardant la maîtrise des suppressions effectuées.

---

## 3. Estimation du temps de développement

| Étape | Description | Durée estimée |
|:------|:-------------|:--------------:|
| Recherche de doublons | Conception et implémentation de la détection | 10 h |
| Suppression de doublons | Mise en place de la suppression globale et ciblée| 8 h |
| Comparaison de contenu | Mise en place de la comparaison approfondi des fichiers | 7 h |
| Finitions |Mise en forme du rendu final, Optimisation du code | 5 h |
| Autres tâches | Documentation, Gestion des erreurs, Campagne de tests| 6 h |
| **Total estimé** |  | **36 h** |

---

## 4. Objectif final

Création d'un outil fiable, efficace et simple d’utilisation, permettant à tout utilisateur sous Debian de détecter, visualiser et gérer ses doublons.  
Ce projet mettra en avant des compétences en parcours de répertoires, gestion de fichiers et comparaison de données.

---


