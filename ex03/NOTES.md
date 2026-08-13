# When NOT to use a pattern

## Singleton, refuse when: managing shared state or core services (e.g., Audio Manager, Settings, or Database).
Instead: Pass dependencies directly into constructors where needed (Dependency Injection).
Testability cost: Singletons create global state that leaks between unit tests. If Test A changes a setting, Test B might fail unexpectedly because it inherited that change. This makes tests order-dependent, fragile, and impossible to run in parallel.

## Visitor, refuse when: the class hierarchy changes often (e.g., regularly adding new enemy types to a game).
Instead: Use standard virtual methods on the base class or an Entity-Component-System (ECS) architecture.
Testability cost: Every time a new class is added, the `Visitor` interface must change. This immediately breaks all existing visitors and their unit tests, forcing you to update and re-test unrelated code every time the hierarchy expands.