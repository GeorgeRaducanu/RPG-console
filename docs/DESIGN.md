# Design overview

## Implemented

- **Dependency Injection** — `App` primește `std::istream` și `std::ostream`
  și le transmite către `ConsoleUI`. Permite testarea fără consola reală. (not DP)

## Patterns

- **Factory Method** [x] — fabrici concrete creează personaje, inamici și iteme.
- **Strategy** [x] — selectează algoritmul de atac pentru Warrior, Mage și Archer.
  `SkillStrategy` selectează skill-ul clasei (`PowerStrikeSkill`,
  `FireballSkill`, `PoisonArrowSkill`): nume, cost de MP și calculul damage-ului.
- **Command** [x] — `App` este Invoker-ul, păstrează `AttackCommand` și
  `SkillCommand`, iar `AttackReceiver` execută atacul și skill-ul;
  `UseItemCommand` execută folosirea itemelor (Potion, Sword, Elixir) printr-un
  receiver separat.
- **State** [x] — `App` tranzitează între stările polimorfice Main Menu,
  Class Selection, Exploration, Battle și End.
- **Observer** [x] — `AttackReceiver` publică evenimente de damage, înfrângere,
  XP, level-up, skill, MP insuficient și Poison; `ConsoleCombatObserver`
  traduce notificările de prezentare prin `ConsoleUI`, fără a schimba regulile.
- **Decorator** [x] — `AttackBonusDecorator` implementează `AttackStrategy`,
  învelește strategia clasei selectate și aplică bonusul de ATK al Elixirului
  pe o copie a statisticilor înainte de delegare. Durata efectului rămâne în
  `AttackReceiver`. `PoisonDecorator` implementează `Enemy`, învelește
  inamicul lovit de Poison Arrow și aplică damage-ul otrăvii prin
  `applyTurnEffects()` la finalul fiecărei ture; restul comportamentului este
  delegat inamicului original. O nouă otrăvire resetează durata, nu se cumulează.

---

## Progress checklist

- [x] **Dependency Injection**
- [x] **Factory**
- [x] **Strategy**
- [x] **Command**
- [x] **State**
- [x] **Observer**
- [x] **Decorator**
