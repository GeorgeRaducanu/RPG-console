# Design overview

## Implemented

- **Dependency Injection** — `App` primește `std::istream` și `std::ostream`
  și le transmite către `ConsoleUI`. Permite testarea fără consola reală. (not DP)

## Patterns

- **Factory Method** [x] — fabrici concrete creează personaje, inamici și iteme.
- **Strategy** [x] — selectează algoritmul de atac pentru Warrior, Mage și Archer.
- **Command** [x] — `App` este Invoker-ul, păstrează `AttackCommand`, iar
  `AttackReceiver` execută `Attack`; `UseItemCommand` execută folosirea
  itemelor (Potion, Sword, Elixir) printr-un receiver separat.
- **State** [x] — `App` tranzitează între stările polimorfice Main Menu,
  Class Selection, Exploration, Battle și End.
- **Observer** [x] — `AttackReceiver` publică evenimente de damage, înfrângere,
  XP și level-up; `ConsoleCombatObserver` traduce notificările de prezentare
  prin `ConsoleUI`, fără a schimba regulile.
- **Decorator** — adaugă efecte precum Poison și Buff.

---

## Progress checklist

- [x] **Dependency Injection**
- [x] **Factory**
- [x] **Strategy**
- [x] **Command**
- [x] **State**
- [x] **Observer**
- [ ] **Decorator**
