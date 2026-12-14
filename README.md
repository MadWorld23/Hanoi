# Türme von Hanoi – Animierte C++ Lösung

Ein C++-Programm, das das klassische **Türme-von-Hanoi-Problem** für eine beliebige Anzahl von Platten löst und jeden Zug **live und farbig animiert direkt im Terminal** darstellt. Ohne externe Bibliotheken – einfach kompilieren und loslegen.

---

## Was ist das Projekt?

Die **Türme von Hanoi** sind ein klassisches Rätsel aus der Informatik und Mathematik, erstmals 1883 vom französischen Mathematiker Édouard Lucas beschrieben.

### Das Rätsel

Gegeben sind drei Stäbe (**A**, **B**, **C**) und `n` Platten unterschiedlicher Größe, die anfangs als Turm auf Stab **A** gestapelt sind (die größte Platte unten, die kleinste oben).

**Ziel:** Verschiebe den kompletten Turm von **A** nach **C**.

**Regeln:**

| # | Regel |
|---|-------|
| 1️⃣ | Es darf immer nur **eine Platte gleichzeitig** bewegt werden |
| 2️⃣ | Es darf immer nur die **oberste Platte** eines Stabs entnommen werden |
| 3️⃣ | Eine größere Platte darf **niemals auf einer kleineren** liegen |

Für `n` Platten benötigt man mindestens **2ⁿ − 1 Züge** – dieses Programm erreicht genau dieses Optimum.

---

## Wie funktioniert der Algorithmus?

Das Programm nutzt die elegante **rekursive Teile-und-Herrsche-Strategie**:

Um `n` Platten von `from` nach `to` zu bewegen (mit Hilfsstab `via`):

1. Bewege die obersten `n − 1` Platten von `from` nach `via` *(Rekursion)*
2. Bewege die größte Platte direkt von `from` nach `to`
3. Bewege die `n − 1` Platten von `via` nach `to` *(Rekursion)*

```
hanoi(n, from, to, via):
    falls n == 0: fertig
    hanoi(n-1, from, via, to)   # Stapel "freiräumen"
    bewege(from, to)            # größte Platte ans Ziel
    hanoi(n-1, via, to, from)   # Stapel draufsetzen
```

Der Basisfall `n == 0` bricht die Rekursion ab. Jede Ebene verdoppelt die Anzahl der Unterprobleme – daraus ergibt sich direkt die minimale Zugzahl 2ⁿ − 1.

### Komplexität

| Metrik | Wert | Begründung |
|--------|------|------------|
| Zeitkomplexität | **O(2ⁿ)** | Jeder Aufruf erzeugt zwei rekursive Aufrufe → Züge verdoppeln sich pro Platte |
| Speicherplatz | **O(n)** | Maximale Rekursionstiefe = Anzahl der Platten |
| Minimal nötige Züge | **2ⁿ − 1** | Mathematisch bewiesenes Optimum |
| Stabilität | ✅ optimal | Algorithmus findet immer den kürzesten Weg |

### Konkrete Zugzahlen

| Platten (n) | Minimale Züge (2ⁿ − 1) | Bei 1 Sek./Zug dauert es … |
|-------------|------------------------|----------------------------|
| 3 | 7 | 7 Sekunden |
| 5 | 31 | ~½ Minute |
| 10 | 1.023 | ~17 Minuten |
| 15 | 32.767 | ~9 Stunden |
| 20 | 1.048.575 | ~12 Tage |
| 64 | 18.446.744.073.709.551.615 | ~585 Milliarden Jahre |

Schon bei 64 Platten (die klassische Legende) übersteigt die Lösungszeit das Alter des Universums – ein eindrucksvoller Beweis für **exponentielles Wachstum**.

---

## ⚙️ Features

