# Comparație `main` vs `main_dp`

Două implementări ale aceluiași joc: `main` (dezvoltare directă) și `main_dp`
(design patterns). Testele de paritate (`scripts/parity_test.sh`) confirmă că
ambele produc exact același output pe toate scenariile, deci diferențele de mai
jos țin doar de structura codului.

Metricile sunt calculate pe `src/` cu aceleași tool-uri ca raportul din
`metrics-output/`: **cloc** pentru LOC (linii de cod fără comentarii și linii
goale) și **lizard** pentru CCN (complexitatea ciclomatică, adică numărul de
drumuri logice independente printr-o funcție).

## 1. Starea actuală

| Metrică | `main` | `main_dp` | Raport |
|---|---:|---:|---:|
| Fișiere sursă | 5 | 85 | ×17 |
| LOC | 910 | 2149 | ×2,4 |
| Funcții | 64 | 155 | ×2,4 |
| CCN total | 158 | 267 | ×1,7 |
| **CCN mediu** | **2,47** | **1,72** | −30% |
| CCN maxim | 15 (`App::runExploration`) | 19 (`App::handleExplorationTurn`) | |

## 2. Costul unui feature nou: skill-urile

Skill-urile (Power Strike, Fireball, Poison Arrow cu otravă, consum de MP) sunt
primul feature implementat după aceeași specificație, de la zero, pe ambele
branch-uri.

| Branch | Înainte | După |
|---|---|---|
| `main` | `62f7648` | `f02b2cb` |
| `main_dp` | `e7eecff` | `9fd67f2` (commit-urile `6c21397` + `9fd67f2`) |

### Fișiere și linii atinse (doar `src/`)

| | `main` | `main_dp` |
|---|---:|---:|
| Fișiere atinse | 4 | 21 |
| din care fișiere existente modificate | 4 din 5 (80%) | 10 din 74 (14%) |
| din care fișiere noi | 0 | 11 |
| Linii adăugate | +143 | +474 |
| Linii șterse | −4 | −25 |

Pe `main_dp` s-au mai modificat `CMakeLists.txt` (fișierele noi) și
`docs/DESIGN.md`; cu ele, totalul este 23 de fișiere, +491 / −32.

### LOC și CCN înainte și după

| Metrică | `main` înainte → după | Δ | `main_dp` înainte → după | Δ |
|---|---|---:|---|---:|
| LOC | 786 → 910 | +124 | 1772 → 2149 | +377 |
| Funcții | 54 → 64 | +10 | 120 → 155 | +35 |
| CCN total | 132 → 158 | +26 | 216 → 267 | +51 |
| CCN mediu | 2,44 → 2,47 | +0,03 | 1,80 → 1,72 | −0,08 |
| CCN maxim | 14 → 15 | +1 | 25 → 19 | −6 |

## 3. Interpretare

- **Pattern-urile costă cod.** Același feature a adăugat de 3 ori mai multe
  linii pe `main_dp` (+377 vs +124 LOC) și a atins de 5 ori mai multe fișiere.
- **Dar modificările sunt izolate.** Pe `main` s-au modificat 4 din cele 5
  fișiere ale proiectului; practic orice feature trece prin `App.cpp`. Pe
  `main_dp` s-au modificat 14% din fișierele existente, iar comportamentul nou
  stă în 11 clase noi, fiecare cu o singură responsabilitate.
- **Complexitatea evoluează în sens opus.** Pe `main` codul nou intră în
  funcțiile existente (`runExploration` crește la CCN 15), deci CCN-ul mediu
  crește ușor. Pe `main_dp` codul nou e format din clase mici, deci CCN-ul mediu
  scade.
- **CCN maxim mai mare pe `main_dp`.** `App::handleExplorationTurn` rămâne cea
  mai complexă funcție din proiect, pentru că alege starea următoare printr-un
  lanț de `if (choice == …)`. Pattern-urile au mutat complexitatea din logica de
  luptă, dar nu și din meniul de explorare. Implementarea skill-urilor a scăzut-o
  de la 25 la 19, prin extragerea tranzițiilor repetate în
  `stateAfterCombatAction()`.
- **Extinderea următoare.** Un skill nou înseamnă pe `main_dp` o clasă nouă,
  înregistrată în `handleClassSelection()` și în `CMakeLists.txt`, fără să
  atingă `AttackReceiver`. Pe `main` înseamnă modificări în trei `switch`-uri
  din `App.cpp` (`skillName`, `skillCost`, `useSkill`).

## 4. Limitări

- Un singur feature măsurat; concluziile sunt preliminare.
- Ambele variante au fost implementate de aceeași persoană, care cunoștea deja
  specificația și prima implementare.
- Timpul de dezvoltare nu a fost cronometrat; va fi măsurat la M3.
- LOC și CCN nu măsoară cât de ușor de înțeles e codul, doar mărimea și
  numărul de ramificații.
- Ambele implementări au inclus și mici refactorizări (`attackEnemy` pe `main`,
  `stateAfterCombatAction` pe `main_dp`), care influențează cifrele.

## 5. Cum se reproduc cifrele

```sh
# fișiere și linii atinse
git diff --shortstat 62f7648 f02b2cb -- src     # main
git diff --shortstat e7eecff 9fd67f2 -- src     # main_dp

# LOC și CCN pentru starea curentă a unui branch
docker compose run --build --rm metrics          # vezi metrics-output/summary.md
```

Pentru versiunile mai vechi, LOC și CCN se obțin rulând `cloc` și `lizard` din
același container pe `src/` extras cu `git archive <commit> src`.
