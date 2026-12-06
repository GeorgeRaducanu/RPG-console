# Architecture overview

Diagrama arată arhitectura planificată

## Diagramă de arhitectură

```mermaid
flowchart LR
    io["Input / Output<br/>ConsoleUI · Dependency Injection"]
    app["App<br/>context și Invoker"]
    state["State<br/>Menu · Class Selection · Exploration · Battle · End"]
    factory["Factory Method<br/>characters · enemies · items"]
    command["Command<br/>attack · use item"]
    receiver["Receiver<br/>combat · item"]
    strategy["Strategy<br/>class attack calculation"]
    domain["Domain<br/>Hero · Enemy · Inventory"]
    decorator["AttackBonusDecorator<br/>implements AttackStrategy"]
    observer["Observer<br/>damage · death · level-up"]

    app --> io
    app --> state
    app --> factory
    app --> command
    app --> strategy
    factory --> domain
    command --> receiver
    receiver --> decorator
    receiver --> strategy
    decorator --> strategy
    receiver --> domain
    receiver --> observer
    observer --> io
```

`AttackReceiver` publică evenimente de luptă către `ConsoleCombatObserver`, care
folosește `ConsoleUI` pentru prezentare. Când Elixirul este activ,
`AttackBonusDecorator` învelește strategia clasei și modifică statisticile
folosite la calcul; durata Elixirului este gestionată separat de `AttackReceiver`.
