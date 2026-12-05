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
    strategy["Strategy<br/>damage calculation"]
    domain["Domain<br/>Hero · Enemy · Inventory"]
    decorator["Decorator<br/>Poison · Buff"]
    observer["Observer<br/>damage · death · level-up"]

    app --> io
    app --> state
    app --> factory
    app --> command
    factory --> domain
    command --> receiver
    receiver --> strategy
    receiver --> domain
    receiver --> decorator
    receiver --> observer
    observer --> io
```

`AttackReceiver` publică evenimente de luptă către `ConsoleCombatObserver`, care
folosește `ConsoleUI` pentru prezentare. Decorator rămâne planificat și nu
introduce încă efecte noi în gameplay.
