# Spaceship Editor and Arcade Machine

**Autor:** DIEACONU ROBERT CRISTIAN  
**Materie:** Elemente de Grafică pe Calculator (EGC)

---

## Descriere

Proiectul implementează o aplicație 2D cu două faze distincte:

1. **Editor de vehicul** – un editor drag-and-drop în care utilizatorul construiește un vehicul dintr-un set de blocuri pe un grid albastru.
2. **Joc Pong** – odată ce vehiculul este validat, aplicația trece la un joc de tip Pong pentru doi jucători.

---

## Structura fișierelor

| Fișier | Rol |
|---|---|
| `tema1.h` / `tema1.cpp` | Logica principală a aplicației (Editor + Pong) |
| `tema1_object2D.h` / `tema1_object2D.cpp` | Funcții de creare a mesh-urilor 2D (blocuri, palete, minge, cifre 7-segmente etc.) |
| `tema1_transform2D.h` | Matrice de transformare 2D: Translate, Scale, Rotate |

---

## Faza 1 – Editorul de vehicul

### Interfață

- **Panoul din stânga** conține 4 tipuri de blocuri disponibile.
- **Grid-ul albastru** (8 linii × 16 coloane, celule de 50px) este zona de asamblare a vehiculului.
- **Butonul Start** (dreapta jos) devine **verde** dacă vehiculul este valid, respectiv **roșu** dacă nu îndeplinește condițiile.

### Tipuri de blocuri

| Bloc | Culoare | Restricții de plasare |
|---|---|---|
| **Solid Block** | Gri | Poate fi plasat oriunde pe grid |
| **Engine Block** | Portocaliu | Trebuie plasat cel puțin pe rândul 1; nu poate exista niciun alt bloc **sub** el pe aceeași coloană |
| **Cannon Block** | Mov/Roșu | Poate fi plasat doar pe rândurile 0 – (rows-3); nu poate exista niciun alt bloc **deasupra** lui pe aceeași coloană; nu poate fi adiacent lateral cu un Bumper Block pe același rând |
| **Bumper Block** | Galben | Poate fi plasat pe coloanele 1 – (cols-2) și rândurile 0 – (rows-2); nu poate exista niciun alt bloc **deasupra** lui pe coloana sa ori pe coloanele adiacente; nu poate fi adiacent lateral cu alt Bumper Block sau Cannon Block |

### Reguli de validare

- Toate blocurile plasate trebuie să formeze o singură componentă **conexă** (verificare prin DFS).
- Butonul Start se activează (devine verde) **doar** dacă vehiculul este valid.

### Controale – Editor

| Acțiune | Control |
|---|---|
| Selectează și trage un bloc pe grid | **Click stânga** pe bloc + drag |
| Plasează bloc pe grid | **Eliberare buton stânga** peste o celulă liberă |
| Șterge un bloc de pe grid | **Click dreapta** pe celula ocupată |
| Pornește jocul | **Click stânga** pe butonul Start (dacă este verde) |

---

## Faza 2 – Jocul Pong

### Descriere

Un joc de Pong clasic pentru **doi jucători locali**, cu scor afișat prin **cifre cu 7 segmente** desenate prin mesh-uri custom.

- Mingea pornește din centrul terenului și accelerează după fiecare lovitură.
- Primul jucător care marchează **5 puncte** câștigă, iar jocul se oprește.

### Controale – Pong

| Jucător | Sus | Jos |
|---|---|---|
| **Stânga** (galben) | `W` | `S` |
| **Dreapta** (portocaliu) | `↑` | `↓` |

### Scor

- Scorul fiecărui jucător este afișat în colțul de sus-stânga (`LEFT:`) și sus-dreapta (`RIGHT:`) folosind cifre 7-segmente randate cu mesh-uri.
- Jocul ia sfârșit la **5 puncte** și mingea se oprește.

---

## Detalii tehnice

- **Motor grafic:** OpenGL (framework `gfxc::SimpleScene`)
- **Proiecție:** Ortografică 2D – rezoluție logică fixă `1280 × 720`
- **Transformări:** Matrice 3×3 custom implementate manual (Translate, Scale, Rotate)
- **Build system:** CMake
- **Limbaj:** C++17

---

## Build & Rulare

Urmează instrucțiunile generale ale repo-ului principal din `/TEMA1_EGC_DIEACONU_ROBERT/README.md`.

```bash
mkdir build && cd build
cmake ..
make
./GFXFramework
```