- ✅ Beliebige Plattenzahl **1–20** zur Laufzeit wählbar
- ✅ **Animierte Terminal-Ausgabe** mit farbigen Platten (ANSI-Farbcodes)
- ✅ Konfigurierbare **Animationsgeschwindigkeit** (ms pro Zug)
- ✅ **Live-Zugzähler** mit Vergleich zum Optimum
- ✅ Robuste **Eingabevalidierung** (falsche Eingaben werden abgefangen)
- ✅ Nur **C++-Standardbibliothek** – keine Abhängigkeiten

---

## Installation & Kompilieren

### Voraussetzungen

| Tool | Version | Check mit |
|------|---------|-----------|
| C++-Compiler (GCC, Clang oder MSVC) | C++17 oder höher | `g++ --version` |

### Linux / macOS

```bash
# 1. Repo klonen oder Datei speichern
git clone <repository-url>
cd hanoi

# 2. Kompilieren
g++ -std=c++17 hanoi.cpp -o hanoi

# 3. Optional: mit Optimierung
g++ -std=c++17 -O2 hanoi.cpp -o hanoi

# 4. Starten
./hanoi
```

### Windows

**Variante 1 – MinGW (g++):**

```powershell
g++ -std=c++17 hanoi.cpp -o hanoi.exe
hanoi.exe
```

**Variante 2 – Visual Studio:**

Öffne die *Developer PowerShell* und führe aus:

```powershell
cl /std:c++17 /EHsc hanoi.cpp
hanoi.exe
```

**Variante 3 – Online, ohne Installation:**

Datei einfach auf [OnlineGDB](https://www.onlinegdb.com/) oder [Compiler Explorer](https://godbolt.org/) hochladen, Sprache **C++17** wählen und starten.

---

## Bedienung

Nach dem Start:

1. **Plattenzahl** eingeben (z.B. `5`)
2. **Geschwindigkeit** in Millisekunden pro Zug eingeben – Enter übernimpt den Standardwert `400`
3. Mit **Enter** startet die Animation

### Beispiel-Ausgabe (n = 3)

```
=== Tuerme von Hanoi ===
Anzahl Platten (1-20): 3
Start mit Enter...

          #                 |                 |
         ###                |                 |
        #####               |                 |
   ===============    ===============    ===============
        A                 B                 C

Züge: 1 von 7
-> Platte 1 von A nach C
```

**Tipp:** Bei vielen Platten (n > 10) die Verzögerung auf `50–100` ms senken, sonst wird man alt bei der Animation.

```

### Aufbau des Codes

| Funktion | Aufgabe |
|----------|---------|
| `hanoi()` | Rekursive Kernlogik – zerlegt das Problem in Teilprobleme |
| `moveDisk()` | Führt einen physischen Zug aus (Datenstruktur + Anzeige) |
| `draw()` | Zeichnet den aktuellen Zustand aller drei Türme |
| `diskStr()` | Erzeugt den farbigen Balken für eine einzelne Platte |
| `clearScreen()` | Leert das Terminal per ANSI-Escape-Sequenz |
| `main()` | Eingabe, Validierung, Startaufbau und Start |

Die Platten liegen intern als `std::vector<int>` pro Stab vor (`std::vector<std::vector<int>> towers`), wobei jede Zahl der Plattenbreite entspricht – die Zahl `1` ist die kleinste Platte.

---

## FAQ

**Warum maximal 20 Platten?**
Die Animation würde bei mehr einfach sinnlos lange dauern (bei 20 Platten über 1 Million Züge). Der Algorithmus selbst funktioniert mit beliebig vielen – nur die Ausgabe wird gedrosselt.

**Ich sehe nur komische Zeichen wie `\033[2J` – was tun?**
Dein Terminal unterstützt keine ANSI-Escapes. Nutze unter Windows mindestens Windows 10 oder alternativ Windows Terminal. In der OnlineGDB-Konsole können Farben ebenfalls fehlen – das Programm läuft trotzdem korrekt.

**Ist die Lösung wirklich optimal?**
Ja. Der rekursive Ansatz erzeugt nachweislich genau `2ⁿ − 1` Züge, und mehr geht mathematisch nicht (Induktionsbeweis über die Rekursionsgleichung `Z(n) = 2·Z(n−1) + 1`).

---
